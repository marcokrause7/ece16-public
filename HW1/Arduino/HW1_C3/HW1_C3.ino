// Constant Global Variables
const int buttonPin = 12;
const int debounceDelay = 50;
const unsigned long interval = 100;

// Global Variables
bool lastButtonState = HIGH;
unsigned long lastDebounceTime = 0; // time from last button press, for debounce avoidance
unsigned long lastPrintTime = 0;  // last time counter was printed
unsigned long waitTimeStart = 0;
unsigned long lastCountdownTime = 0;
unsigned int timer = 0;

// Function Prototypes

void setup() {
  pinMode(buttonPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  int currentButtonState = digitalRead(buttonPin);
  unsigned long now = millis();

  if(currentButtonState==LOW && lastButtonState==HIGH && (now - lastDebounceTime > debounceDelay)) { // Button pushed and debounced
    lastDebounceTime = now;
    if(now - waitTimeStart < 3000)  { // if waitTime hasn't completely elapsed
      timer++; // timer increase
      waitTimeStart = now; // reset waitTime
    }
    else  {
      waitTimeStart = now; // reset waitTime
    }
  }

  //  Countdown of timer
  if((now - waitTimeStart >= 3000) && (timer > 0) && (now - lastCountdownTime >= 1000)){ // wait time of 3 seconds has elapsed and timer greater than 0
    timer--;      //  Timer decrements
    lastCountdownTime = now; // resets lastCountdownTime
  }
  
  // Printing every 100ms without repeats and without missing a 100ms boundary
  if (now - lastPrintTime >= interval) {
    lastPrintTime = now;
    Serial.println(timer); // prints timer(integer)
  }
  lastButtonState = currentButtonState;
}
