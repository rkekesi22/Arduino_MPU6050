#include <Wire.h>

#define MPU_ADDR 0x68

//Will get signed data using I2C
int16_t accelX, accelY, accelZ;
float ax, ay, az;

void setup() {
  Wire.begin();
  Serial.begin(9600);
  Serial.println("I2C Scanner");

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);

  Wire.endTransmission();

  Serial.println("MPU6050 gyorsulás kiolvasás indul");
}

void loop() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6, true);

  // 16 bit --> High 8 bit | Low 8 bit
  accelX = Wire.read() << 8 | Wire.read();
  accelY = Wire.read() << 8 | Wire.read();
  accelZ = Wire.read() << 8 | Wire.read();

  //Get physical value - 16384 
  ax = accelX / 16384.0;
  ay = accelY / 16384.0;
  az = accelZ / 16384.0;

  Serial.print("X: "); Serial.print(ax); Serial.print("g ");
  Serial.print("Y: "); Serial.print(ay); Serial.print("g ");
  Serial.print("Z: "); Serial.print(az); Serial.print("g ");

  delay(500);
}
