#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "pico/low_power.h"

const uint8_t buttons[] = {4, 5, 13, 12, 11, 14, 15, 2, 3, 6, 7, 8};
const int notes[] = {262, 294, 330, 349, 392, 440, 494, 277, 311, 370, 415, 466};
const size_t buttonCount = sizeof(buttons) / sizeof(buttons[0]);
const uint8_t buzzerPins[] = {18, 19, 20};
const size_t buzzerCount = sizeof(buzzerPins) / sizeof(buzzerPins[0]);
const uint8_t songButton = 16;
const uint32_t idleTimeoutMs = 300000;
const int16_t reservedTopPixels = 20;
const int16_t usableDisplayHeight =
  64 - reservedTopPixels;

volatile bool restartLoop = false;
bool freePlay = true;
int currentFrequency = 0;
uint32_t lastActivityMs = 0;
volatile uint32_t lastSongButtonInterruptMs = 0;
int activeChordIndexes[3] = {-1, -1, -1};

Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setAllBuzzersOff() {
  for (size_t i = 0; i < buzzerCount; i++) {
    noTone(buzzerPins[i]);
    if (i < 3) {
      activeChordIndexes[i] = -1;
    }
  }
}

void setSongTone(uint32_t frequency) {
  setAllBuzzersOff();
  if (frequency != 0) {
    tone(buzzerPins[0], frequency);
  }
}

void songButtonISR() {
  uint32_t now = millis();
  if (now - lastSongButtonInterruptMs >= 200) {
    lastSongButtonInterruptMs = now;
    restartLoop = true;
  }
}

typedef void (*songs)();

void happyBirthday() {

  static const int melody[] = {
    262, 262, 294, 262, 349, 330,
    262, 262, 294, 262, 392, 349,
    262, 262, 523, 440, 349, 330, 294,
    466, 466, 440, 349, 392, 349
  };

  static const int duration[] = {
    250, 250, 500, 500, 500, 1000,
    250, 250, 500, 500, 500, 1000,
    250, 250, 500, 500, 500, 500, 1000,
    250, 250, 500, 500, 500, 1000
  };

  int length = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < length; i++) {
    setSongTone(melody[i]);
    delay(duration[i]);
    setAllBuzzersOff();
    delay(50);
    if (restartLoop) {
      restartLoop = false;
      setAllBuzzersOff();
      freePlay = true;
      return;
    }
  }
}
void twinkleTwinkle() {

  static const int melody[] = {
    262, 262, 392, 392, 440, 440, 392,
    349, 349, 330, 330, 294, 294, 262,
    392, 392, 349, 349, 330, 330, 294,
    392, 392, 349, 349, 330, 330, 294,
    262, 262, 392, 392, 440, 440, 392,
    349, 349, 330, 330, 294, 294, 262
  };

  static const int duration[] = {
    400, 400, 400, 400, 400, 400, 800,
    400, 400, 400, 400, 400, 400, 800,
    400, 400, 400, 400, 400, 400, 800,
    400, 400, 400, 400, 400, 400, 800,
    400, 400, 400, 400, 400, 400, 800,
    400, 400, 400, 400, 400, 400, 800
  };

  int length = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < length; i++) {
    setSongTone(melody[i]);
    delay(duration[i]);
    setAllBuzzersOff();
    delay(50);
    if (restartLoop) {
      restartLoop = false;
      setAllBuzzersOff();
      freePlay = true;
      return;
    }
  }
}
void maryHadALittleLamb() {

  static const int melody[] = {
    330, 294, 262, 294,
    330, 330, 330,
    294, 294, 294,
    330, 392, 392,
    330, 294, 262, 294,
    330, 330, 330, 330,
    294, 294, 330, 294, 262
  };

  static const int duration[] = {
    300, 300, 300, 300,
    300, 300, 600,
    300, 300, 600,
    300, 300, 600,
    300, 300, 300, 300,
    300, 300, 300, 300,
    300, 300, 300, 300, 600
  };

  const size_t length = sizeof(melody) / sizeof(melody[0]);
  for (size_t i = 0; i < length; i++) {
    setSongTone(melody[i]);
    delay(duration[i]);
    setAllBuzzersOff();
    delay(50);

    if (restartLoop) {
      restartLoop = false;
      setAllBuzzersOff();
      freePlay = true;
      return;
    }
  }
}
void odeToJoy() {

  static const int melody[] = {
    330, 330, 349, 392,
    392, 349, 330, 294,
    262, 262, 294, 330,
    330, 294, 294,

    330, 330, 349, 392,
    392, 349, 330, 294,
    262, 262, 294, 330,
    294, 262, 262
  };

  static const int duration[] = {
    400, 400, 400, 400,
    400, 400, 400, 400,
    400, 400, 400, 400,
    600, 200, 800,

    400, 400, 400, 400,
    400, 400, 400, 400,
    400, 400, 400, 400,
    600, 200, 800
  };

  int length = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < length; i++) {
    setSongTone(melody[i]);
    delay(duration[i]);
    setAllBuzzersOff();
    delay(50);
    if (restartLoop) {
      restartLoop = false;
      setAllBuzzersOff();
      freePlay = true;
      return;
    }
  }
}
void yankeeDoodle() {

  static const int melody[] = {
    392, 392, 440, 494, 392, 494, 440, 294,
    392, 392, 440, 494, 392, 370,
    392, 392, 440, 494, 523, 494, 440, 392,
    370, 294, 330, 370, 392, 392,

    330, 370, 330, 294, 330, 370, 392,
    294, 330, 294, 262, 247, 294,
    330, 370, 330, 294, 330, 370, 392, 330,
    294, 392, 370, 440, 392, 392
  };

  static const int duration[] = {
    300, 300, 300, 300, 300, 300, 300, 300,
    300, 300, 300, 300, 600, 600,
    300, 300, 300, 300, 300, 300, 300, 300,
    300, 300, 300, 300, 600, 600,

    300, 300, 300, 300, 300, 300, 600,
    300, 300, 300, 300, 600, 600,
    300, 300, 300, 300, 300, 300, 300, 300,
    300, 300, 300, 300, 600, 900
  };

  int length = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < length; i++) {
    setSongTone(melody[i]);
    delay(duration[i]);
    setAllBuzzersOff();
    delay(40);
    if (restartLoop) {
      restartLoop = false;
      setAllBuzzersOff();
      freePlay = true;
      return;
    }
  }
}
void camptownRaces() {

  static const int melody[] = {
    440,
    440, 440, 370, 440,
    494, 440, 370,
    370, 330,
    370, 330, 0, 440,
    440, 440, 370, 440,
    494, 440, 370,
    330, 392, 370, 330,
    294,
    0, 294, 294, 370, 440,
    587,
    494, 494, 587, 494,
    440, 370,
    440, 440, 370, 440,
    494, 440, 370,
    330, 370, 392, 370, 330, 330,
    294
  };

  static const int duration[] = {
    300,
    300, 300, 300, 300,
    300, 300, 600,
    300, 900,
    300, 300, 300, 300,
    300, 300, 300, 300,
    300, 300, 600,
    300, 300, 300, 300,
    900,
    300, 450, 150, 300, 300,
    1200,
    450, 150, 300, 300,
    900, 300,
    300, 300, 300, 300,
    300, 300, 600,
    300, 150, 150, 300, 150, 150,
    900
  };

  int length = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < length; i++) {
    setSongTone(melody[i]);
    delay(duration[i]);
    setAllBuzzersOff();
    delay(40);
    if (restartLoop) {
      restartLoop = false;
      setAllBuzzersOff();
      freePlay = true;
      return;
    }
  }
}
void saintsGoMarchingIn() {

  static const int melody[] = {
    0, 262, 330, 349, 392,
    0, 262, 330, 349, 392,
    0, 262, 330, 349, 392, 330, 262, 330, 294,
    0, 330, 330, 294, 262, 330, 392, 392, 349,
    0, 330, 349, 392, 330, 262, 294, 262, 0
  };

  static const int duration[] = {
    300, 300, 300, 300, 1200,
    300, 300, 300, 300, 1200,
    300, 300, 300, 300, 600, 600, 600, 600, 1200,
    300, 300, 300, 300, 1200, 600, 600, 300, 900,
    600, 300, 300, 600, 600, 600, 600, 1200, 300
  };

  int length = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < length; i++) {
    setSongTone(melody[i]);
    delay(duration[i]);
    setAllBuzzersOff();
    delay(40);
    if (restartLoop) {
      restartLoop = false;
      setAllBuzzersOff();
      freePlay = true;
      return;
    }
  }
}
void londonBridge() {

  static const int melody[] = {
    392, 440, 392, 349,
    330, 349, 392,
    294, 330, 349,
    330, 349, 392,
    392, 440, 392, 349,
    330, 349, 392,
    294, 392, 330, 262
  };

  static const int duration[] = {
    450, 150, 300, 300,
    300, 300, 600,
    300, 300, 600,
    300, 300, 600,
    450, 150, 300, 300,
    300, 300, 600,
    600, 600, 300, 900
  };

  int length = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < length; i++) {
    setSongTone(melody[i]);
    delay(duration[i]);
    setAllBuzzersOff();
    delay(40);
    if (restartLoop) {
      restartLoop = false;
      setAllBuzzersOff();
      freePlay = true;
      return;
    }
  }
}
void auldLangSyne() {

  static const int melody[] = {
    262,
    349, 349, 349, 440,
    392, 349, 392, 440,
    349, 349, 440, 523,
    587, 523,
    440, 440, 349, 349,
    392, 349, 392, 440,
    349, 294, 294, 262,
    349, 587,
    523, 440, 440, 349,
    392, 349, 392, 587,
    523, 440, 440, 523,
    587, 587,
    523, 440, 440, 349,
    392, 349, 392, 440,
    349, 294, 294, 262,
    349
  };

  static const int duration[] = {
    400,
    600, 200, 400, 400,
    600, 200, 400, 400,
    600, 200, 400, 400,
    1200, 400,
    600, 200, 400, 400,
    600, 200, 400, 400,
    600, 200, 400, 400,
    1200, 400,
    600, 200, 400, 400,
    600, 200, 400, 400,
    600, 200, 400, 400,
    1200, 400,
    600, 200, 400, 400,
    600, 200, 400, 400,
    600, 200, 400, 400,
    1200
  };

  int length = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < length; i++) {
    setSongTone(melody[i]);
    delay(duration[i]);
    setAllBuzzersOff();
    delay(40);
    if (restartLoop) {
      restartLoop = false;
      setAllBuzzersOff();
      freePlay = true;
      return;
    }
  }
}
void homeOnTheRange() {

  static const int melody[] = {
    294,
    294, 392, 440,
    494, 392, 370,
    330, 523, 523,
    523, 494, 523,
    587, 392, 392,
    392, 370, 392,
    440,
    0, 294, 294,
    294, 392, 440,
    494, 392, 370,
    330, 523, 523,
    523, 523, 523,
    494, 440, 392,
    370, 392, 440,
    392, 0
  };

  static const int duration[] = {
    300,
    300, 300, 300,
    600, 150, 150,
    300, 300, 300,
    600, 150, 150,
    450, 150, 300,
    300, 300, 300,
    1200,
    300, 150, 150,
    300, 300, 300,
    600, 150, 150,
    300, 300, 300,
    600, 150, 150,
    300, 300, 300,
    300, 300, 300,
    1200, 600
  };

  int length = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < length; i++) {
    setSongTone(melody[i]);
    delay(duration[i]);
    setAllBuzzersOff();
    delay(40);
    if (restartLoop) {
      restartLoop = false;
      setAllBuzzersOff();
      freePlay = true;
      return;
    }
  }
}
void comingRoundTheMountain() {

  static const int melody[] = {
    220, 247,
    294, 294, 294, 294,
    247, 220, 185, 220,
    294,
    294, 294, 330,
    370, 370, 370, 370,
    440, 440, 440, 370,
    330,
    330, 440, 392,
    370, 370,
    330, 294,
    294, 294,
    392, 392, 392,
    370, 370,
    330, 330, 330, 330,
    294, 294
  };

  static const int duration[] = {
    250, 250,
    250, 250, 250, 250,
    250, 250, 250, 250,
    1000,
    500, 250, 250,
    250, 250, 250, 250,
    250, 250, 250, 250,
    1000,
    500, 250, 250,
    500, 500,
    250, 750,
    500, 500,
    250, 500, 250,
    500, 500,
    250, 250, 250, 250,
    1000, 500
  };

  int length = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < length; i++) {
    setSongTone(melody[i]);
    delay(duration[i]);
    setAllBuzzersOff();
    delay(40);
    if (restartLoop) {
      restartLoop = false;
      setAllBuzzersOff();
      freePlay = true;
      return;
    }
  }
}
void thisOldMan() {

  static const int melody[] = {
    392, 330, 392,
    392, 330, 392,
    440, 392, 349, 330,
    294, 330, 349,
    330, 349, 392, 262,
    262, 262, 262, 262, 294,
    330, 349, 392,
    392, 294, 294, 349,
    330, 294, 262
  };

  static const int duration[] = {
    300, 300, 600,
    300, 300, 600,
    300, 300, 300, 300,
    300, 300, 600,
    150, 150, 300, 300,
    150, 150, 300, 150, 150,
    150, 150, 600,
    300, 300, 300, 300,
    300, 300, 900
  };

  int length = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < length; i++) {
    setSongTone(melody[i]);
    delay(duration[i]);
    setAllBuzzersOff();
    delay(40);
    if (restartLoop) {
      restartLoop = false;
      setAllBuzzersOff();
      freePlay = true;
      return;
    }
  }
}
void frereJacques() {

  static const int melody[] = {
    262, 294, 330, 262,
    262, 294, 330, 262,
    330, 349, 392,
    330, 349, 392,
    392, 440, 392, 349, 330, 262,
    392, 440, 392, 349, 330, 262,
    262, 196, 262,
    262, 196, 262
  };

  static const int duration[] = {
    400, 400, 400, 400,
    400, 400, 400, 400,
    400, 400, 800,
    400, 400, 800,
    200, 200, 200, 200, 400, 400,
    200, 200, 200, 200, 400, 400,
    400, 400, 800,
    400, 400, 800
  };

  int length = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < length; i++) {
    setSongTone(melody[i]);
    delay(duration[i]);
    setAllBuzzersOff();
    delay(40);
    if (restartLoop) {
      restartLoop = false;
      setAllBuzzersOff();
      freePlay = true;
      return;
    }
  }
}
void jollyGoodFellow() {

  static const int melody[] = {
    294,
    247, 247, 247, 220, 247,
    262, 247, 247,
    220, 220, 220, 196, 220,
    247, 196, 220,
    247, 247, 247, 220, 247,
    262, 330, 330,
    294, 330, 294, 262, 247, 220,
    196, 247,
    294, 294, 294, 330, 330,
    294, 294,
    247, 247, 247, 262, 262,
    247, 196, 220,
    247, 247, 247, 220, 247,
    262, 247, 247,
    220, 220, 220, 196, 220,
    247, 196, 220,
    247, 247, 247, 220, 247,
    262, 294, 330, 330,
    294, 330, 294, 262, 220,
    196
  };

  static const int duration[] = {
    150,
    300, 150, 150, 150, 150,
    450, 300, 150,
    300, 150, 150, 150, 150,
    450, 300, 150,
    300, 150, 150, 150, 150,
    450, 300, 150,
    150, 150, 150, 150, 150, 150,
    750, 150,
    150, 150, 150, 300, 150,
    750, 150,
    150, 150, 150, 300, 150,
    600, 150, 150,
    300, 150, 150, 150, 150,
    450, 300, 150,
    300, 150, 150, 150, 150,
    450, 300, 150,
    300, 150, 150, 150, 150,
    300, 150, 300, 150,
    150, 150, 150, 300, 150,
    750
  };

  int length = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < length; i++) {
    setSongTone(melody[i]);
    delay(duration[i]);
    setAllBuzzersOff();
    delay(40);
    if (restartLoop) {
      restartLoop = false;
      setAllBuzzersOff();
      freePlay = true;
      return;
    }
  }
}
void grandOldDukeOfYork() {

  static const int melody[] = {
    494, 440,
    392, 294, 247, 294,
    392, 392,
    440, 440, 440, 440,
    440, 440,
    494, 494, 494, 494, 494,
    523, 523, 523, 523, 523, 523,
    494, 392, 440, 370,
    392, 0,

    392, 392, 392, 392, 392, 392,
    392, 392,
    440, 440, 440, 440, 440, 440,
    440, 440,
    494, 494, 494, 494, 494,
    523, 523, 523, 523, 523,
    494, 392, 440, 370,
    392
  };

  static const int duration[] = {
    450, 150,
    300, 300, 300, 300,
    900, 300,
    300, 300, 300, 300,
    900, 300,
    300, 300, 300, 150, 150,
    300, 150, 150, 300, 150, 150,
    300, 300, 300, 300,
    300, 900,

    300, 150, 150, 300, 150, 150,
    900, 300,
    300, 150, 150, 300, 150, 150,
    900, 300,
    300, 150, 150, 300, 300,
    300, 300, 300, 150, 150,
    300, 300, 300, 300,
    600
  };

  int length = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < length; i++) {
    setSongTone(melody[i]);
    delay(duration[i]);
    setAllBuzzersOff();
    delay(40);
    if (restartLoop) {
      restartLoop = false;
      setAllBuzzersOff();
      freePlay = true;
      return;
    }
  }
}
const songs songList[] = {
  happyBirthday,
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
  jollyGoodFellow,
  grandOldDukeOfYork
};

const String songNames[] = {
  "Happy Birthday",
  "Twinkle Twinkle",
  "Mary Had A Little Lamb",
  "Ode To Joy",
  "Yankee Doodle",
  "Camptown Races",
  "Saints Go Marching In",
  "London Bridge",
  "Auld Lang Syne",
  "Home On The Range",
  "Coming Round The Mountain",
  "This Old Man",
  "Frere Jacques",
  "Jolly Good Fellow",
  "Grand Old Duke Of York"
};

const size_t songCount = sizeof(songList) / sizeof(songList[0]);
size_t currentSongIndex = 0;

//---------------------------------------------------------------------------------------------------------------------------------------

void initDisplay() {
  Wire.setSDA(0);
  Wire.setSCL(1);
  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    while (1) {}
  }
}

void freePlayMode() {
  int pressedButtonIndexes[3] = {-1, -1, -1};
  size_t pressedCount = 0;
  bool activity = false;

  for (size_t i = 0; i < buttonCount && pressedCount < buzzerCount; i++) {
    if (digitalRead(buttons[i]) == LOW) {
      pressedButtonIndexes[pressedCount++] = i;
      activity = true;
    }
  }

  if (activity) {
    lastActivityMs = millis();
  }

  bool chordChanged = false;
  for (size_t buzzer = 0; buzzer < buzzerCount; buzzer++) {
    if (activeChordIndexes[buzzer] !=
        (buzzer < pressedCount ? pressedButtonIndexes[buzzer] : -1)) {
      chordChanged = true;
    }
  }

  if (chordChanged) {
    for (size_t buzzer = 0; buzzer < buzzerCount; buzzer++) {
      activeChordIndexes[buzzer] =
        buzzer < pressedCount ? pressedButtonIndexes[buzzer] : -1;

      if (buzzer < pressedCount) {
        tone(buzzerPins[buzzer],
             notes[pressedButtonIndexes[buzzer]]);
      } else {
        noTone(buzzerPins[buzzer]);
      }
    }
  }

  currentFrequency = pressedCount > 0
                       ? notes[pressedButtonIndexes[0]]
                       : 0;
  delay(2);
  if (restartLoop) {
    restartLoop = false;
    setAllBuzzersOff();
    currentFrequency = 0;
    lastActivityMs = millis();
    freePlay = false;
    return;
  }
}

void sleepUntilSongButtonPress() {
  setAllBuzzersOff();
  currentFrequency = 0;
  display.ssd1306_command(SSD1306_DISPLAYOFF);
  detachInterrupt(digitalPinToInterrupt(songButton));
  int sleepResult = low_power_dormant_until_gpio_pin_state(
    songButton, true, false, DORMANT_CLOCK_SOURCE_ROSC, nullptr);
  if (sleepResult != 0) {
    Serial.print(F("Failed to enter dormant mode: "));
    Serial.println(sleepResult);
    attachInterrupt(digitalPinToInterrupt(songButton), songButtonISR, FALLING);
    display.ssd1306_command(SSD1306_DISPLAYON);
    lastActivityMs = millis();
    return;
  }

  while (digitalRead(songButton) == LOW) {
    delay(1);
  }
  delay(30);
  restartLoop = false;
  attachInterrupt(digitalPinToInterrupt(songButton), songButtonISR, FALLING);

  lastActivityMs = millis();
  freePlay = true;
  display.ssd1306_command(SSD1306_DISPLAYON);
}

bool wrapTextToWidth(const String& text, uint8_t size, String& wrapped,
                     uint8_t& lineCount) {
  wrapped = "";
  lineCount = 0;
  String line;
  const uint16_t widthLimit = display.width() - 4;

  display.setTextSize(size);

  int wordStart = 0;
  while (wordStart <= text.length()) {
    int wordEnd = text.indexOf(' ', wordStart);
    if (wordEnd < 0) {
      wordEnd = text.length();
    }

    String word = text.substring(wordStart, wordEnd);
    String candidate = line.length() == 0 ? word : line + " " + word;
    int16_t x1, y1;
    uint16_t w, h;
    display.getTextBounds(candidate, 0, 0, &x1, &y1, &w, &h);

    if (w <= widthLimit) {
      line = candidate;
    } else {
      if (line.length() > 0) {
        wrapped += line;
        wrapped += '\n';
        lineCount++;
        line = "";
      }

      for (unsigned int i = 0; i < word.length(); i++) {
        candidate = line + word[i];
        display.getTextBounds(candidate, 0, 0, &x1, &y1, &w, &h);
        if (w > widthLimit && line.length() > 0) {
          wrapped += line;
          wrapped += '\n';
          lineCount++;
          line = "";
        }
        line += word[i];
      }
    }

    if (wordEnd == text.length()) {
      break;
    }
    wordStart = wordEnd + 1;
  }

  if (line.length() > 0) {
    wrapped += line;
    lineCount++;
  }

  int16_t x1, y1;
  uint16_t maxWidth = 0, lineHeight = 0;
  int start = 0;
  for (uint8_t i = 0; i < lineCount; i++) {
    int end = wrapped.indexOf('\n', start);
    if (end < 0) end = wrapped.length();
    String line = wrapped.substring(start, end);

    uint16_t w, h;
    display.getTextBounds(line, 0, 0, &x1, &y1, &w, &h);
    if (w > maxWidth) maxWidth = w;
    if (h > lineHeight) lineHeight = h;

    start = end + 1;
  }

  return maxWidth <= display.width() - 4 &&
         lineCount * (lineHeight + 1) <= usableDisplayHeight - 4;
}

void printCenteredText(String text, uint8_t size, bool autoSize = false) {
  String wrappedText;
  uint8_t lineCount = 0;

  if (autoSize) {
    for (int candidate = 8; candidate >= 1; candidate--) {
      if (wrapTextToWidth(text, candidate, wrappedText, lineCount)) {
        size = candidate;
        break;
      }
      if (candidate == 1) {
        size = 1;
      }
    }
  } else {
    wrapTextToWidth(text, size, wrappedText, lineCount);
  }

  display.clearDisplay();
  display.setTextSize(size);
  display.setTextColor(SSD1306_WHITE);
  display.setTextWrap(false);

  int16_t lineHeight = 8 * size;
  int16_t totalHeight = static_cast<int16_t>(lineCount) * lineHeight;
  int16_t y = reservedTopPixels +
               (usableDisplayHeight - totalHeight) / 2;
  int start = 0;
  for (uint8_t i = 0; i < lineCount; i++) {
    int end = wrappedText.indexOf('\n', start);
    if (end < 0) {
      end = wrappedText.length();
    }
    String line = wrappedText.substring(start, end);

    int16_t x1, y1;
    uint16_t w, h;
    display.getTextBounds(line, 0, 0, &x1, &y1, &w, &h);
    display.setCursor((display.width() - w) / 2 - x1, y - y1);
    display.print(line);

    y += 8U * size;
    start = end + 1;
  }
  display.display();
}

void pauseBetweenSongs() {
  setAllBuzzersOff();
  uint32_t pauseStart = millis();

  while (millis() - pauseStart < 1000 && !restartLoop) {
    delay(10);
  }

  if (restartLoop) {
    restartLoop = false;
    setAllBuzzersOff();
    freePlay = true;
  }
}

//---------------------------------------------------------------------------------------------------------------------------------------------

void setup() {
  Serial.begin(115200);
  for (size_t i = 0; i < buttonCount; i++) {
    pinMode(buttons[i], INPUT_PULLUP);
  }
  for (size_t i = 0; i < buzzerCount; i++) {
    pinMode(buzzerPins[i], OUTPUT);
  }
  pinMode(songButton, INPUT_PULLUP);
  lastSongButtonInterruptMs = millis();
  attachInterrupt(digitalPinToInterrupt(songButton), songButtonISR, FALLING);
  lastActivityMs = millis();
  initDisplay();
  display.setRotation(0);
  display.setTextColor(SSD1306_BLACK);
  printCenteredText("Free Play", 2, false);
}

void loop() {
  if(freePlay){
    freePlayMode();
    if (freePlay && millis() - lastActivityMs >= idleTimeoutMs &&
        digitalRead(songButton) == HIGH) {
      sleepUntilSongButtonPress();
    }
    if (freePlay) {
      printCenteredText("Free Play", 2, false);
    }
  }
  else{
    while (!freePlay) {
      printCenteredText(songNames[currentSongIndex], 1, true);
      songList[currentSongIndex]();

      if (freePlay) {
        lastActivityMs = millis();
      }
      if (!freePlay) {
        pauseBetweenSongs();
      }
      if (!freePlay) {
        currentSongIndex = (currentSongIndex + 1) % songCount;
      }
    }
  }
}