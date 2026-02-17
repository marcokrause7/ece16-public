const int BUTTON_PIN = 12; // map BUTTON_PIN to the GPIO pin we're using
const int LED_PIN = 5; // map LED_PIN to the GPIO pin to drive the LED
void setup()
{
     //initialize button_pin as an input
     pinMode(BUTTON_PIN, INPUT);
     //initialize digital pin LED_BUILTIN as an output
     pinMode(LED_PIN, OUTPUT);
}

void loop() {
      // if the button is pushed down, turn on the LED
     if (digitalRead(BUTTON_PIN) == LOW) {
          digitalWrite(LED_PIN, HIGH);     
     }
     // if the button isn't pushed down, turn the LED off
     else {
          digitalWrite(LED_PIN, LOW); // turn the LED off
     }
}
