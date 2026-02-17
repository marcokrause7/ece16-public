#include ""
const int MOTOR_PIN = 3;  //  Define the Pin for PWM

void setupMotor() {  //  In this function, configure the PWM output and attach it to the motor pin as we did in Part 1
  pinMode(MOTOR_PIN, OUTPUT);
}


void activateMotor(int motorPower)  { //  This function will simply write the output to the analog pin by setting the duty cycle of the PWM to motorPower.
  analogWrite(MOTOR_PIN, motorPower); //  8-bit, 0-255 range
}

void deactivateMotor()  { //  In this function, set the duty cycle of the PWM to 0 (writing 0 to the analog pin)
  analogWrite(MOTOR_PIN, 0);  //  full stop
}