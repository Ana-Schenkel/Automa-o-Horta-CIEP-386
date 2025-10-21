/* 
Descrição do funcionamento:

*/

#include <RTClib.h> // Adiciona a biblioteca do módulo relógio RTC no código
#include <Wire.h>
RTC_DS3231 rtc;
char t[32];

void setup()
{
  Serial.begin(9600);
  Wire.begin();
  rtc.begin();
  pinMode(3,OUTPUT);
  //rtc.adjust(DateTime(F(__DATE__),F(__TIME__)));
  rtc.adjust(DateTime(2025, 10, 03, 0, 0, 0));
}

void loop()
{
  DateTime now = rtc.now();
  sprintf(t, "%02d:%02d:%02d %02d/%02d/%02d", now.hour(), now.minute(), now.second(), now.day(), now.month(), now.year());  
  Serial.print(F("Date/Time: "));
  Serial.println(t);
 
  if (now.second() < 10 && now.minute() == 0) {
    digitalWrite(3,HIGH);
  }
  else {
    digitalWrite(3,LOW);  
  }


  if ( now.minute() == 2) {
    rtc.adjust(DateTime(2025, 10, 03, 0, 0, 0));
  }


 // if (now.second() > 15) {
 //   digitalWrite(3,LOW);  
 //   rtc.adjust(DateTime(2025, 10, 03, 5, 0, 0));
 // }
  delay(1000);
}
