#include <Wire.h>

// I2C address scanner

void setup() {
  // put your setup code here, to run once:
    Wire.begin();
    Serial.begin(9600);
    Serial.println("I2C Scanner");
}

void loop() {
  // put your main code here, to run repeatedly:
    char error, addr;
    int nDevices;
    Serial.println("Scanning...");
    for (int addr = 1; addr < 127; ++addr) {
        Wire.beginTransmission(addr);
        error = Wire.endTransmission();
        if (error == 0) {
            Serial.print("Device found at address 0x");
            if (addr < 16) {
                Serial.print("0");
            }
            Serial.print(addr, HEX);
            Serial.println();
            ++nDevices;
        }
    }
    if (nDevices == 0) {
        Serial.println("No Devices found");
    }
    delay(5000);
}
