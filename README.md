This circuit is designed to simulate an over-temperature warning system using the PIC16F887 microcontroller. It monitors temperature using two sensors, and compares their readings to room temperature.

In this simulation, the temperature threshold is set to 80°C. If either sensor detects a temperature higher than 80°C, the system will trigger an alert in the following ways:

A buzzer will sound with a “beep-beep” alarm to signal the warning.

At the same time, the location (Sensor 1 or Sensor 2) and the measured temperature will be displayed in real time on a 7-segment LED display.

The circuit also includes two push buttons with specific functions:

<img width="273" height="101" alt="image" src="https://github.com/user-attachments/assets/6dbb7d0c-b943-45ae-935a-ee037c1fe741" />

- Reset button: Stops the buzzer when an over-temperature warning occurs.

- BT1 button: Switches the display to show the current temperature of either Sensor 1 or Sensor 2.
