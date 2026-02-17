// Global variables to store accelerometer values
int ax = 0;
int ay = 0;
int az = 0;

// Function Declarations
void setupAccelSensor();
void readAccelSensor();

void setup() {
  Serial.begin(9600);
  setupAccelSensor(); // initialize accelerometer pins
}

void loop() {
  readAccelSensor();  // grab current accel readings

  // Print data to Serial Plotter (CSV format)
  Serial.print(ax);
  Serial.print(",");
  Serial.print(ay);
  Serial.print(",");
  Serial.println(az);

  delay(100);  // reduce noise, increase readability
}
