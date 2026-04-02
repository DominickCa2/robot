#include <Wire.h>

#define ADDR 0x68

void setup() {
  // put your setup code here, to run once:
    Wire.begin();
    Serial.begin(9600);
    Serial.println("Reading From MPU 6050");
    wake_up();
}

void loop() {
    short acc_x = get_accel('x');
    Serial.print("acc_x: ");
    Serial.print(accel_g(acc_x));
    Serial.println("g");

    short acc_y = get_accel('y');
    Serial.print("acc_y: ");
    Serial.print(accel_g(acc_y));
    Serial.println("g");

    short acc_z = get_accel('z');
    Serial.print("acc_z: ");
    Serial.print(accel_g(acc_z));
    Serial.println("g");

    delay(500);
}

float accel_g(short acc) {
    // Convert unscaled count to g's
    // Default 2g
    return acc / 16384.0;
}

void wake_up() {
    // Take the MPU out of low power sleep mode
    Wire.beginTransmission(ADDR);
    Wire.write(0x6B); // 0x6B = PWR_MGMT_1
    Wire.write(0x00);
    Wire.endTransmission(true);
}

short get_accel(char axis) {
    short acc;
    byte hreg;
    byte lreg;
    switch (axis) {
        case 'x':
            hreg = 59; break;
        case 'y':
            hreg = 61; break;
        case 'z':
            hreg = 63; break;
        default:
            Serial.println("get_accel: bad axis argument");
            return 0;
    }
    lreg = hreg + 1;

    Wire.beginTransmission(ADDR);
    // acc_x at 0x59 (H) and 0x60 (L)
    Wire.write(hreg);
    Wire.endTransmission(false);
    Wire.requestFrom(ADDR, 2);
    byte msb = Wire.read();
    byte lsb = Wire.read();
    Wire.endTransmission();
    acc = (msb << 8) | lsb;
    return acc;
}
