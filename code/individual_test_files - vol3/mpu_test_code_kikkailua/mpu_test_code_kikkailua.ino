#include "Wire.h"
#include "I2Cdev.h"
#include "MPU6050.h"
#include "Math.h"
#include "arduinoFFT.h"
#include "butterworth_design.hpp"


MPU6050 mpu;

int16_t ax, ay, az;
int16_t gx, gy, gz;
const int sample_size = 1024; //tähän arvoksi 512,1024 Tää on samplen koko
unsigned long timer;
double sampling_rate = 100; // tähän arvoksi 50,100 etc. Tää on nopeus mil otetaan
unsigned long sampling_period_micros;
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
const float g_lowcut  = 0.13;   //Low cut frequency     [Hz]
const float g_highcut = 0.66;   //High cut frequency    [Hz]
const short g_order   = 4;      //Filter order
const float normal_Breathing = 0.3; // RR = 18
const float fast_Breathing = 0.5; // RR = 30

//Create a Butterworth band-pass design.
FilterDesigner::ButterworthBandpass<float, g_order> filter(sampling_rate, g_lowcut, g_highcut);

void resetMPU(){
     mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
     gravityX = ax;
     gravityY = ay;
     gravityZ = az;
};
void change_LED(double freq){
  if (freq < normal_Breathing){
    digitalWrite(27,HIGH); //vihreä 47 Ohm resistor
    digitalWrite(26,LOW);  //keltainen 100 Ohm resistor
    digitalWrite(25,LOW);  //punainen 100 Ohm resistor
    //Serial.println("vihreä led");
  }
  else if(normal_Breathing < freq && freq < fast_Breathing){
    digitalWrite(27,LOW); //vihreä
    digitalWrite(26,HIGH);  //keltainen
    digitalWrite(25,LOW);  //punainen
    //Serial.println("keltainen led");
  }
  else if(fast_Breathing < freq ){
    digitalWrite(27,LOW); //vihreä
    digitalWrite(26,LOW);  //keltainen
    digitalWrite(25,HIGH);  //punainen
    //Serial.println("punainen led");
  }
}

void setup()
{
  Serial.begin(115200);
  Wire.begin();
  mpu.initialize();
  //mpu.setDLPFMode(MPU6050_DLPF_BW_10);
  sampling_period_micros = round(1000000*(1.0/sampling_rate));
  pinMode(27, OUTPUT);
  pinMode(26, OUTPUT);
  pinMode(25, OUTPUT);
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
    float output = magnitude;
    for (size_t index = 0; index < filter.m_num_biquads; index++)
      output = filter.m_biquads[index].process(output);
    vReal[i] = output;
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
   memset(vReal, 0, sizeof vReal);
   change_LED(x);

   Serial.print("Frequency: ");
   Serial.print(x, 2);
   Serial.print(" Hz  |  RR: ");
   Serial.print(RR, 1);
   Serial.println(" bpm");
  
}