### Digital Clock Implementation Using Arduino Nano

We would like to implement a digital clock using Arduino Nano. The Arduino is connected to an I2C bus that has a Real Time Chip (RTC-DS1307) that provides time-stamps when requested and a 2-rows I2C LCD (lcd1602) that displays characters in 32 characters spread on 16 columns and 2 rows. The goal is to configure the RTC chip in the initialization of the Arduino to start counting from 23:35:00 (hour 23, minute 35, 00 seconds) and display the current time on the LCD every second. The LCD I2C driver is a bit complex so a simple version of it has been provided in the code.


Workspace
The work environment for the exercise can be found in the following Wokwi workspace.

Wokwi project: [Link(opens in a new tab)](https://wokwi.com/projects/456609267341323265)

Arduino Nano reading data from an RTC chip and displaying on LCD the current time
<img width="1248" height="824" alt="image" src="https://github.com/user-attachments/assets/ab11e7d6-59c9-4727-9d66-01e7671c6397" />

I2C Project Demo

### Task 0 - Get Familiar with the Arduino I2C Commands
```#include <Wire.h>``` 
is the Arduino library to handle the I2C bus. Here are some basic commands and their actions:

Arduino Command	Action
```Wire.beginTransmission(slaveAddress);```	Output a start bit then the slave address on the SDA
```Wire.write(byte);```	Write byte to the I2C Tx buffer
```Wire.endTransmission(false);```	Transmit the Tx Buffer on the SDA
```Wire.endTransmission(true);```	Output a stop bit on the SDA
```Wire.requestFrom(slaveAddress, numBytes);```	Transmit slave address on the SDA and send numBytes acknowledgments after each received byte. Also stores the received bytes in the receive buffer.
```Wire.read();```	Reads one byte from the receive buffer
### Task 1 - Smoke test:
To Do: Run the Wokwi simulation

Results: Nothing should happen (LCD is off)
<img width="1248" height="848" alt="image" src="https://github.com/user-attachments/assets/4a256beb-7979-4be8-a6b7-15a70518b0d4" />

Nothing is running, the LCD is off
I2C Project - Smoke Test

### Task 2: Find the I2C Address of the LCD.

To Do: Find the I2C address from the LCD Datasheet and update the following #define in the code

```#define LCD_I2C_ADDRESS 0x00``` 
Results: The LCD should displays “Digital Clock”

The LCD is on and displaying on the first line "Digital Clock"
<img width="1248" height="836" alt="image" src="https://github.com/user-attachments/assets/a42f558b-87c2-4ebd-bc94-2e6f227dc096" />

I2C LCD Configured

### Task 3: Implement the RTC init function
```
void rtcInit() {
 / *TODO: Your code starts here* /

 / *TODO: Your code ends here* /
}
```
To Do: Implement the RTC init function to configure the RTC chip to start timing from 23:35:00.

Read the data sheet of the RTC to get the i2c address and set it in the code
```#define RTC_I2C_ADDRESS 0x00```
Read the data sheet of the RTC to know how to configure the chip
Configuring the chip is done by starting a write session using the i2c address of the RTC chip followed by the data needed to configure the start time
Consider using the convertToBCD function to convert decimal numbers to binary
```byte convertToBCD(byte val);```
Read the time using a read session to confirm that the RTC was configured correctly
Consider using the convertToDecimal function to convert binary numbers to decimal
```byte convertToDecimal(byte val);```
Use the Serial.print function from Arduino to debug and display the read data on the serial terminal.
Consider using the getDigits function to convert numbers to do digits string with a leading zero
```String getDigits(byte number);```
Results: You should read on the serial terminal the data you have written (hopefully hours 23 minutes 35 and seconds 00)

Serial Terminal

Configured Time: 23:35:00

The serial terminal showing the configured time
<img width="1224" height="748" alt="image" src="https://github.com/user-attachments/assets/f5d7de93-d156-4ecd-9be1-67f3ac4e44e6" />

I2C RTC Configured

### Task 4: Start implementing the main loop function
```
void loop() {
 // put your main code here, to run repeatedly:

 / *TODO: Your code starts here* /


 / *TODO: Your code ends here* /
}
```
To Do: Read the RTC time every 1000ms

In the main loop function open a read session and read the hours, minutes and seconds

Display them on the serial terminal for debugging and testing

Add delay 1000 ms at the end of the loop to run the loop every 1 second

Results: You should read on the serial terminal the updated time every second.
<img width="1178" height="1048" alt="image" src="https://github.com/user-attachments/assets/94111ee9-2714-40b7-9908-4ff4ed3654d8" />

Reading the time from he RTC chip over I2C and displaying the current time on the serial terminal every 1 second
I2C RTC - Read Current Time

### Task 5: Use the implemented LCD driver to display the time on the second row of the LCD

To Do: Display time on the LCD in the second row

Use the lcd_displayCharacter function to display one character on the LCD in a given column (col) and row

```void lcd_displayCharacter(int col, int row, char character);```
Results: You should read the updated time on the LCD every second.

Arduino Nano reading data from an RTC chip and displaying on LCD the current time
<img width="1160" height="1008" alt="image" src="https://github.com/user-attachments/assets/e87d081f-f75c-41b4-8216-fde67febb172" />

Digital Clock Running
