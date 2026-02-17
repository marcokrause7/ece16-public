// Global Variables
const int BUTTON_PIN = 12; // maps out BUTTON_PIN to GPIO pin
const int RED_LED_PIN = 5; // maps out LED_PIN to digital pin 5
const int BLUE_LED_PIN = 4; // maps out LED_PIN to digital pin 5
const int YELLOW_LED_PIN = 3; // maps out LED_PIN to digital pin 5
const unsigned long debounceDelay = 50; // time of 50ms between button pushes to prevent additional inadvertent operations from the button vibrations

// Variables
unsigned long lastDebounceTime = 0; // time from the last moment the button was pushed
bool lastButtonState = HIGH;
int count = 0; // initialized number of times button is pressed(will go from 0 to 3)

// Helper Function Prototypes
void blinkLED(int pin, int duration1, int duration2);


void setup() {
  // initialize BUTTON_PIN to input
  pinMode(BUTTON_PIN, INPUT);

  // initialize red, blue, yellow LED digital pins to outputs
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BLUE_LED_PIN, OUTPUT);
  pinMode(YELLOW_LED_PIN, OUTPUT);
}

void loop() {
  int currentButtonState = digitalRead(BUTTON_PIN);
  // if button is pushed, record count that activates a specified LED with a unique blink frequency
  if(currentButtonState==LOW && lastButtonState==HIGH && (millis()-lastDebounceTime > debounceDelay))  { // execute if going from High(unpressed) to Low(pressed) state and if time between presses is >50ms
    lastDebounceTime = millis();
    count++;
    if(count>3)
      count = 0;
  } 
  lastButtonState = currentButtonState; //update last button state with current readout of button pin

  // reset LEDs
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(BLUE_LED_PIN, LOW);
  digitalWrite(YELLOW_LED_PIN, LOW);

  // blink LEDs at set frequencies
  if(count == 1)  {
    blinkLED(RED_LED_PIN, 1000, 100);
  }
  else if(count == 2) {
    blinkLED(BLUE_LED_PIN, 200, 50);
  }
  else if(count == 3) {
    blinkLED(YELLOW_LED_PIN, 20, 10);
  }
}


// Function Declarations
void blinkLED(int pin, int duration1, int duration2)  {
  digitalWrite(pin, HIGH);
  delay(duration1);
  digitalWrite(pin, LOW);
  delay(duration2);
}