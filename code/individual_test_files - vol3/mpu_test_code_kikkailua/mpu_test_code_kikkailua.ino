#include "Wire.h"
#include "I2Cdev.h"
#include "MPU6050.h"
#include "Math.h"
#include "arduinoFFT.h"


MPU6050 mpu;

int16_t ax, ay, az;
int16_t gx, gy, gz;
const int sample_size = 2048;
unsigned long timer;
double sampling_rate = 100;
unsigned int sampling_period_micros;
unsigned long microseconds;
float vReal[sample_size];
float vImag[sample_size];
ArduinoFFT<float> FFT = ArduinoFFT<float>(vReal, vImag, sample_size, sampling_rate);

void setup()
{
  Serial.begin(115200);
  Wire.begin();
  mpu.initialize();
  sampling_period_micros = round(1000000(1.0/sampling_rate));
  //pinMode(LED_BUILTIN, OUTPUT);
}

void loop()
{
  microseconds = micros();
  for(int i=0; i<sample_size; i++)
  {
    mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
    double magnitude = sqrt((double)ax*ax + (double)ay*ay + (double)az*az);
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
   Serial.println(x, 2);
}