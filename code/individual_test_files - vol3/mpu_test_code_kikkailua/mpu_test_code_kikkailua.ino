#include "Wire.h"
#include "I2Cdev.h"
#include "MPU6050.h"
#include "Math.h"
#include "arduinoFFT.h"


MPU6050 mpu;

int16_t ax, ay, az;
int16_t gx, gy, gz;
const int sample_size = 512; //tähän arvoksi 512,1024 Tää on samplen koko
unsigned long timer;
double sampling_rate = 50; // tähän arvoksi 50,100 etc. Tää on nopeus mil otetaan
unsigned int sampling_period_micros;
unsigned long microseconds;
float vReal[sample_size];
float vImag[sample_size];
ArduinoFFT<float> FFT = ArduinoFFT<float>(vReal, vImag, sample_size, sampling_rate);
int16_t gravityX;
int16_t gravityY;
int16_t gravityZ;
int16_t measuredX;
int16_t measuredY;
int16_t measuredZ;

void resetMPU(){
     mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
     gravityX = ax;
     gravityY = ay;
     gravityZ = az;
};

void setup()
{
  Serial.begin(115200);
  Wire.begin();
  mpu.initialize();
  mpu.setDLPFMode(MPU6050_DLPF_BW_5);
  sampling_period_micros = round(1000000*(1.0/sampling_rate));
  //pinMode(LED_BUILTIN, OUTPUT);
  resetMPU();
}
void loop()
{
  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c == 'r') {        // send 'r' to recalibrate
      resetMPU();
    }
  }
  microseconds = micros();
  for(int i=0; i<sample_size; i++)
  {
    mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
    measuredX = ax - gravityX;
    measuredY = ay - gravityY;
    measuredZ = az - gravityZ;
    double magnitude = sqrt((double)measuredX*measuredX + (double)measuredY*measuredY + (double)measuredZ*measuredZ);
    vReal[i] = magnitude;
    vImag[i] = 0;
    while(micros() - microseconds < sampling_period_micros){
        //empty loop
      }
    microseconds += sampling_period_micros;
   }
   FFT.windowing(FFTWindow::Hamming, FFTDirection::Forward);
   FFT.compute(FFTDirection::Forward);
   FFT.complexToMagnitude();
   double x = FFT.majorPeak();
   double RR = x * 60;
   Serial.println(RR, 2);
}