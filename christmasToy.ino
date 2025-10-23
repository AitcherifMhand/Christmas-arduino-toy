/* MIDI Melody Conversion
 * Adapted for Grove Buzzer on D3 with RGB LCD Display
 */

enum State {Mode123 = 0, Christmas = 1};
enum Events {Button = 0};

State s = Mode123;
int speakerPin = 3;  // Grove Buzzer connect to D3
const int pinButton = 4;
#include <Wire.h>
#include "rgb_lcd.h"

rgb_lcd lcd;

const int colorR = 255;
const int colorG = 0;
const int colorB = 255;
int length = 15; // the number of notes
char notes[] = "ccggaagffeeddc "; // a space represents a rest
int beats[] = { 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 2, 4 };
int tempo = 300;

bool playMusic = false;
int currentNote = 0;
unsigned long lastNoteTime = 0;
bool buttonPressed = false;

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
    lcd.begin(16, 2);
    lcd.setRGB(colorR, colorG, colorB);
    pinMode(speakerPin, OUTPUT);
    pinMode(pinButton, INPUT);
    
    handleState(s);
}

void loop() {
    updateState();
    
    if (s == Mode123) {
        lcd.setCursor(0, 1);
        lcd.print("Time: ");
        lcd.print(millis() / 1000);
        lcd.print("s  ");
    }
    
    if (s == Christmas && playMusic) {
        playMusicInBackground();
    }
    
    delay(50);
}
