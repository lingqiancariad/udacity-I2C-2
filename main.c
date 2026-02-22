#include <Wire.h>

// I2C Devices Addresses
#define RTC_I2C_ADDRESS 0x68
#define LCD_I2C_ADDRESS 0x27  

#define RTC_CFG_START_HH 23
#define RTC_CFG_START_MM 55
#define RTC_CFG_START_SS 01

// LCD: Define bit masks for control bits
#define LCD_I2C_CTRL_BACKLIGHT 0x08  // Backlight is on bit 3
#define LCD_I2C_CTRL_EN 0x04         // Enable bit
#define LCD_I2C_CTRL_RW 0x02         // Read/Write bit (not used here, just for completeness)
#define LCD_I2C_CTRL_RS 0x01         // Register select bit

byte Global_bHours = 0;
byte Global_bMinutes = 0;
byte Global_bSeconds = 0;


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200); // Initializing the serial port to be used for debugging
  Wire.begin();
  
  rtcInit();    // Initialize RTC
  lcdInit();    // Initialize LCD

  //Display on the first row of the LCD: Digital Clock
  lcd_displayCharacter(0, 0, 'L');
  lcd_displayCharacter(1, 0, 'o');
  lcd_displayCharacter(2, 0, 'n');
  lcd_displayCharacter(3, 0, 'g');
  lcd_displayCharacter(4, 0, ' ');
  lcd_displayCharacter(5, 0, 'L');
  lcd_displayCharacter(6, 0, 'i');
  lcd_displayCharacter(7, 0, 'v');
  lcd_displayCharacter(8, 0, 'e');
  lcd_displayCharacter(9, 0, ' ');
  lcd_displayCharacter(10, 0, 'C');
  lcd_displayCharacter(11, 0, 'a');
  lcd_displayCharacter(12, 0, 'r');
  lcd_displayCharacter(13, 0, 'i');
  lcd_displayCharacter(14, 0, 'a');
  lcd_displayCharacter(15, 0, 'd');

}

void loop() {
  // Start read session and read time
  rtc_vdReadTime(RTC_I2C_ADDRESS);
  // Display on the serial terminal for debugging
  serial_vdPrintTime("Current Time: ");

  //  Convert the received numbers to string and display digit by digit on the LCD
  String strNum = getDigits(Global_bHours);
  lcd_displayCharacter(0, 1, strNum[0]);
  lcd_displayCharacter(1, 1, strNum[1]);
  lcd_displayCharacter(2, 1, ':');
  strNum = getDigits(Global_bMinutes);
  lcd_displayCharacter(3, 1, strNum[0]);
  lcd_displayCharacter(4, 1, strNum[1]);
  lcd_displayCharacter(5, 1, ':');
  strNum = getDigits(Global_bSeconds);
  lcd_displayCharacter(6, 1, strNum[0]);
  lcd_displayCharacter(7, 1, strNum[1]);

  //Wait 1 second then repeat everything again
  delay(1000);
}

void rtcInit() {
  // Configure time - Write to RTC slave the configured time
  Wire.beginTransmission(RTC_I2C_ADDRESS);
  Wire.write(0x00); //Set subaddress - RTC memory address to start writing to
  Wire.write(convertToBCD(RTC_CFG_START_SS)); //Set seconds
  Wire.write(convertToBCD(RTC_CFG_START_MM)); //Set minutes
  Wire.write(convertToBCD(RTC_CFG_START_HH)); //Set hours
  Wire.endTransmission(true);

  //Debug - Read the time and print on the serial terminal
  rtc_vdReadTime(RTC_I2C_ADDRESS);
  serial_vdPrintTime("Configured Time: ");
}

void lcdInit() {
  sendCommand(0x33); // Necessary initialization sequence - check datasheet
  sendCommand(0x32); // Necessary initialization sequence - check datasheet
  sendCommand(0x28); // Function set: 4-bit mode, 2 lines, 5x8 dots
  sendCommand(0x0C); // Display on, cursor off, blink off
  sendCommand(0x06); // Entry mode set
  sendCommand(0x01); // Clear display
  delay(200);        // Allow commands to process
}

void lcd_displayCharacter(int col, int row, char character) {
  int row_offsets[] = { 0x00, 0x40, 0x14, 0x54 }; // Offsets for up to 4-line displays
  if (row > 3) {
    row = 3;  // We can only handle up to 4 rows
  }
  if (row < 0) {
    row = 0;  // Ensure row is not negative
  }
  sendCommand(0x80 | (col + row_offsets[row])); // Set DDRAM address
  sendData(character);  // Send character to display at current cursor position
}

void sendCommand(byte command) {
  sendByte(command, 0);
}

void sendData(byte data) {
  sendByte(data, LCD_I2C_CTRL_RS);
}

void sendByte(byte data, byte mode) {
  byte highNibble = data & 0xF0;     // Get high nibble
  byte lowNibble = (data << 4) & 0xF0; // Get low nibble

  sendHalfByte(highNibble | mode | LCD_I2C_CTRL_BACKLIGHT); // Send high nibble
  sendHalfByte(lowNibble | mode | LCD_I2C_CTRL_BACKLIGHT);  // Send low nibble
}

void sendHalfByte(byte data) {
  Wire.beginTransmission(LCD_I2C_ADDRESS);
  Wire.write(data | LCD_I2C_CTRL_EN);  // En high
  Wire.endTransmission();

  Wire.beginTransmission(LCD_I2C_ADDRESS);
  Wire.write(data & ~LCD_I2C_CTRL_EN); // En low
  Wire.endTransmission();
}

byte convertToDecimal(byte val) { // Converts from BCD to decimal
  return ( (val / 16 * 10) + (val % 16) );
}

byte convertToBCD(byte val) { // Converts from decimal to BCD
  byte tens = val / 10;  // Extract tens digit
  byte units = val % 10; // Extract units digit
  return (tens << 4) | units; // Shift tens digit to high nibble and combine with units
}

// Convert to string and keep the leading 0 (2 digits base)
String getDigits(byte number) {
    String numberString = (number < 10) ? "0" + String(number) : String(number);
    return numberString;
}

void rtc_vdReadTime(byte bSlaveAddress) {
  // Start read session and read 3 bytes starting from memory address 0x00
  Wire.beginTransmission(RTC_I2C_ADDRESS); //Start read session
  Wire.write(0x00); //subaddress - RTC memory address
  Wire.endTransmission(false); //Send the previous write but don't send a stop bit
  Wire.requestFrom(RTC_I2C_ADDRESS, 3); //Receive 3 bytes and send 3 acknowledgments 
  // Read from Rx bufer byte by byte and convert them from binary to decimal
  byte data_rx = Wire.read();
  Global_bSeconds = convertToDecimal(data_rx);
  data_rx = Wire.read();
  Global_bMinutes = convertToDecimal(data_rx);
  data_rx = Wire.read();
  // Before converting remove the unused bits (read datasheet of the RTC)
  Global_bHours = convertToDecimal(data_rx & 0b111111);
  // Send stop bit
  Wire.endTransmission(true);
}

void serial_vdPrintTime(String strLabel) {
  Serial.print(strLabel);
  Serial.print(getDigits(Global_bHours));
  Serial.print(':');
  Serial.print(getDigits(Global_bMinutes));
  Serial.print(':');
  Serial.println(getDigits(Global_bSeconds));
}
