#include <Arduino.h>
#include <LiquidCrystal.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

int Hour =1;
int Min = 1;
int Sec = 1;
int old_Hour;
String am_pm = "AM";
String c;

int date = 1;
int month_num = 1;
int old_month;
int daysInMonth = 31;
int year = 2010;
int day_num = 1;
String day = "Mon";
String monthName = "Jan";
String d;

bool alarm_ = false;
bool buzz = false;
int alarm_H = 0;
int alarm_M = 0;
String alarm_ampm = "AM";
int alarm_time = 20;
int current_duration = 1;
int disp_control = 0;

unsigned long previousMillis = 0;
const long interval = 1000;

const char*ssid = "Clock";
 IPAddress apIP(192, 168, 1, 1);
 ESP8266WebServer server(80);

 const int rs = D0, en = D1, d4 = D2,d5 = D3, d6 = D4, d7 = D5;
 LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
 void handleTime();
 void handleDate();
 void handleAlarm();
 void AlarmOff();
 void handleSetTime();
 void handleSetDate();
 void handleSetAlarm();
 void fetchDayName();
 void fetchDaysInMonth();
 void fetchMonthName();
 
 void setup(){
  Serial.begin(115200);
  WiFi.softAP(ssid);
  WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));
  lcd.begin(8, 2);
  server.on("/", HTTP_GET, handleTime);
  server.on("/updateDate", HTTP_GET, handleDate);
  server.on("/updateAlaram", HTTP_GET, handleAlarm);
  server.on("/alarm_off", HTTP_GET, AlarmOff);

  server.on("/setTime", HTTP_POST, handleSetTime);
  server.on("/setDate", HTTP_POST, handleSetDate);
  server.on("/setAlarm", HTTP_POST, handleSetAlarm);

  server.begin();
  pinMode(D6, OUTPUT);
  pinMode(D7, INPUT);
 }

 void loop() {
  int conv_Hour = 1;
  String CheckChange;
  String CheckChange_date;
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval){
    previousMillis = currentMillis;

    Sec += 1;
    disp_control += 1;
    if(Sec >= 60){
      Sec = 0;
      Min += 1;
    }
    if(Min >= 60) {
      Min = 0;
      old_Hour = Hour;
      Hour += 1;
    }
    if(Hour >= 24) {
      Hour = 0;
      am_pm = "AM";
    }
    if(Hour >= 12) {
      am_pm = "PM";
    }
    if(Hour > 12){
      conv_Hour = Hour - 12;
    }
    else{
      conv_Hour = Hour;
    }
if(Hour != old_Hour){
  if(Hour==0){
    date +=1;
    day_num += 1;
    fetchDayName();
  }
}
if(date > daysInMonth){
  date = 1;
  month_num += 1;
  fetchDaysInMonth();
  fetchMonthName();
}
if(month_num > 12){
  month_num = 1;
  year += 1;
}

CheckChange = c;
c ="   ";
c += conv_Hour;
c += ":";
c += Min;
c += "  ";
c += am_pm;

CheckChange_date = d;
d = day;
d += ", ";
d += date;
d += "-";
d += monthName;
d += "-";
d += year;

if(disp_control == 1){
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(c.substring(0,8));
  lcd.setCursor(0, 1);
  lcd.print(c.substring(8));
}
else if(disp_control == 4){
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(d.substring(0,8));
  lcd.setCursor(0, 1);
  lcd.print(d.substring(8));
}
if(disp_control == 6){
  disp_control = 0;
}
  }
  if(alarm_ && alarm_H == conv_Hour && alarm_M == Min && alarm_ampm == am_pm){
    if(buzz){
      digitalWrite(D6, HIGH);
    }
    else{
      digitalWrite(D6, LOW);
    }
    buzz = !buzz;
    current_duration += 1;
    if(current_duration == alarm_time){
      alarm_ = false;
      current_duration = 1;
      digitalWrite(D6, LOW);
    }
  }
  if(alarm_ && digitalRead(D7) == 0){
    alarm_ = false;
    current_duration = 1;
    digitalWrite(D6, LOW);
  }
  server.handleClient();
 }
 void AlarmOff(){
  alarm_ = false;
  current_duration = 1;
  digitalWrite(D6, LOW);
 }