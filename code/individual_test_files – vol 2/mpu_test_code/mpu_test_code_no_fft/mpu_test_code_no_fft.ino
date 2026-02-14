#include "Wire.h"       
#include "I2Cdev.h"     
#include "MPU6050.h"    
#include "Math.h"


MPU6050 mpu;

int16_t ax, ay, az;
int16_t gx, gy, gz;
bool resetDo = false;
int16_t gravityX;
int16_t gravityY;
int16_t gravityZ;
double measuredX;
double measuredY;
double measuredZ;
int16_t value;
unsigned long time_now;
unsigned long time_previous = 0;
unsigned long interval;
unsigned long times [3] = {0,0,0};
const char* LED = "off";
int16_t kynnys = 0;
int counter = 0;
unsigned long avarage = 0;
double axF = 0, ayF = 0, azF = 0;
const double alpha = 0.1; // low-pass filter coefficient

void setup()
{
  Serial.begin(115200);
  Wire.begin();
  mpu.initialize();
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
  
  axF = alpha * ax + (1 - alpha) * axFilt;
  ayF = alpha * ay + (1 - alpha) * ayFilt;
  azF = alpha * az + (1 - alpha) * azFilt;
  
  if (resetDo == false){
     gravityX = axF;
     gravityY = ayF;
     gravityZ = azF;
     resetDo = true;
  }
  delay(1);

  measuredX = axF - gravityX;
  measuredY = ayF - gravityY;
  measuredZ = azF - gravityZ;
  
  value = (sqrt((long)measuredX * measuredX + (long)measuredY * measuredY + (long)measuredZ * measuredZ));
  // kun kiihtyvyys ylittää thresholdin niin otetaan aika ylös, sitten lasketaan aika edelliseen tapahtumaan ja jos erotus sopii hengitystaajuuden vaihteluväliin
  // niin tallennetaan aika. Sitten vaan verrataan aikaa vaihteluväleihin ja sytytetään ledi
  if (value > 20){
    time_now = millis();

    if((time_now - time_previous) > 1333 && ((time_now - time_previous) < 7500)){
      interval = time_now - time_previous;
      time_previous = time_now;
      times[counter] = interval;
      counter++;
      if (counter >= 3){
        counter = 0;
      }   
      avarage = 0;
      for (int i = 0;i < 3; i++){
        avarage += times[i];
      }
      avarage = avarage / 3; 
      Serial.println(avarage);
      if (avarage <= 2000){ // hengitystaajuus yli 30
        LED = "red";
        Serial.println(LED);
      }
      else if (2000 <= avarage && avarage < 3000){ // hengitystaajuus 20-30
        LED = "yellow";
        Serial.println(LED);
      }
      else if (3000 <= avarage && avarage < 5000){ // hengitystaajuus 12-20 
        LED = "blue";
        Serial.println(LED);
      }
      else{
        LED = "off";
        Serial.println(LED);
      }
    }
  }
  //Serial.println(LED);
  Serial.print(value);
  Serial.print(",");
  //Serial.println(kynnys);
  //Serial.println(interval);
  Serial.println(avarage);
}
