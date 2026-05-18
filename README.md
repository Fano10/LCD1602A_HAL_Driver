# LCD1602A Driver

## Description

This project is a driver for the LCD1602A display, widely used in the Arduino community as well as with other microcontrollers.
The driver provides several APIs to control the display and execute different types of instructions and display operation depending on the application's need. One of its main advantages is the ability to create custom characters.

## Features

- Display initialization
- Character and string display
- Custom character generation
- Cursor control
- Display control
- DDRAM and CGRAM management

## Technologies Used

This project is fully developed using the C programming language.

## How to use

You simply need to include this folder in your current project.
If you are using the C programming language, no additional setup is required.

### Notes

- The `void HAL_LCD1602A_msp()` function must be implemented by the user. This function is used to control the microcontroller GPIO output connected to the LCD.
Refer to the function description for more details.
- Redefining the `void HAL_LCD1602A_Delay()` function is also recommended in order to achieve cleaner and potentially non-blocking delay management in you application. However, even if you do not redefine it, the driver should still work correctly if the processor clock frequency is around 16MHz.
- An option to enable or disable Busy Flag usage is also provided. However, Busy Flag support is not yet implemented in this version of the driver. Therefore, the driver currently relies entirely on **delays** for timing operations.

## Future Improvements

- Busy Flag support
- LCD read operation support

## Author

Rakotondrabe Miora Fanomezana