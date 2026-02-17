import numpy as np
from scipy.stats import pearsonr
import matplotlib.pyplot as plt
from ECE16Lib.Pedometer import Pedometer as ped
import glob
import os



def process_steps_samples():
    est = []
    gnd =[]
    for filepath in glob.glob(os.path.join("/Users/MarcoKrause/Documents/GitHub/ece16-assignment-marcokrause7/HW4/data", "[0-9][0-9]_[0-9][0-9]_[0-9][0-9].csv")):
        data = np.genfromtxt(filepath,delimiter=",")
        # 2) Split into columns
        #(we ignore the timestamp here—you only need ax, ay, az)
        ax = data[:,1]
        ay = data[:,2]
        az = data[:,3]

        # 3) Make a Pedometer: give it the total buffer length and your sampling rate
        fs = 50
        offline_dataset = ped(len(ax), fs, [])

        # 4) Feed it all your samples in one shot
        #    .add() will compute l1-norm under the hood and buffer them
        offline_dataset.add(ax, ay, az)
        est.append(offline_dataset.process()[0])
        offline_dataset.reset()
        filename = os.path.basename(filepath)
        stem, _ = os.path.splitext(filename)
        parts = stem.split("_")
        if len(parts) < 3:
            continue
        step_count_gt = int(parts[2])
        gnd.append(step_count_gt)
    return gnd, est







gnd, est = process_steps_samples()
gnd = np.array(gnd)
est = np.array(est)
# gnd = process_steps_samples()[1] # Actual number of steps the subject has walked
# est = process_steps_samples()[0] # estimation of your algorithm

# print(gnd)
# print(est)

[R,p] = pearsonr(gnd,est)

plt.figure(1)
plt.clf()
plt.subplot(121)
plt.plot(gnd,gnd)
plt.scatter(gnd,est)
plt.text(min(gnd) + 2,max(est)+2,"R="+str(round(R,2)))
plt.ylabel("estimate steps (Steps)")
plt.xlabel("reference steps (Steps)")

avg = np.mean([gnd, est], axis=0) # take the average of gnd and est element-wise
dif = np.array(est) - np.array(gnd) # take the difference of est and gnd element-wise
std = np.std(dif) # get the standard deviation of the difference
bias = np.mean(dif) # the mean value of the difference
upper_std = bias + 1.96 * std # the bias plus 1.96 times the std
lower_std = bias - 1.96 * std # the bias minus 1.96 times the std

plt.subplot(122)
plt.scatter(avg, dif)
plt.plot([np.min(avg),np.max(avg)],[bias,bias])
plt.plot([np.min(avg),np.max(avg)],[upper_std, upper_std])
plt.plot([np.min(avg),np.max(avg)],[lower_std, lower_std])
plt.text(np.max(avg)+5,bias,"mean="+str(round(np.mean(gnd-est),2)))
plt.text(np.max(avg)+5,upper_std,"1.96STD="+str(round(upper_std,2)))
plt.text(np.max(avg)+5,lower_std,"-1.96STD="+str(round(lower_std,2)))
plt.ylabel("Difference of Est and Gnd (Steps)")
plt.xlabel("Average of Est and Gnd (Steps)")
plt.show()
