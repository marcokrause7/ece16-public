// Initialize Global Variables to be used across all files
int sampleTime = 0; // Time of last sample (in Sampling tab)
int currentState = -1;  // set currentState to a "loading" state
int previousState = -1; // set previousState to a "loading" state such no change is recorded
const int noise = 15; // boundary of noise that occurs with the accelerometer at rest
// Acceleration values recorded from the readAccelSensor() function
int ax = 0;
int ay = 0;
int az = 0;

// Previous sample of acceleration values recorded from readAccelSensor() function
int prev_ax = 0;
int prev_ay = 0;
int prev_az = 0;

void setup() {
     setupAccelSensor();
     setupDisplay();
     Serial.begin(9600);
}

void loop() {
  // Store previous sample for comparison
  prev_ax = ax;
  prev_ay = ay;
  prev_az = az;
  // Only want to get samples at our desired sampling rate and when there is space in the buffer
  if(sampleSensors() && Serial.availableForWrite()) {
    currentState = detectGesture();
    if(currentState != previousState) {
      printGesture(); // only print when gesture state changes
    }
  }
  previousState = currentState; // update previous gesture state to the current one for the next loop
}



// Design notes
// normally sits at 340 for x and y. z is 420 upright and 275 upside down
// account for noise, based when stationary it is +/-10
// gesture 0: stationary upright 340, 340, 420
// gesture 1: stationary upside-down 340, 340, 275
// gesture 2: shaking
    // when stationary, can be at any orientation- needs to look at change from average of values. How to determine what's the new average? Take the average of the last second of samples and push out the oldest sample of the set with the latest one. Or.. do this: check previous sample with latest sample, if larger than noise threshold label gesture as shaking.
    // Comparing sample to sample might clear gesture status too quickly especially detecting "shaking". Fix: hold "shaking" gesture status for about 1 second before checking again for gestures
    // Consider edge case when not "shaking", but also not in position of gesture 0 or 1. Call it tilted?
   
// Updates
    // Tilted edge case overwhelmed the serial monitor while shaking between statuses of shaking and tilted. To implement better, need "shaking" gesture status hold- something small like 250ms or less. Or instead observe maintained tilted conditions for 250ms before updating to "tilted" from "shaking"