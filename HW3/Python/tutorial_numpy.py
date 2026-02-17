import numpy as np
# Question 1: Make a NumPy array called array1 from a list [0, 10, 4, 12]. Subtract 20 from array1. What is the result? What is the shape of array1?
list1 = [0, 10, 4, 12]
array1 =  np.array(list1)
print(array1-20)

# Question 2:
array2 = np.array([(0,10,4,12),(1,20,3,41)])
array2_new = array2.flatten()
print(array2_new[2:6])

#Question 3:
array3 = np.vstack((array1, array1, array1))
print(array3)

#Question 4:
array41 = np.arange(-3,18,6)
array42 = np.arange(-7,-21,-2)
print(array41)
print(array42)

#Question 5:
array5 = np.linspace(0,100,49)
print(array5)

#Question 6:
array6 = np.zeros((3,4))
array6[0] = [12, 3, 1, 2]
array6[1,0] = 0
array6[:,1] =   [3, 0, 2]
array6[2, :2] = [4, 2]
array6[2, 2:] = [3, 1] 
array6[:,2] = [1, 1, 3]
array6[1,3] = 2
print(array6)

# Question 7:
string7 = "1,2,3,4"
nums = [int(x) for x in string7.split(",")]
array7 = np.zeros((100,4))
for x in range(100):
    array7[x] = np.array(nums)
print(array7)