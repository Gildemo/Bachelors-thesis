#include "Wire.h"
#include "I2Cdev.h"
#include "MPU6050.h"
//#include "Math.h"
#include "arduinoFFT.h"
#include "butterworth_design.hpp"
#include <Adafruit_NeoPixel.h> 
#define NEO_PIXEL_PIN 10 // data pin for the led strip
#define PIXEL_AMOUNT 4 //amount of pixels on the led strip
MPU6050 mpu;
Adafruit_NeoPixel NeoPixel(PIXEL_AMOUNT, NEO_PIXEL_PIN, NEO_GRB + NEO_KHZ800);
int16_t ax, ay, az;
int16_t gx, gy, gz;
const int sample_size = 1024;  //tähän arvoksi 512,1024 Tää on samplen koko
double sampling_rate = 100;  // tähän arvoksi 50,100 etc. Tää on nopeus mil otetaan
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
const float g_lowcut = 0.13;         //Low cut frequency     [Hz] = 7 bpm
const float g_highcut = 0.66;        //High cut frequency    [Hz] = 40 bpm
const short g_order = 4;             //Filter order
const float normal_Breathing = 0.25;  // RR = 15
const float fast_Breathing = 0.5;    // RR = 30

//Create a Butterworth band-pass design.
FilterDesigner::ButterworthBandpass<float, g_order> filter(sampling_rate, g_lowcut, g_highcut);


//Function to measure the gravity at the moment of resetbutton is pushed. Stored value is used when subracting the 
//gravity from the value of the movement. Works only for that postion and device needs to
//immobile. Lights up all the led when done.
void resetMPU() {
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
  gravityX = ax;
  gravityY = ay;
  gravityZ = az;
  Serial.print("reset done");
  NeoPixel.clear();
  NeoPixel.setPixelColor(0, NeoPixel.Color(0, 0, 255));
  NeoPixel.setPixelColor(1, NeoPixel.Color(0, 0, 255));
  NeoPixel.setPixelColor(2, NeoPixel.Color(0, 0, 255));
  NeoPixel.setPixelColor(3, NeoPixel.Color(0, 0, 255));
  NeoPixel.show();
};


//Function that changes the color of LED based on the frequency of breathing
void change_LED(double freq) {
  if (freq < normal_Breathing) {
      //Serial.println("vihreä led");
      NeoPixel.clear();
      NeoPixel.setPixelColor(0, NeoPixel.Color(0, 255, 0));  
      NeoPixel.setPixelColor(1, NeoPixel.Color(0, 255, 0));
      NeoPixel.setPixelColor(2, NeoPixel.Color(0, 255, 0));
      NeoPixel.setPixelColor(3, NeoPixel.Color(0, 255, 0));
      NeoPixel.show();
      delay(100);
    //Serial.println("vihreä led");
  } else if (normal_Breathing < freq && freq < fast_Breathing) {
    //Serial.println("keltainen led");
    NeoPixel.clear();
    NeoPixel.setPixelColor(0, NeoPixel.Color(255, 255, 0));
    NeoPixel.setPixelColor(1, NeoPixel.Color(255, 255, 0));
    NeoPixel.setPixelColor(2, NeoPixel.Color(255, 255, 0));
    NeoPixel.setPixelColor(3, NeoPixel.Color(255, 255, 0));
    NeoPixel.show();
    delay(100);
  } else if (fast_Breathing < freq) {
    //Serial.println("punainen led");
    NeoPixel.setPixelColor(0, NeoPixel.Color(255, 0, 0));
    NeoPixel.setPixelColor(1, NeoPixel.Color(255, 0, 0));
    NeoPixel.setPixelColor(2, NeoPixel.Color(255, 0, 0));
    NeoPixel.setPixelColor(3, NeoPixel.Color(255, 0, 0));
    NeoPixel.show();
    delay(100);
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  mpu.initialize();
  NeoPixel.begin();
  sampling_period_micros = round(1000000 * (1.0 / sampling_rate));
  pinMode(5, INPUT_PULLUP);
  resetMPU();
}
void loop() {
  microseconds = micros();
  for (int i = 0; i < sample_size; i++) {         //loops until selected amount of measurements is collected
    if (digitalRead(5) == LOW) {
      resetMPU();
    }
    mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
    measuredX = ax - gravityX;
    measuredY = ay - gravityY;
    measuredZ = az - gravityZ;
    double magnitude = sqrt((double)measuredX * measuredX + (double)measuredY * measuredY + (double)measuredZ * measuredZ);
    float output = magnitude;
    for (size_t index = 0; index < filter.m_num_biquads; index++) // Butterworth bandpass filter is applied here
      output = filter.m_biquads[index].process(output);
    vReal[i] = output;
    vImag[i] = 0;
    while (micros() - microseconds < sampling_period_micros) {
      //empty loop so the measurements are collected with selected interval.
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
}
