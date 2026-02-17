
# ECE16 Lab 4 Report
Prepared by: Marco Krause

Date: 6/6/2025

**Tutorials**

**Tutorial 1: Offline Data Analysis**
In this tutorial, we went over how to interact with data that we collect. We went over how to save and load csv data, how to parse them for data storage, processing, and plotting. We then use modules in our custom library "ECE16Lib" to communicate with our MCU and create circular lists with our accelerometer data and times that were sent with "TutorialPlottingWearable" MCU Arduino code. The L1-Norm was calculated of the three accelerometer values to get a overall magnitude to capture the overall movement features that are happening. We then created a file called "tutorial_io.py to create and store a .csv called "accelerometer.csv" in data that we captured by walking in a 10 second window. We plotted it and tried showing/counting the periods of the steps in our L1-Norm graph.

![png of Tutorial 1](Fig/6steps_10s_50Hz.png)

**Tutorial 2: Digital Signal Processing**
In this tutorial, we created a Digital Signal Processing(DSP) module in our "ECE16Lib" custom library. We delve into the different signal processing: L1-Norm, Moving Average filter, Detrending, Gradient, low-pass/high-pass filters(Butterworth), and post-signal processing(detecting peaks within thresholds). We then tested this module in our library in "tutorial_dsp_module.py" with given data.

![png of Tutorial 2](Fig/tutorial2.png)

**Tutorial 3: Pedometer Class**
In this tutorial, we created a class in order to call the appropriate files in our library as well as create modular methods and attributes to perform DSP for our pedometer measurements. We created the Pedometer class as "Pedometer.py" as a module in our custom library "ECE16Lib".
We then tested our pedometer classs by instantiating an object from our custom class to process, detect, and label our steps of offline data that we were given. This was done in a file called "tutorial_pedometer.py".
We lastly performed the same steps as before in "tutorial_pedometer_online.py", but with online data that we stream live and capture for a 5 second window. After we collect our data, we perform the same processes as before to label our steps for that time period.

![png of Tutorial 3: Offline](Fig/tutorial3_offline.png)
![png of Tutorial 3: Online](Fig/tutorial3_online.png)

**Challenges**

**Challenge 1: Heuristic Step Counter** 
In this challenge, we were assigned to come up with our own step counting logic using what we learned about system processing and post-processing. We used our own DSP module from our custom package that we imported to process a raw signal from our accelerometer so that we can measure accurately how many steps we took. I adopted the same processing pipeline that we did for tutorial 2 and got the L1-norm to characterize the magnitude of the overall motion, Detrended it by grabbing a moving average to minimize drift(I was messing around with the window size and found that the original 20 was perfect. Increasing/decreasing from there moved made the peaks not line up), passed it through a low-filter to get rid of the extra noise that was in our periods of interest, and shifted the threshold to 10 and 25 which was a surprisingly tight spread. We did this over the offline data we collected and stored in "accelerometer.csv".

![png of Challenge 1: Before Filtering](Fig/6steps_10s_50Hz.png)
![png of Challenge 1: After Filtering](Fig/challenge1.png)

**Challenge 2: Performance Analysis**
In this challenge, we needed to see how our pedometer performed over many trials with different subjects. We did 10 trials per subject-- steps ranged from 3-30 steps. Subject 1 was myself with the device in my left hand(dominant), subject 2 was my Nicole with the device in her right dominant hand, subject 3 was also Nicole with the device secured in the enclosed chest pocket of a tight fitting jacket that was zipped up.

It was fairly easy for myself to get my steps recorded because even though I was walking "normal", I knew how to walk so that the pedometer will work most successfully. I felt the few times I had to walk larger steps within the same 10 second window made me increase the frequency of steps such that my low pass filter or my moving average window messed up the results. To combat this, I adjusted the number of samples for future trials to maintain normal walking speeds.

As for Nicole, I told her to walk as normal as possible. With the device in her hand, it recorded quite well. Of course there are times where people don't step or swing in a very consistent rate which fell outside the filter's design limits.

With the device in Nicole's chest pocket, it was tricky getting the accelerometer to pick up her movements if she walked too lightly. She had to stomp a bit for it to pick up, again another thing to consider that is outside the current filter's design.

Overall, I think the design worked well. Most of the data was within 2 standard deviations, which is a good level of accuracy(minus the over-filtered high frequency step trials). The correlation coefficient was 0.62 which I feel after looking at the graph is pretty alright, but I think some of the outliers that threw it off like the times where I had to walk faster outside the low pass filter's limits. If I corrected that by adjusted, that would increase the R value quite a bit. Also, there is a positive bias that I noticed when looking at the graphs. I think that has something to do with the way I did the trials where the subject took their steps, took their last stride(last step), then brought their feet together resulting in the pedometer counting one more step. After looking at all the filtered graphs this was consistently the case. Overall correlation, accuracy, precision, and bias is within expectations.

Improvements: Expand design's limits to account for variations in a person's walking speed and weight shifts.

![png of Challenge 2: After Filtering](Fig/challenge2.png)


**Challenge 3: Online Pedometer**
In this challenge, it is a lot similar to "tutorial_pedometer_online.py". I made adjustments such that the OLED is displaying the step count incrimentally over time. I adjusted the arduino code such that it looks for a serial command that starts with "Step Count: " and displays the command on the display along with wearable to indicate the serial connection between the MCU and the python script.

Latency of my algorithm: so my average sampling rate is showing 42 Hz when we started with 50Hz. This is due to latencies from analog reads, having multiple calls to display info on the OLED screen, serial printing on the VS Code terminal, and then doing string manipulations.
So if I'm doing about 42Hz, that's about 23.8ms per sample. If my target is 50Hz, that would be a target of 20ms per sample-- about a 3.8ms loss per sample.

![Gif of Challenge 3: After Filtering](Fig/challenge3.gif)