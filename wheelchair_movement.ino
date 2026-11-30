\#include <LiquidCrystal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define heart 13                              

const int rs = 13, en = 12, d4 =14 , d5 = 27, d6 = 26, d7 = 25;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

#include <Wire.h>

#include <Adafruit_Sensor.h> 

#include <Adafruit_ADXL345_U.h>

Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified();

int IN1=33;
int IN2=32;
int IN3=18;
int IN4=19;

int X_val,Y_val,Z_val;

void setup() 
{
  

  pinMode(IN1,OUTPUT);
  pinMode(IN2,OUTPUT);
  pinMode(IN3,OUTPUT);
  pinMode(IN4,OUTPUT);



  digitalWrite(IN1,LOW);
  digitalWrite(IN2,LOW);
  digitalWrite(IN3,LOW);
  digitalWrite(IN4,LOW);


  
  Serial.begin(9600);
  Serial2.begin(9600);
  lcd.begin(16,2);
  lcd.clear();
  lcd.print("WheelChair");
  Serial.println("Gesture Control Robot..");
  delay(1000);
  if(!accel.begin())

   {

      Serial.println("No valid sensor found");

      while(1);

   }

  delay(100);

}



void loop() 
{
    sensors_event_t event; 

   accel.getEvent(&event);

  float X_val=event.acceleration.x;

  float Y_val=event.acceleration.y;
  lcd.clear();
  lcd.print("X:"+String(X_val));
  lcd.setCursor(0,1);
  lcd.print("Y:"+String(Y_val));
   Serial.println("X:"+String(X_val));

  Serial.println("Y:"+String(Y_val));
  
  

  delay(500);
  if((X_val>5))
  {
    lcd.clear();
    lcd.print("Forward");
    FORWARD(); 
    delay(100);
  }
  else if((X_val<-5))
  {
    lcd.clear();
    lcd.print("Backward");
    REVERSE(); 
    delay(100);
  }
  else if((Y_val<-5))
  {
    lcd.clear();
    lcd.print("Left");
    LEFT(); 
    delay(100);
  }
  else if((Y_val>5))
  {
    lcd.clear();
    lcd.print("Right");
    RIGHT(); 
    delay(100);
  }
  else 
  {
     lcd.clear();
    lcd.print("Stop");
    STOP(); 
    delay(100);
  }
 
}  

void FORWARD()
{
 
  Serial.println("Forward...");
  digitalWrite(IN1,HIGH);
  digitalWrite(IN2,LOW);
  digitalWrite(IN3,HIGH);
  digitalWrite(IN4,LOW);
} 
void REVERSE()
{
 
  Serial.println("Reverse...");
  digitalWrite(IN1,LOW);
  digitalWrite(IN2,HIGH);
  digitalWrite(IN3,LOW);
  digitalWrite(IN4,HIGH);
} 
void LEFT()
{
  
  Serial.println("Left...");
  
   digitalWrite(IN1,LOW);
  digitalWrite(IN2,HIGH);
  digitalWrite(IN3,HIGH);
  digitalWrite(IN4,LOW);
   

 
} 
void RIGHT()
{
   
  Serial.println("Right...");
   digitalWrite(IN1,HIGH);
  digitalWrite(IN2,LOW);
  digitalWrite(IN3,LOW);
  digitalWrite(IN4,HIGH); 
 
} 
void STOP()
{
  
  Serial.println("Stop...");
  digitalWrite(IN1,LOW);
  digitalWrite(IN2,LOW);
  digitalWrite(IN3,LOW);
  digitalWrite(IN4,LOW);
}