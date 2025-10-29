/* MIDI Melody Conversion
 * Adapted for Grove Buzzer on D3 with RGB LCD Display
 */

#include <Wire.h>
#include "rgb_lcd.h"

// Pin definitions
const int pinButton = 4;
const int pinBuzzer = 3;
const int pinTemp = A0;
const int pinLight = A1;
const int pinPot = A2;

// States
enum MainState { MODE123, CHRISTMAS };
enum Mode123State { TIME, TEMP, LIGHT };
enum LightState { BRIGHT, DARK };

// Events
enum Event { NO_EVENT,BUTTON,TICK_UP,TICK_DOWN,LIGHT_ON,LIGHT_OFF};

// Current states
MainState mainState = MODE123;
Mode123State mode123State = TIME;
LightState lightState = BRIGHT;

// RGB LCD
rgb_lcd lcd;

// Music variables
const int christmasLength = 28;
char christmasNotes[] = "eeeeeegcde fffffeeeeedde"; 
int christmasBeats[] = {1,1,2,1,1,2,1,1,1,1,4,1,1,1,1,1,1,1,1,1,1,1,1,1,2,1,1,4};
int tempo = 200;
bool playMusic = false;
int currentNote = 0;
unsigned long lastNoteTime = 0;
bool musicPaused = false;

const int colorR = 255;
const int colorG = 0;
const int colorB = 255;


void playTone(int tone, int duration) {
    for (long i = 0; i < duration * 1000L; i += tone * 2) {
        digitalWrite(speakerPin, HIGH);
        delayMicroseconds(tone);
        digitalWrite(speakerPin, LOW);
        delayMicroseconds(tone);
    }
}

void playNote(char note, int duration) {
    char names[] = { 'c', 'd', 'e', 'f', 'g', 'a', 'b', 'C' };
    int tones[] = { 1915, 1700, 1519, 1432, 1275, 1136, 1014, 956 };

    for (int i = 0; i < 8; i++) {
        if (names[i] == note) {
            playTone(tones[i], duration);
        }
    }
}

void handleState(State S) {
    switch(S) {
        case Mode123:
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("Mode 123");
            playMusic = false; 
            currentNote = 0; 
            break;
        case Christmas:
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("Merry Christmas!");
            lcd.setCursor(0, 1);
            lcd.print("25 : 12");
            playMusic = true; 
            currentNote = 0;
            lastNoteTime = millis(); 
            break;
    }
}

void updateState() {
    if (digitalRead(pinButton) == HIGH) {
        if (!buttonPressed) {
            buttonPressed = true;
            
            if (s == Mode123) {
                s = Christmas;
            } else {
                s = Mode123;
            }
            handleState(s);
        }
    } else {
        buttonPressed = false;
    }
}

void playMusicInBackground() {
    if (!playMusic || currentNote >= length) {
        return;
    }
    
    unsigned long currentTime = millis();
    
    if (currentTime - lastNoteTime >= (beats[currentNote] * tempo + tempo / 2)) {
        if (notes[currentNote] == ' ') {
        } else {
            playNote(notes[currentNote], beats[currentNote] * tempo);
        }
        
        currentNote++;
        
        lastNoteTime = currentTime;
        
        if (currentNote >= length) {
            playMusic = false;
        }
    }
}

void setup() {
    Serial.begin(9600);
    lcd.begin(16, 2);
    lcd.setRGB(255, 0, 255);
    pinMode(pinButton, INPUT);
    pinMode(pinBuzzer, OUTPUT);
    pinMode(pinTemp, INPUT);
    pinMode(pinLight, INPUT);
    pinMode(pinPot, INPUT);
    }

void loop() {
    Event event = checkEvents();
    
    if (event != NO_EVENT) {
        handleState(event);
    }
    
    if (mainState == MODE123) {
        if (mode123State == TIME) {
            lcd.setCursor(0, 1);
            lcd.print("Time: ");
            lcd.print(millis() / 1000);
            lcd.print("s  ");
        }
        else if (mode123State == TEMP) {
            lcd.setCursor(0, 1);
            lcd.print("Temp: ");
            float temp = readTemperature();
            lcd.print(temp, 1);
            lcd.print("C  ");
        }
    }    
    if (mainState == CHRISTMAS && playMusic) {
        playMusicInBackground();
    }
    
    delay(50);
    }
