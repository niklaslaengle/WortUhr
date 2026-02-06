#include <Adafruit_NeoPixel.h>
#include <Wire.h>
#include <RTClib.h>

// ================== LED ==================
#define PIN 18
#define NUMPIXELS 110

Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

// ================== RTC ==================
RTC_DS3231 rtc;

// ================== Var def ==================
#define BRIGHTNESS_DAY 100
#define BRIGHTNESS_NIGHT 40
#define NIGHT_START_HOUR 22
#define NIGHT_END_HOUR 6
#define NIGHT_END_MINUTE 30

// ================== ENUM ==================
enum Uhrzeit {
  U1,   U1_5,   U1_10,  U1_15,  U1_20,  U1_25,  U1_30,  U1_35,  U1_40,  U1_45,  U1_50,  U1_55,
  U2,   U2_5,   U2_10,  U2_15,  U2_20,  U2_25,  U2_30,  U2_35,  U2_40,  U2_45,  U2_50,  U2_55,
  U3,   U3_5,   U3_10,  U3_15,  U3_20,  U3_25,  U3_30,  U3_35,  U3_40,  U3_45,  U3_50,  U3_55,
  U4,   U4_5,   U4_10,  U4_15,  U4_20,  U4_25,  U4_30,  U4_35,  U4_40,  U4_45,  U4_50,  U4_55,
  U5,   U5_5,   U5_10,  U5_15,  U5_20,  U5_25,  U5_30,  U5_35,  U5_40,  U5_45,  U5_50,  U5_55,
  U6,   U6_5,   U6_10,  U6_15,  U6_20,  U6_25,  U6_30,  U6_35,  U6_40,  U6_45,  U6_50,  U6_55,
  U7,   U7_5,   U7_10,  U7_15,  U7_20,  U7_25,  U7_30,  U7_35,  U7_40,  U7_45,  U7_50,  U7_55,
  U8,   U8_5,   U8_10,  U8_15,  U8_20,  U8_25,  U8_30,  U8_35,  U8_40,  U8_45,  U8_50,  U8_55,
  U9,   U9_5,   U9_10,  U9_15,  U9_20,  U9_25,  U9_30,  U9_35,  U9_40,  U9_45,  U9_50,  U9_55,
  U10,  U10_5,  U10_10, U10_15, U10_20, U10_25, U10_30, U10_35, U10_40, U10_45, U10_50, U10_55,
  U11,  U11_5,  U11_10, U11_15, U11_20, U11_25, U11_30, U11_35, U11_40, U11_45, U11_50, U11_55,
  U12,  U12_5,  U12_10, U12_15, U12_20, U12_25, U12_30, U12_35, U12_40, U12_45, U12_50, U12_55
  };

// ================= RGB Int =================

int R;
int G;
int B;

// ================== Brightness func ==================
bool isNightTime(int hour, int minute) {
    if (hour >= NIGHT_START_HOUR || hour < NIGHT_END_HOUR) {
        return true;
    } else if (hour == NIGHT_END_HOUR && minute < NIGHT_END_MINUTE) {
        return true;
    }
    return false;
}
void updateBrightness() {
    DateTime now = rtc.now();
    if (isNightTime(now.hour(), now.minute())) {
        pixels.setBrightness(BRIGHTNESS_NIGHT);
    } else {
        pixels.setBrightness(BRIGHTNESS_DAY);
    }
}

// ================== SETUP ==================
void setup() {
      Serial.begin(115200);

      pixels.begin();
      pixels.clear();
      pixels.show();

      if (!rtc.begin()) {
        Serial.println("RTC nicht gefunden!");
        while (1);
      }
      //To setup the time of the RTC Modul
        //rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
}

void loop() {

    updateBrightness();

      R = 255; 
      G = 255; 
      B = 180;

      DateTime now = rtc.now();

      Uhrzeit aktuelleZeit = getUhrzeitFromRTC(now.hour(),now.minute());
      
      switch (aktuelleZeit) {
        // ===== U1 =====
        case U1:       pixels.clear(); es(); ist(); ein();         uhr();                          pixels.show(); break;
        case U1_5:     pixels.clear(); es(); ist(); funf_();       nach();   eins();               pixels.show(); break;
        case U1_10:    pixels.clear(); es(); ist(); zehn_();       nach();   eins();               pixels.show(); break;
        case U1_15:    pixels.clear(); es(); ist(); viertel();     zwei();                         pixels.show(); break;
        case U1_20:    pixels.clear(); es(); ist(); zwanzig_();    nach();   eins();               pixels.show(); break;
        case U1_25:    pixels.clear(); es(); ist(); funf_();       vor();    halb();    zwei();    pixels.show(); break;
        case U1_30:    pixels.clear(); es(); ist(); halb();        zwei();                         pixels.show(); break;
        case U1_35:    pixels.clear(); es(); ist(); funf_();       nach();   halb();    zwei();    pixels.show(); break;
        case U1_40:    pixels.clear(); es(); ist(); zwanzig_();    vor();    zwei();               pixels.show(); break;
        case U1_45:    pixels.clear(); es(); ist(); dreiViertel(); zwei();                         pixels.show(); break;
        case U1_50:    pixels.clear(); es(); ist(); zehn_();       vor();    zwei();               pixels.show(); break;
        case U1_55:    pixels.clear(); es(); ist(); funf_();       vor();    zwei();               pixels.show(); break;

        // ===== U2 =====
        case U2:       pixels.clear(); es(); ist(); zwei();         uhr();                         pixels.show(); break;
        case U2_5:     pixels.clear(); es(); ist(); funf_();       nach();   zwei();               pixels.show(); break;
        case U2_10:    pixels.clear(); es(); ist(); zehn_();       nach();   zwei();               pixels.show(); break;
        case U2_15:    pixels.clear(); es(); ist(); viertel();     drei();                         pixels.show(); break;
        case U2_20:    pixels.clear(); es(); ist(); zwanzig_();    nach();   zwei();               pixels.show(); break;
        case U2_25:    pixels.clear(); es(); ist(); funf_();       vor();    halb();    drei();    pixels.show(); break;
        case U2_30:    pixels.clear(); es(); ist(); halb();        drei();                         pixels.show(); break;
        case U2_35:    pixels.clear(); es(); ist(); funf_();       nach();   halb();    drei();    pixels.show(); break;
        case U2_40:    pixels.clear(); es(); ist(); zwanzig_();    vor();    drei();               pixels.show(); break;
        case U2_45:    pixels.clear(); es(); ist(); dreiViertel(); drei();                         pixels.show(); break;
        case U2_50:    pixels.clear(); es(); ist(); zehn_();       vor();    drei();               pixels.show(); break;
        case U2_55:    pixels.clear(); es(); ist(); funf_();       vor();    drei();               pixels.show(); break;

        // ===== U3 =====
        case U3:       pixels.clear(); es(); ist(); drei();         uhr();                         pixels.show(); break;
        case U3_5:     pixels.clear(); es(); ist(); funf_();       nach();   drei();               pixels.show(); break;
        case U3_10:    pixels.clear(); es(); ist(); zehn_();       nach();   drei();               pixels.show(); break;
        case U3_15:    pixels.clear(); es(); ist(); viertel();     vier();                         pixels.show(); break;
        case U3_20:    pixels.clear(); es(); ist(); zwanzig_();    nach();   drei();               pixels.show(); break;
        case U3_25:    pixels.clear(); es(); ist(); funf_();       vor();    halb();    vier();    pixels.show(); break;
        case U3_30:    pixels.clear(); es(); ist(); halb();        vier();                         pixels.show(); break;
        case U3_35:    pixels.clear(); es(); ist(); funf_();       nach();   halb();    vier();    pixels.show(); break;
        case U3_40:    pixels.clear(); es(); ist(); zwanzig_();    vor();    vier();               pixels.show(); break;
        case U3_45:    pixels.clear(); es(); ist(); dreiViertel(); vier();                         pixels.show(); break;
        case U3_50:    pixels.clear(); es(); ist(); zehn_();       vor();    vier();               pixels.show(); break;
        case U3_55:    pixels.clear(); es(); ist(); funf_();       vor();    vier();               pixels.show(); break;

        // ===== U4 =====
        case U4:       pixels.clear(); es(); ist(); vier();         uhr();                         pixels.show(); break;
        case U4_5:     pixels.clear(); es(); ist(); funf_();       nach();   vier();               pixels.show(); break;
        case U4_10:    pixels.clear(); es(); ist(); zehn_();       nach();   vier();               pixels.show(); break;
        case U4_15:    pixels.clear(); es(); ist(); viertel();     funf();                         pixels.show(); break;
        case U4_20:    pixels.clear(); es(); ist(); zwanzig_();    nach();   vier();               pixels.show(); break;
        case U4_25:    pixels.clear(); es(); ist(); funf_();       vor();    halb();    funf();    pixels.show(); break;
        case U4_30:    pixels.clear(); es(); ist(); halb();        funf();                         pixels.show(); break;
        case U4_35:    pixels.clear(); es(); ist(); funf_();       nach();   halb();    funf();    pixels.show(); break;
        case U4_40:    pixels.clear(); es(); ist(); zwanzig_();    vor();    funf();               pixels.show(); break;
        case U4_45:    pixels.clear(); es(); ist(); dreiViertel(); funf();                         pixels.show(); break;
        case U4_50:    pixels.clear(); es(); ist(); zehn_();       vor();    funf();               pixels.show(); break;
        case U4_55:    pixels.clear(); es(); ist(); funf_();       vor();    funf();               pixels.show(); break;

        // ----- U5 -----
        case U5:      pixels.clear(); es(); ist(); funf();         uhr();                          pixels.show(); break;
        case U5_5:    pixels.clear(); es(); ist(); funf_();        nach();   funf();               pixels.show(); break;
        case U5_10:   pixels.clear(); es(); ist(); zehn_();        nach();   funf();               pixels.show(); break;
        case U5_15:   pixels.clear(); es(); ist(); viertel();      sechs();                        pixels.show(); break;
        case U5_20:   pixels.clear(); es(); ist(); zwanzig_();     nach();   funf();               pixels.show(); break;
        case U5_25:   pixels.clear(); es(); ist(); funf_();        vor();    halb();    sechs();   pixels.show(); break;
        case U5_30:   pixels.clear(); es(); ist(); halb();         sechs();                        pixels.show(); break;
        case U5_35:   pixels.clear(); es(); ist(); funf_();        nach();   halb();    sechs();   pixels.show(); break;
        case U5_40:   pixels.clear(); es(); ist(); zwanzig_();     vor();    sechs();              pixels.show(); break;
        case U5_45:   pixels.clear(); es(); ist(); dreiViertel();  sechs();                        pixels.show(); break;
        case U5_50:   pixels.clear(); es(); ist(); zehn_();        vor();    sechs();              pixels.show(); break;
        case U5_55:   pixels.clear(); es(); ist(); funf_();        vor();    sechs();              pixels.show(); break;

        // ----- U6 -----
        case U6:      pixels.clear(); es(); ist(); sechs();        uhr();                          pixels.show(); break;
        case U6_5:    pixels.clear(); es(); ist(); funf_();        nach();   sechs();              pixels.show(); break;
        case U6_10:   pixels.clear(); es(); ist(); zehn_();        nach();   sechs();              pixels.show(); break;
        case U6_15:   pixels.clear(); es(); ist(); viertel();      sieben();                       pixels.show(); break;
        case U6_20:   pixels.clear(); es(); ist(); zwanzig_();     nach();   sechs();              pixels.show(); break;
        case U6_25:   pixels.clear(); es(); ist(); funf_();        vor();    halb();    sieben();  pixels.show(); break;
        case U6_30:   pixels.clear(); es(); ist(); halb();         sieben();                       pixels.show(); break;
        case U6_35:   pixels.clear(); es(); ist(); funf_();        nach();   halb();    sieben();  pixels.show(); break;
        case U6_40:   pixels.clear(); es(); ist(); zwanzig_();     vor();    sieben();             pixels.show(); break;
        case U6_45:   pixels.clear(); es(); ist(); dreiViertel();  sieben();                       pixels.show(); break;
        case U6_50:   pixels.clear(); es(); ist(); zehn_();        vor();    sieben();             pixels.show(); break;
        case U6_55:   pixels.clear(); es(); ist(); funf_();        vor();    sieben();             pixels.show(); break;

        // ----- U7 -----
        case U7:      pixels.clear(); es(); ist(); sieben();       uhr();                          pixels.show(); break;
        case U7_5:    pixels.clear(); es(); ist(); funf_();        nach();   sieben();             pixels.show(); break;
        case U7_10:   pixels.clear(); es(); ist(); zehn_();        nach();   sieben();             pixels.show(); break;
        case U7_15:   pixels.clear(); es(); ist(); viertel();      acht();                         pixels.show(); break;
        case U7_20:   pixels.clear(); es(); ist(); zwanzig_();     nach();   sieben();             pixels.show(); break;
        case U7_25:   pixels.clear(); es(); ist(); funf_();        vor();    halb();    acht();    pixels.show(); break;
        case U7_30:   pixels.clear(); es(); ist(); halb();         acht();                         pixels.show(); break;
        case U7_35:   pixels.clear(); es(); ist(); funf_();        nach();   halb();    acht();    pixels.show(); break;
        case U7_40:   pixels.clear(); es(); ist(); zwanzig_();     vor();    acht();               pixels.show(); break;
        case U7_45:   pixels.clear(); es(); ist(); dreiViertel();  acht();                         pixels.show(); break;
        case U7_50:   pixels.clear(); es(); ist(); zehn_();        vor();    acht();               pixels.show(); break;
        case U7_55:   pixels.clear(); es(); ist(); funf_();        vor();    acht();               pixels.show(); break;

        // ----- U8 -----
        case U8:      pixels.clear(); es(); ist(); acht();         uhr();                          pixels.show(); break;
        case U8_5:    pixels.clear(); es(); ist(); funf_();        nach();   acht();               pixels.show(); break;
        case U8_10:   pixels.clear(); es(); ist(); zehn_();        nach();   acht();               pixels.show(); break;
        case U8_15:   pixels.clear(); es(); ist(); viertel();      neun();                         pixels.show(); break;
        case U8_20:   pixels.clear(); es(); ist(); zwanzig_();     nach();   acht();               pixels.show(); break;
        case U8_25:   pixels.clear(); es(); ist(); funf_();        vor();    halb();    neun();    pixels.show(); break;
        case U8_30:   pixels.clear(); es(); ist(); halb();         neun();                         pixels.show(); break;
        case U8_35:   pixels.clear(); es(); ist(); funf_();        nach();   halb();    neun();    pixels.show(); break;
        case U8_40:   pixels.clear(); es(); ist(); zwanzig_();     vor();    neun();               pixels.show(); break;
        case U8_45:   pixels.clear(); es(); ist(); dreiViertel();  neun();                         pixels.show(); break;
        case U8_50:   pixels.clear(); es(); ist(); zehn_();        vor();    neun();               pixels.show(); break;
        case U8_55:   pixels.clear(); es(); ist(); funf_();        vor();    neun();               pixels.show(); break;

        // ----- U9 -----
        case U9:      pixels.clear(); es(); ist(); neun();         uhr();                          pixels.show(); break;
        case U9_5:    pixels.clear(); es(); ist(); funf_();        nach();   neun();               pixels.show(); break;
        case U9_10:   pixels.clear(); es(); ist(); zehn_();        nach();   neun();               pixels.show(); break;
        case U9_15:   pixels.clear(); es(); ist(); viertel();      zehn();                         pixels.show(); break;
        case U9_20:   pixels.clear(); es(); ist(); zwanzig_();     nach();   neun();               pixels.show(); break;
        case U9_25:   pixels.clear(); es(); ist(); funf_();        vor();    halb();    zehn();    pixels.show(); break;
        case U9_30:   pixels.clear(); es(); ist(); halb();         zehn();                         pixels.show(); break;
        case U9_35:   pixels.clear(); es(); ist(); funf_();        nach();   halb();    zehn();    pixels.show(); break;
        case U9_40:   pixels.clear(); es(); ist(); zwanzig_();     vor();    zehn();               pixels.show(); break;
        case U9_45:   pixels.clear(); es(); ist(); dreiViertel();  zehn();                         pixels.show(); break;
        case U9_50:   pixels.clear(); es(); ist(); zehn_();        vor();    zehn();               pixels.show(); break;
        case U9_55:   pixels.clear(); es(); ist(); funf_();        vor();    zehn();               pixels.show(); break;

        // ----- U10 -----
        case U10:     pixels.clear(); es(); ist(); zehn();         uhr();                          pixels.show(); break;
        case U10_5:   pixels.clear(); es(); ist(); funf_();        nach();   zehn();               pixels.show(); break;
        case U10_10:  pixels.clear(); es(); ist(); zehn_();        nach();   zehn();               pixels.show(); break;
        case U10_15:  pixels.clear(); es(); ist(); viertel();      elf();                          pixels.show(); break;
        case U10_20:  pixels.clear(); es(); ist(); zwanzig_();     nach();   zehn();               pixels.show(); break;
        case U10_25:  pixels.clear(); es(); ist(); funf_();        vor();    halb();    elf();     pixels.show(); break;
        case U10_30:  pixels.clear(); es(); ist(); halb();         elf();                          pixels.show(); break;
        case U10_35:  pixels.clear(); es(); ist(); funf_();        nach();   halb();    elf();     pixels.show(); break;
        case U10_40:  pixels.clear(); es(); ist(); zwanzig_();     vor();    elf();                pixels.show(); break;
        case U10_45:  pixels.clear(); es(); ist(); dreiViertel();  elf();                          pixels.show(); break;
        case U10_50:  pixels.clear(); es(); ist(); zehn_();        vor();    elf();                pixels.show(); break;
        case U10_55:  pixels.clear(); es(); ist(); funf_();        vor();    elf();                pixels.show(); break;

        // ----- U11 -----
        case U11:     pixels.clear(); es(); ist(); elf();          uhr();                          pixels.show(); break;
        case U11_5:   pixels.clear(); es(); ist(); funf_();        nach();   elf();                pixels.show(); break;
        case U11_10:  pixels.clear(); es(); ist(); zehn_();        nach();   elf();                pixels.show(); break;
        case U11_15:  pixels.clear(); es(); ist(); viertel();      zwolf();                        pixels.show(); break;
        case U11_20:  pixels.clear(); es(); ist(); zwanzig_();     nach();   elf();                pixels.show(); break;
        case U11_25:  pixels.clear(); es(); ist(); funf_();        vor();    halb();    zwolf();   pixels.show(); break;
        case U11_30:  pixels.clear(); es(); ist(); halb();         zwolf();                        pixels.show(); break;
        case U11_35:  pixels.clear(); es(); ist(); funf_();        nach();   halb();    zwolf();   pixels.show(); break;
        case U11_40:  pixels.clear(); es(); ist(); zwanzig_();     vor();    zwolf();              pixels.show(); break;
        case U11_45:  pixels.clear(); es(); ist(); dreiViertel();  zwolf();                        pixels.show(); break;
        case U11_50:  pixels.clear(); es(); ist(); zehn_();        vor();    zwolf();              pixels.show(); break;
        case U11_55:  pixels.clear(); es(); ist(); funf_();        vor();    zwolf();              pixels.show(); break;

          // ===== U12 =====
        case U12:      pixels.clear(); es(); ist(); zwolf();        uhr();                         pixels.show(); break;
        case U12_5:    pixels.clear(); es(); ist(); funf_();       nach();   zwolf();              pixels.show(); break;
        case U12_10:   pixels.clear(); es(); ist(); zehn_();       nach();   zwolf();              pixels.show(); break;
        case U12_15:   pixels.clear(); es(); ist(); viertel();     eins();                         pixels.show(); break;
        case U12_20:   pixels.clear(); es(); ist(); zwanzig_();    nach();   zwolf();              pixels.show(); break;
        case U12_25:   pixels.clear(); es(); ist(); funf_();       vor();    halb();    eins();    pixels.show(); break;
        case U12_30:   pixels.clear(); es(); ist(); halb();        eins();                         pixels.show(); break;
        case U12_35:   pixels.clear(); es(); ist(); funf_();       nach();   halb();    eins();    pixels.show(); break;
        case U12_40:   pixels.clear(); es(); ist(); zwanzig_();    vor();    eins();               pixels.show(); break;
        case U12_45:   pixels.clear(); es(); ist(); dreiViertel(); eins();                         pixels.show(); break;
        case U12_50:   pixels.clear(); es(); ist(); zehn_();       vor();    eins();               pixels.show(); break;
        case U12_55:   pixels.clear(); es(); ist(); funf_();       vor();    eins();               pixels.show(); break;
        default: //default
          break;
      }
}

// ================== Calc the Time ==================

Uhrzeit getUhrzeitFromRTC(int hour, int minute) {

  int m = (minute / 5) * 5;

  int h = hour % 12;
  if (h == 0) h = 12;

  int index = (h - 1) * 12 + (m / 5);
  return static_cast<Uhrzeit>(index);
}


// ================== WORT-FUNKTIONEN ==================
void es()          {for (int i = 0; i <= 1; i++)     {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void ist()         {for (int i = 3; i <= 5; i++)     {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void uhr()         {for (int i = 107; i <= 109; i++) {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void viertel()     {for (int i = 26; i <= 32; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void halb()        {for (int i = 44; i <= 47; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void vor()         {for (int i = 33; i <= 35; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void nach()        {for (int i = 40; i <= 43; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void dreiViertel() {for (int i = 22; i <= 32; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void zwolf()       {for (int i = 94; i <= 98; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void eins()        {for (int i = 55; i <= 58; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void ein()         {for (int i = 55; i <= 57; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void zwei()        {for (int i = 62; i <= 65; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void drei()        {for (int i = 66; i <= 69; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void vier()        {for (int i = 73; i <= 76; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void funf()        {for (int i = 51; i <= 54; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void funf_()       {for (int i = 7; i <= 10; i++)    {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void sechs()  	   {for (int i = 77; i <= 81; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void sieben()      {for (int i = 88; i <= 93; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void acht()        {for (int i = 84; i <= 87; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void neun()        {for (int i = 102; i <= 105; i++) {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void zehn()        {for (int i = 99; i <= 102; i++)  {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void elf()         {for (int i = 49; i <= 51; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void zehn_()       {for (int i = 11; i <= 14; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}
void zwanzig_()    {for (int i = 15; i <= 21; i++)   {pixels.setPixelColor(i, pixels.Color(R, G, B));}}

