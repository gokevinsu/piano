#define ARDUINO_USB_MODE 1
#define ARDUINO_USB_CDC_ON_BOOT 1
const uint8_t buttons[10] = {4, 5, 6, 7, 8, 9, 10, 11, 12, 13};
const int piezoPin = 42;
const int notes[10] = {
  262,  // C4
  294,  // D4
  330,  // E4
  349,  // F4
  392,  // G4
  440,  // A4
  494,  // B4
  523,  // C5
  587,  // D5
  659   // E5
};
int currentFrecuency = 0;

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 10; i++) {
    pinMode(buttons[i], INPUT_PULLUP);
  }
  ledcAttach(piezoPin, 2000, 8);
}

void loop() {
  bool playing = false;
  for (int i = 0; i < 10; i++) {
    if (digitalRead(buttons[i]) == LOW) {
      if(currentFrecuency != notes[i]){
        currentFrecuency = notes[i];
        ledcWriteTone(piezoPin, notes[i]);
        playing = true;
        delay(2);
      }
    }
  }
  for (int i = 0; i < 10; i++) {
    if (digitalRead(buttons[i]) == HIGH) {
      if(currentFrecuency == notes[i]){
        currentFrecuency = 0;
        ledcWriteTone(piezoPin, 0);
        playing = false;
        delay(2);
      }
    }
  }
/*
  if (!playing) {
    ledcWriteTone(piezoPin, 0);
  }*/
  delay(2);
}