/* Christmas Gadget - Basic State Machine Implementation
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

// Button debouncing
bool lastButtonState = LOW;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

void playTone(int tone, int duration);
void playNote(char note, int duration);
void handleState(Event event);
Event checkEvents();
void playMusicInBackground();
void enterState();

void setup() {
    Serial.begin(9600);
    
    lcd.begin(16, 2);
    lcd.setRGB(255, 0, 255);
    
    pinMode(pinButton, INPUT);
    pinMode(pinBuzzer, OUTPUT);
    pinMode(pinTemp, INPUT);
    pinMode(pinLight, INPUT);
    pinMode(pinPot, INPUT);
    
    enterState();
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
            lcd.print("--.-");
            lcd.print("C  ");
        }
    }
    
    if (mainState == CHRISTMAS && playMusic) {
        playMusicInBackground();
    }
    
    delay(50);
}

Event checkEvents() {
    bool reading = digitalRead(pinButton);
    
    if (reading != lastButtonState) {
        lastDebounceTime = millis();
        lastButtonState = reading;  
    }
    
    if (reading == HIGH) { 
        return BUTTON;
    }
 
    lastButtonState = reading;
    
    return NO_EVENT;
}

void handleState(Event event) {
    switch(mainState) {
        case MODE123:
            switch(event) {
                case BUTTON:
                    mainState = CHRISTMAS;
                    enterState();
                    return;
            }
            break;
            
        case CHRISTMAS:
            switch(event) {
                case BUTTON:
                    mainState = MODE123;
                    mode123State = TIME;
                    enterState();
                    break;
            }
            break;
    }
} 

void enterState() {
    switch(mainState) {
        case MODE123:
            playMusic = false;            
            switch(mode123State) {
                case TIME:
                    lcd.clear();
                    lcd.setCursor(0, 0);
                    lcd.print("TIME MODE");
                    break;
                    
                case TEMP:
                    lcd.clear();
                    lcd.setCursor(0, 0);
                    lcd.print("TEMP MODE");
                    break;
                    
                case LIGHT:
                    lcd.clear();
                    lcd.setCursor(0, 0);
                    lcd.print("LIGHT MODE");
                    break;
            }
            break;
            
        case CHRISTMAS:
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("25 : 12");
            playMusic = true;
            currentNote = 0;
            lastNoteTime = millis();
            break;
    }
}

void playTone(int tone, int duration) {
    for (long i = 0; i < duration * 1000L; i += tone * 2) {
        digitalWrite(pinBuzzer, HIGH);
        delayMicroseconds(tone);
        digitalWrite(pinBuzzer, LOW);
        delayMicroseconds(tone);
    }
}

void playNote(char note, int duration) {
    char names[] = {'c', 'd', 'e', 'f', 'g', 'a', 'b', 'C'};
    int tones[] = {1915, 1700, 1519, 1432, 1275, 1136, 1014, 956};
    
    for (int i = 0; i < 8; i++) {
        if (names[i] == note) {
            playTone(tones[i], duration);
            return;
        }
    }
}

void playMusicInBackground() {
    if (!playMusic || currentNote >= christmasLength) {
        if (currentNote >= christmasLength) {
            currentNote = 0;
        }
        return;
    }
    
    unsigned long currentTime = millis();
    
    if (currentTime - lastNoteTime >= (christmasBeats[currentNote] * tempo + tempo / 2)) {
        if (christmasNotes[currentNote] != ' ') {
            playNote(christmasNotes[currentNote], christmasBeats[currentNote] * tempo);
        }
        
        currentNote++;
        lastNoteTime = currentTime;
    }
}