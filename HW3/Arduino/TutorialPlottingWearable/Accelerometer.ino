// Global Constant variables
const int X_PIN = A0;
const int Y_PIN = A1;
const int Z_PIN = A2;


// Function Declarations

// Inside this function, assign all three input pins as inputs as we did earlier in Part 1
void setupAccelSensor() {
  pinMode(X_PIN, INPUT);
  pinMode(Y_PIN, INPUT);
  pinMode(Z_PIN, INPUT);

}

// Inside this function, read each of the pins and store them inside of ax, ay, az
// Remember that ax, ay, and az should be global variables so other code can have access to these values later
void readAccelSensor()  {
  ax = analogRead(X_PIN);
  ay = analogRead(Y_PIN);
  az = analogRead(Z_PIN);
}