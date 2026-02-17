import matplotlib.pyplot as plt
import numpy as np
# x = [1,2,3,4]  # x data vector (as a list)
# y = [1,4,9,16] # y data vector (as a list)
# plt.clf()      # clear any existing plot
# plt.plot(x,y)  # write the data onto the figure buffer
# plt.show()     # show the figure

# a = np.array([[1,2,3,4],[1,4,9,16]])
# plt.clf()
# plt.plot(a)
# plt.show()TutorialPlottingWearable
# this plots 4 different colored lines. Looks of the form [[y00, y01, y02, y03], [y10, y11, y12, y13]] where the columns are colored line with points (row#,y_r)

a = np.array([[1,2,3,4],[1,4,9,16]])
x = a[0,:] #index from a to get [1,2,3,4]
y = a[1,:] #index from a to get [1,4,9,16]
plt.title("First plot!")
plt.xlabel("x")
plt.ylabel("y")
plt.plot(x,x)
plt.plot(x,y)   # this plots y against x, unlike numpy which sets the x value to the row number and pairs it with the y value, with each column being a dedicated line
plt.show()

plt.clf()
plt.subplot(211)
plt.plot([1,2,3,4],[1,4,9,16])  # this is like plt.plot(x,y), I think I'd plot y values to specific x values I make, I can use numpy but splice the array and assign a row to x values and the other to y values
plt.subplot(212)
plt.plot([1,2,3,4],[4,2,1,6])
plt.show()