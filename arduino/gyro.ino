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
    short gyro_x = get_gyro('x');
    Serial.print("gyro_x: ");
    Serial.print(convert_gyro(gyro_x));
    Serial.println("°/s");

    short gyro_y = get_gyro('y');
    Serial.print("gyro_y: ");
    Serial.print(convert_gyro(gyro_y));
    Serial.println("°/s");

    short gyro_z = get_gyro('z');
    Serial.print("gyro_z: ");
    Serial.print(convert_gyro(gyro_z));
    Serial.println("°/s");

    delay(500);
}

float convert_gyro(short gyro) {
    // Convert unscaled count to g's
    // Default 2g
    return 250 * (gyro / 32768.0);
}

void wake_up() {
    // Take the MPU out of low power sleep mode
    Wire.beginTransmission(ADDR);
    Wire.write(0x6B); // 0x6B = PWR_MGMT_1
    Wire.write(0x00);
    Wire.endTransmission(true);
}

short get_gyro(char axis) {
    short gyro;
    byte hreg;
    switch (axis) {
        case 'x':
            hreg = 67; break;
        case 'y':
            hreg = 69; break;
        case 'z':
            hreg = 71; break;
        default:
            Serial.println("get_accel: bad axis argument");
            return 0;
    }

    Wire.beginTransmission(ADDR);
    // acc_x at 0x59 (H) and 0x60 (L)
    Wire.write(hreg);
    Wire.endTransmission(false);
    Wire.requestFrom(ADDR, 2);
    byte msb = Wire.read();
    byte lsb = Wire.read();
    Wire.endTransmission();
    gyro = (msb << 8) | lsb;
    return gyro;
}
