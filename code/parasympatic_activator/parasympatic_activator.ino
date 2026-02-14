#include "Wire.h"
#include "I2Cdev.h"
#include "MPU6050.h"
#include "math.h"
#include "C:\Users\Ari-Pekka\Desktop\koulu\Kandi\fftw3.h"

int16_t ax, ay, az;
int16_t gx, gy, gz;
bool resetDo = false;
int16_t gravityX;
int16_t gravityY;
int16_t gravityZ;
int16_t measuredX;
int16_t measuredY;
int16_t measuredZ;
struct data {
  byte X;
  byte Y;
  byte Z;
};

/**
 lähettämällä "r" serial monitorilla resetoi MPU6050 XYZ vektorit sen hetkisen suuntiman kans. Muuten bootissa
*/
void gravityReset(){
  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c == 'r') {        
      resetDo = false;
    }
  }
  if (resetDo == false){
     gravityX = data.X;
     gravityY = data.Y;
     gravityZ = data.Z;
     resetDo = true;
}


/**
tallentaa MPU kiihtyvyystiedot
*/
void getMotion(){
  MPU6050.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
}

void setup() {
  Serial.begin(31250);
  Wire.begin();
  mpu.initialize();

}

void loop() {
  gravityReset();
  getMotion();
  
}
