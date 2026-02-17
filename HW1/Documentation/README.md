
# ECE16 Lab 1 Report
Prepared by: Marco Krause

Date: 4/18/2025

**Tutorial_digital_communication**  is the tutorial code that teaches about using the GPIO pin to output 3.3V and 0V using digitalWrite(pin,HIGH) and digitalWrite(pin,LOW). We use a pull-up resistor to make the input to the digital pin LOW when button is pressed and HIGH when not pressed.

**Tutorial_serial_communication**   We set up the serial communication with the right baudrate we have in the serial monitor. We then read serial data from the computer to the MCU(Arduino Nano) that we wrote using the text editor in the Serial Monitor within the Arduino IDE.

**Challenge 1** has two parts. The first part involves blinking three external LEDs(Red, Blue, Yellow) of the Arduino at 3 different rates. Condition 1 (top left) shows the LED blinking at 1Hz. Condition 2 (top middle) shows the LED blinking at 5Hz. Condition 3 (top right) shows the LED at blinking at 10Hz. Condition 4(bottom left) shows the LED blinking at 1sec on 100ms off, Condition 5(bottom middle) shows the LED blinking at 200ms on 50ms off, Condition 6(bottom right) shows the LED blinking at 20ms on 10ms off.
This is achieved by setting the digital pins that control the LEDs to HIGH and LOW using digitalWrite at different time durations. For the first part, the LEDs are set to a specific frequency based on the color, and are on and off for the SAME lengths of time. For part 2, the LEDs are set to a specific frequency based on the color, and are on and off for DIFFERENT lengths of time. These were controlled through a helper function created called blinkLED where you specificy the digitial pin, the time on, and the time off. I also added a feature that allows for the LEDs to be selected through a specific sequence that can be toggled through by pressing the button.
Note that each LED was also connected with a current limiting resistor of value 220 ohms each. 

| ![Gif of Condition1](Fig/c1_part1_a.gif) | ![Gif of Condition2](Fig/c1_part1_b.gif) | ![Gif of Condition3](Fig/c1_part1_c.gif) |
|----|----|----|
| ![Gif of Condition1](Fig/c1_part2_a.gif) | ![Gif of Condition2](Fig/c1_part2_b.gif) | ![Gif of Condition3](Fig/c1_part2_c.gif) |

**Challenge 2** In this challenge, we made a stopwatch that can be toggled on where the time is running in whole seconds and can be paused which is toggled through a button. The time is printed to the serial monitor at a rate of 100ms. We use serial communication and the millis function to send timer data to the serial monitor.

![Gif of Challenge 2](Fig/c2.gif)


**Challenge 3** In this challenge, we created a continuation of the stopwatch- with modifications. We created a timer that can be incremented by pressing a button, with a built in countdown that begins after a 3-second wait going to zero. Same as before, we send the timer data to the serial monitor with serial communication and millis.

![Gif of Challenge 3](Fig/c3.gif)