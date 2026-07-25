#include <WiFi.h>
#include "time.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
const uint8_t buttons[10] = {4, 5, 6, 7, 8, 9, 10, 11, 12, 13};
const int notes[10] = {262, 294, 330, 349, 392, 440, 494, 523, 587, 659 };
const int piezoPin = 42;
const int songButton = 21;

bool buttonPressed = false;
volatile bool restartLoop = false;
volatile bool freePlay = true;
int currentFrequency = 0;
u_long cnt = 0;

const long gmtOffset_sec = -28800;
const int daylightOffset_sec = 3600;
Adafruit_SSD1306 display(128, 64, &Wire, -1);

String localTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    return "No Time";
  }
  char timeStringBuff[9];
  strftime(timeStringBuff, sizeof(timeStringBuff), "%H:%M", &timeinfo);
  return String(timeStringBuff);
}
void initWifi(String SSID, String PASS){
  WiFi.begin(SSID, PASS);
  Serial.print("connecting...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  configTime(gmtOffset_sec, daylightOffset_sec, "us.pool.ntp.org");
}
void initDisplay(){
  Wire.begin(38, 37); 
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    while(1){} 
  }
}
void updateScreen(){
  if(cnt % 200 == 0){
    display.fillScreen(SSD1306_WHITE); 
    display.setCursor(37, 49); 
    display.print(localTime());
    display.display();
  }
}


typedef void (*songs)();
void happyBirthday() {

  int melody[] = {
    262,262,294,262,349,330,
    262,262,294,262,392,349,
    262,262,523,440,349,330,294,
    466,466,440,349,392,349
  };

  int duration[] = {
    250,250,500,500,500,1000,
    250,250,500,500,500,1000,
    250,250,500,500,500,500,1000,
    250,250,500,500,500,1000
  };

  int length = sizeof(melody)/sizeof(melody[0]);

  for(int i=0;i<length;i++){
    ledcWriteTone(piezoPin, melody[i]);
    delay(duration[i]);
    ledcWriteTone(piezoPin,0);
    delay(50);
    if(restartLoop){
      restartLoop = false;
      ledcWriteTone(piezoPin,0);
      if(freePlay == 0){
        freePlay = true;
      }
      else{
        freePlay = false;
      }
      return;
    }
  }
}
void abcSong() {

  int melody[] = {
    262,262,392,392,440,440,392,
    349,349,330,330,294,294,262
  };

  int duration[] = {
    400,400,400,400,400,400,800,
    400,400,400,400,400,400,800
  };

  int length = sizeof(melody)/sizeof(melody[0]);

  for(int i=0;i<length;i++){
    ledcWriteTone(piezoPin, melody[i]);
    delay(duration[i]);
    ledcWriteTone(piezoPin,0);
    delay(50);
    if(restartLoop){
      restartLoop = false;
      ledcWriteTone(piezoPin,0);
      if(freePlay == 0){
        freePlay = true;
      }
      else{
        freePlay = false;
      }
      return;
    }
  }
}
void twinkleTwinkle() {

  int melody[] = {
    262,262,392,392,440,440,392,
    349,349,330,330,294,294,262,
    392,392,349,349,330,330,294,
    392,392,349,349,330,330,294
  };

  int duration[] = {
    400,400,400,400,400,400,800,
    400,400,400,400,400,400,800,
    400,400,400,400,400,400,800,
    400,400,400,400,400,400,800
  };

  int length = sizeof(melody)/sizeof(melody[0]);

  for(int i=0;i<length;i++){
    ledcWriteTone(piezoPin, melody[i]);
    delay(duration[i]);
    ledcWriteTone(piezoPin,0);
    delay(50);
    if(restartLoop){
      restartLoop = false;
      ledcWriteTone(piezoPin,0);
      if(freePlay == 0){
        freePlay = true;
      }
      else{
        freePlay = false;
      }
      return;
    }
  }
}
void maryHadALittleLamb() {

  int melody[] = {
    330,294,262,294,
    330,330,330,
    294,294,294,
    330,392,392,
    330,294,262,294,
    330,330,330,330,
    294,294,330,294,262
  };

  int duration[] = {
    300,300,300,300,
    300,300,600,
    300,300,600,
    300,300,600,
    300,300,300,300,
    300,300,300,300,
    300,300,300,300,600   // <-- Added one more 300
  };

  for (int i = 0; i < 26; i++) {
    ledcWriteTone(piezoPin, melody[i]);
    delay(duration[i]);
    ledcWriteTone(piezoPin, 0);
    delay(50);

    if (restartLoop) {
      restartLoop = false;
      ledcWriteTone(piezoPin, 0);
      freePlay = !freePlay;
      return;
    }
  }
}
void odeToJoy() {

  int melody[] = {
    330,330,349,392,
    392,349,330,294,
    262,262,294,330,
    330,294,294,

    330,330,349,392,
    392,349,330,294,
    262,262,294,330,
    294,262,262
  };

  int duration[] = {
    400,400,400,400,
    400,400,400,400,
    400,400,400,400,
    800,400,800,

    400,400,400,400,
    400,400,400,400,
    400,400,400,400,
    800,400,800
  };

  int length = sizeof(melody)/sizeof(melody[0]);

  for(int i=0;i<length;i++){
    ledcWriteTone(piezoPin, melody[i]);
    delay(duration[i]);
    ledcWriteTone(piezoPin,0);
    delay(50);
    if(restartLoop){
      restartLoop = false;
      ledcWriteTone(piezoPin,0);
      if(freePlay == 0){
        freePlay = true;
      }
      else{
        freePlay = false;
      }
      return;
    }
  }
}
void yankeeDoodle() {

  int melody[] = {
    392,392,440,494,
    392,494,440,392,
    330,392,440,494,
    392,330,294,262
  };

  int duration[] = {
    300,300,300,600,
    300,300,300,600,
    300,300,300,600,
    300,300,300,900
  };

  int length = sizeof(melody)/sizeof(melody[0]);

  for(int i=0;i<length;i++){
    ledcWriteTone(piezoPin, melody[i]);
    delay(duration[i]);
    ledcWriteTone(piezoPin,0);
    delay(40);
    if(restartLoop){
      restartLoop = false;
      ledcWriteTone(piezoPin,0);
      if(freePlay == 0){
        freePlay = true;
      }
      else{
        freePlay = false;
      }
      return;
    }
  }
}
void camptownRaces() {

  int melody[] = {
    330,330,349,392,
    392,349,330,294,
    262,294,330,349,
    330,294,262
  };

  int duration[] = {
    300,300,300,600,
    300,300,300,600,
    300,300,300,600,
    300,300,900
  };

  int length = sizeof(melody)/sizeof(melody[0]);

  for(int i=0;i<length;i++){
    ledcWriteTone(piezoPin, melody[i]);
    delay(duration[i]);
    ledcWriteTone(piezoPin,0);
    delay(40);
    if(restartLoop){
      restartLoop = false;
      ledcWriteTone(piezoPin,0);
      if(freePlay == 0){
        freePlay = true;
      }
      else{
        freePlay = false;
      }
      return;
    }
  }
}
void saintsGoMarchingIn() {

  int melody[] = {
    262,330,349,392,
    262,330,349,392,
    330,294,262,
    294,330,294,262
  };

  int duration[] = {
    300,300,300,600,
    300,300,300,600,
    300,300,600,
    300,300,300,900
  };

  int length = sizeof(melody)/sizeof(melody[0]);

  for(int i=0;i<length;i++){
    ledcWriteTone(piezoPin, melody[i]);
    delay(duration[i]);
    ledcWriteTone(piezoPin,0);
    delay(40);
    if(restartLoop){
      restartLoop = false;
      ledcWriteTone(piezoPin,0);
      if(freePlay == 0){
        freePlay = true;
      }
      else{
        freePlay = false;
      }
      return;
    }
  }
}
void londonBridge() {

  int melody[] = {
    392,440,392,349,
    330,349,392,
    294,330,349,
    330,349,392
  };

  int duration[] = {
    300,300,300,300,
    300,300,600,
    300,300,600,
    300,300,900
  };

  int length = sizeof(melody)/sizeof(melody[0]);

  for(int i=0;i<length;i++){
    ledcWriteTone(piezoPin, melody[i]);
    delay(duration[i]);
    ledcWriteTone(piezoPin,0);
    delay(40);
    if(restartLoop){
      restartLoop = false;
      ledcWriteTone(piezoPin,0);
      if(freePlay == 0){
        freePlay = true;
      }
      else{
        freePlay = false;
      }
      return;
    }
  }
}
void auldLangSyne() {

  int melody[] = {
    262,349,349,330,
    349,392,440,
    440,392,349,
    330,294,262
  };

  int duration[] = {
    400,400,300,300,
    400,400,800,
    400,400,300,
    300,400,800
  };

  int length = sizeof(melody)/sizeof(melody[0]);

  for(int i=0;i<length;i++){
    ledcWriteTone(piezoPin, melody[i]);
    delay(duration[i]);
    ledcWriteTone(piezoPin,0);
    delay(40);
    if(restartLoop){
      restartLoop = false;
      ledcWriteTone(piezoPin,0);
      if(freePlay == 0){
        freePlay = true;
      }
      else{
        freePlay = false;
      }
      return;
    }
  }
}
void homeOnTheRange() {

  int melody[] = {
    262,330,392,392,
    440,392,330,
    262,294,330,
    262
  };

  int duration[] = {
    400,400,800,400,
    400,800,400,
    400,400,800,
    1200
  };

  int length = sizeof(melody)/sizeof(melody[0]);

  for(int i=0;i<length;i++){
    ledcWriteTone(piezoPin, melody[i]);
    delay(duration[i]);
    ledcWriteTone(piezoPin,0);
    delay(40);
    if(restartLoop){
      restartLoop = false;
      ledcWriteTone(piezoPin,0);
      if(freePlay == 0){
        freePlay = true;
      }
      else{
        freePlay = false;
      }
      return;
    }
  }
}
void comingRoundTheMountain() {

  int melody[] = {
    392,440,392,330,
    392,440,392,
    440,494,523,
    494,440,392
  };

  int duration[] = {
    300,300,300,600,
    300,300,600,
    300,300,600,
    300,300,900
  };

  int length = sizeof(melody)/sizeof(melody[0]);

  for(int i=0;i<length;i++){
    ledcWriteTone(piezoPin, melody[i]);
    delay(duration[i]);
    ledcWriteTone(piezoPin,0);
    delay(40);
    if(restartLoop){
      restartLoop = false;
      ledcWriteTone(piezoPin,0);
      if(freePlay == 0){
        freePlay = true;
      }
      else{
        freePlay = false;
      }
      return;
    }
  }
}
void thisOldMan() {

  int melody[] = {
    392,392,440,392,
    330,330,294,
    262,294,330,
    392,330,262
  };

  int duration[] = {
    300,300,300,600,
    300,300,600,
    300,300,300,
    600,600,900
  };

  int length = sizeof(melody)/sizeof(melody[0]);

  for(int i=0;i<length;i++){
    ledcWriteTone(piezoPin, melody[i]);
    delay(duration[i]);
    ledcWriteTone(piezoPin,0);
    delay(40);
    if(restartLoop){
      restartLoop = false;
      ledcWriteTone(piezoPin,0);
      if(freePlay == 0){
        freePlay = true;
      }
      else{
        freePlay = false;
      }
      return;
    }
  }
}
void frereJacques() {

  int melody[] = {
    262,294,330,262,
    262,294,330,262,
    330,349,392,
    330,349,392,
    392,440,392,349,330,262,
    392,440,392,349,330,262
  };

  int duration[] = {
    400,400,400,400,
    400,400,400,400,
    400,400,800,
    400,400,800,
    200,200,200,200,400,400,
    200,200,200,200,400,800
  };

  int length = sizeof(melody)/sizeof(melody[0]);

  for(int i=0;i<length;i++){
    ledcWriteTone(piezoPin, melody[i]);
    delay(duration[i]);
    ledcWriteTone(piezoPin,0);
    delay(40);
    if(restartLoop){
      restartLoop = false;
      ledcWriteTone(piezoPin,0);
      if(freePlay == 0){
        freePlay = true;
      }
      else{
        freePlay = false;
      }
      return;
    }
  }
  
}
void jollyGoodFellow() {

  int melody[] = {
    262,262,294,262,
    349,330,
    262,262,294,262,
    392,349,
    262,262,523,440,
    349,330,294,
    466,466,440,349,
    392,349
  };

  int duration[] = {
    250,250,500,500,
    500,1000,
    250,250,500,500,
    500,1000,
    250,250,500,500,
    500,500,1000,
    250,250,500,500,
    500,1000
  };

  int length = sizeof(melody)/sizeof(melody[0]);

  for(int i=0;i<length;i++){
    ledcWriteTone(piezoPin, melody[i]);
    delay(duration[i]);
    ledcWriteTone(piezoPin,0);
    delay(40);
      if(restartLoop){
      restartLoop = false;
      ledcWriteTone(piezoPin,0);
      if(freePlay == 0){
        freePlay = true;
      }
      else{
        freePlay = false;
      }
      return;
    }
  }
  
}
const songs songList[] = {
  happyBirthday,
  abcSong,
  twinkleTwinkle,
  maryHadALittleLamb,
  odeToJoy,
  yankeeDoodle,
  camptownRaces,
  saintsGoMarchingIn,
  londonBridge,
  auldLangSyne,
  homeOnTheRange,
  comingRoundTheMountain,
  thisOldMan,
  frereJacques,
  jollyGoodFellow
};

void IRAM_ATTR switchStateISR(){
  restartLoop = true;
}
//---------------------------------------------------------------------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 10; i++) {
    pinMode(buttons[i], INPUT_PULLUP);}
  ledcAttach(piezoPin, 2000, 8);
  pinMode(songButton, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(songButton), switchStateISR, FALLING);
  initWifi("DEA", "40542992");
  initDisplay();
  display.setRotation(2);
  display.setTextSize(2);
  display.setTextColor(SSD1306_BLACK); 
}

void freePlayMode(){
  bool playing = false;
  for (int i = 0; i < 10; i++) {
    if (digitalRead(buttons[i]) == LOW) {
      if(currentFrequency != notes[i]){
        currentFrequency = notes[i];
        ledcWriteTone(piezoPin, notes[i]);
      }
    }
  }
  for (int i = 0; i < 10; i++) {
    if (digitalRead(buttons[i]) == HIGH) {
      if(currentFrequency == notes[i]){
        currentFrequency = 0;
        ledcWriteTone(piezoPin, 0);
      }
    }
  }
  delay(2);
  if(restartLoop){
    restartLoop = false;
    ledcWriteTone(piezoPin,0);
    if(freePlay == 0){
      freePlay = true;
    }
    else{
    freePlay = false;
    }
    return;
  }
}
//---------------------------------------------------------------------------------------------------------------------------------------------
void loop() {
  if(freePlay){
    freePlayMode();
  }
  else{
    for (int i = 0; i < 15 && !freePlay; i++) {
      songList[i]();
    }
  }
  cnt++;
  delay(5);
  updateScreen();
}