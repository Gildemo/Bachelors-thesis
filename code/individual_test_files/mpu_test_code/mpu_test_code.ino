#include "Wire.h"       
#include "I2Cdev.h"     
#include "MPU6050.h"    
#include "Math.h"
#include "arduinoFFT.h"

MPU6050 mpu;
int16_t ax, ay, az;
int16_t gx, gy, gz;

bool resetDo = false;
int16_t gravityX;
int16_t gravityY;
int16_t gravityZ;
int16_t measuredX;
int16_t measuredY;
int16_t measuredZ;

struct MyData {
  byte X;
  byte Y;
  byte Z;
};

MyData data;

void setup()
{
  Serial.begin(115200);
  Wire.begin();
  mpu.initialize();
  mpu.setDLPFMode(MPU6050_DLPF_BW_5);
  //pinMode(LED_BUILTIN, OUTPUT);
}

void loop()
{
  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c == 'r') {        // send 'r' to recalibrate
      resetDo = false;
    }
  }
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
  //data.X = map(ax, -17000, 17000, 0, 100); // X axis data
  //data.Y = map(ay, -17000, 17000, 0, 100); 
  //data.Z = map(az, -17000, 17000, 0, 100);  // Y axis data
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
  if (resetDo == false){
     gravityX = ax;
     gravityY = ay;
     gravityZ = az;
     resetDo = true;
  }
  delay(1);
  //Serial.print("Axis X = ");
  //Serial.print(data.X);
  //Serial.print(",");
  //Serial.print("Axis Y = ");
  //Serial.print(data.Y);
  //Serial.print(",");
  //Serial.print("Axis Z  = ");
  //Serial.print(data.Z);
  measuredX = ax - gravityX;
  measuredY = ay - gravityY;
  measuredZ = az - gravityZ;
  Serial.print(millis());
  Serial.print(",");
  Serial.println(sqrt((measuredX * measuredX) + (measuredY * measuredY) + (measuredZ * measuredZ)));
}