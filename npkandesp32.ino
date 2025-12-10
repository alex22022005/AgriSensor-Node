#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD Address and Size
LiquidCrystal_I2C lcd(0x27, 16, 2);

// NPK Sensor and Soil Sensor Pins
#define RS485_RX_PIN 16 // RX pin for RS485 to UART
#define RS485_TX_PIN 17 // TX pin for RS485 to UART

// Structures for NPK and Soil Data
struct NPKData {
  float nitrogen;
  float phosphorus;
  float potassium;
};

struct SoilData {
  float temperature;
  float moisture;
};

// Function to initialize components
void setup() {
  // Initialize Serial Communication
  Serial.begin(9600);

  // Initialize LCD
  lcd.init();
  lcd.backlight();

  // Initialize RS485 communication
  Serial2.begin(9600, SERIAL_8N1, RS485_RX_PIN, RS485_TX_PIN);

  lcd.setCursor(0, 0);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();
}

// Function to read data from the NPK sensor
NPKData readNPK() {
  NPKData npk;

  // Send request to NPK sensor (Replace with the actual request command)
  byte requestCommand[] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x06, 0xC5, 0xCD};
  Serial2.write(requestCommand, sizeof(requestCommand));
  delay(100);

  // Read response from NPK sensor
  if (Serial2.available() > 0) {
    byte response[11];
    Serial2.readBytes(response, 11);

    // Parse response into NPK values
    npk.nitrogen = (response[3] << 8 | response[4]) / 10.0;
    npk.phosphorus = (response[5] << 8 | response[6]) / 10.0;
    npk.potassium = (response[7] << 8 | response[8]) / 10.0;
  }

  return npk;
}

// Function to read data from the Soil sensor
SoilData readSoil() {
  SoilData soil;

  // Send request to Soil sensor (Replace with the actual request command)
  byte requestCommand[] = {0x02, 0x03, 0x00, 0x00, 0x00, 0x02, 0x65, 0xCB};
  Serial2.write(requestCommand, sizeof(requestCommand));
  delay(100);

  // Read response from Soil sensor
  if (Serial2.available() > 0) {
    byte response[7];
    Serial2.readBytes(response, 7);

    // Parse response into Soil temperature and moisture values
    soil.temperature = (response[3] << 8 | response[4]) / 10.0;
    soil.moisture = (response[5] << 8 | response[6]) / 10.0;
  }

  return soil;
}

// Function to display sensor data on the LCD
void displayData() {
  NPKData npk = readNPK();
  SoilData soil = readSoil();

  // Display NPK Data
  lcd.setCursor(0, 0);
  lcd.print("N:");
  lcd.print(npk.nitrogen);
  lcd.print(" P:");
  lcd.print(npk.phosphorus);
  lcd.print(" K:");
  lcd.print(npk.potassium);

  // Display Soil Data
  lcd.setCursor(0, 1);
  lcd.print("T:");
  lcd.print(soil.temperature);
  lcd.print("C M:");
  lcd.print(soil.moisture);
}

void loop() {
  displayData();
  delay(2000); // Update every 2 seconds
}
