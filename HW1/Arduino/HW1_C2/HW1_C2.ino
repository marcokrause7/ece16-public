// Constant Global Variables
const int buttonPin = 12;
const int debounceDelay = 50;
const unsigned long interval = 100;

// Global Variables
bool lastButtonState = HIGH;
unsigned long lastDebounceTime = 0; // time from last button press, for debounce avoidance
bool isCounting = false;
unsigned long pausedDuration = 0; // time that passed while NOT being recorded
unsigned long counter = 0;  // time that has been recorded
unsigned long lastPrintTime = 0;  // last time counter was printed

void setup() {
  pinMode(buttonPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  int currentButtonState = digitalRead(buttonPin);
  unsigned long now = millis();

  if(currentButtonState==LOW && lastButtonState==HIGH && (now - lastDebounceTime > debounceDelay)) { // detect change of button state from high to low
    lastDebounceTime = now;
    isCounting = !isCounting; // flip state of paused or recording
  }
  if(isCounting){ // time is now beginning to recorded
    counter = now - pausedDuration; // time elapsed while recording
  }
  else  {  // time is not being recorded(paused)
    pausedDuration = now - counter;  // time elapsed while paused
  }
  
  // Printing every 100ms without repeats and without missing a 100ms boundary. This also prints at same frequency while paused
  if (now - lastPrintTime >= interval) {
    lastPrintTime = now;
    Serial.println(counter/1000); // converts time to an integer number in seconds
  }
  lastButtonState = currentButtonState;
}
