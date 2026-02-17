import ECE16Lib.DSP as filt
import ECE16Lib.Pedometer as ped
import matplotlib.pyplot as plt
import numpy as np

fs = 50      # sampling rate
t_low = 3   # lower peak threshold
t_high = 60 # upper peak threshold

def load_data(filename):
  return np.genfromtxt(filename, delimiter=",")

# Load the data as a 500x4 ndarray
data = load_data("/Users/MarcoKrause/Documents/GitHub/ece16-assignment-marcokrause7/HW4/data/accelerometer.csv")
t = data[:,0]
t = (t - t[0])/1e3
ax = data[:,1]
ay = data[:,2]
az = data[:,3]

# Filtering
l1 = filt.l1_norm(ax, ay, az)                      # Compute the L1-Norm
ma = filt.moving_average(l1, 20)                   # Compute Moving Average
dt = filt.detrend(ma)                              # Detrend the Signal
grad = filt.gradient(dt)                           # Compute the Gradient
# freqs, power = filt.psd(az, len(az), 50)           # Power Spectral Density
bl, al = filt.create_filter(3, 1, "lowpass", fs)   # Low-pass Filter Design
lp = filt.filter(bl, al, dt)                       # Low-pass Filter Signal
count, peaks = filt.count_peaks(lp, t_low, t_high) # Find & Count the Peaks

# Plot the results
plt.figure(figsize=(8, 6))

# Subplot 1: Filtered signal with detected peaks
plt.subplot(2, 1, 1)
plt.plot(t, lp, label="Filtered Signal")
plt.plot(t[peaks], lp[peaks], 'rx', label="Peaks")
plt.hlines([t_low, t_high], t[0], t[-1], colors='b', linestyles='--', label="Thresholds")
plt.title(f"Detected Peaks = {count}")
plt.ylabel("L1 Norm")
plt.legend()

# Subplot 2: Raw accelerometer components
plt.subplot(2, 1, 2)
plt.plot(t, l1, label="Normalized Accelerometer values")
plt.title("Accelerometer Inputs Normalized")
plt.xlabel("Time (s)")
plt.ylabel("Acceleration")
plt.legend()

plt.tight_layout()
plt.show()