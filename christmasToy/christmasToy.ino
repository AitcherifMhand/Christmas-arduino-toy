/* Christmas Gadget - Refactored State Machine Implementation
 * Single handleState function with event-driven architecture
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

// Button debouncing
bool lastButtonState = LOW;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

// Potentiometer
int lastPotValue = -1;
int currentPotDiscreteValue = -1;

// Light sensor
const int lightThreshold = 400;
bool lastLightState = true; // true = bright

// Temperature sensor
const int B = 3975;

void playTone(int tone, int duration);
void playNote(char note, int duration);
void playClickSound();
void handleState(Event event);
Event checkEvents();
void playMusicInBackground();
float readTemperature();
int readDiscretePotValue();
bool isLightBright();
void enterState();

void setup() {
    Serial.begin(9600);
    
    // Initialize LCD
    lcd.begin(16, 2);
    lcd.setRGB(255, 0, 255);
    
    // Setup pins
    pinMode(pinButton, INPUT);
    pinMode(pinBuzzer, OUTPUT);
    pinMode(pinTemp, INPUT);
    pinMode(pinLight, INPUT);
    pinMode(pinPot, INPUT);
    
    // Initialize state
    enterState();
}

void loop() {
    Event event = checkEvents();
    
    if (event != NO_EVENT) {
        handleState(event);
    }
    
    // Update displays based on current state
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
    
    // Play music in background if in Christmas mode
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
    // Check potentiometer for tick events (only in MODE123)
    if (mainState == MODE123) {
        int potValue = readDiscretePotValue();
        if (potValue != currentPotDiscreteValue && currentPotDiscreteValue != -1) {
            playClickSound();
            
            if (potValue > currentPotDiscreteValue) {
                currentPotDiscreteValue = potValue;
                return TICK_UP;
            } else {
                currentPotDiscreteValue = potValue;
                return TICK_DOWN;
            }
        }
        currentPotDiscreteValue = potValue;
    }
    
    if (mainState == MODE123 && mode123State == LIGHT) {
        bool currentLightState = isLightBright();
        if (currentLightState != lastLightState) {
            lastLightState = currentLightState;
            if (currentLightState) {
                return LIGHT_ON;
            } else {
                return LIGHT_OFF;
            }
        }
    }
    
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
                default:
                    switch(mode123State) {
                        case TIME:
                            switch(event) {
                                case TICK_UP:
                                    mode123State = TEMP;
                                    enterState();
                                    break;
                                case TICK_DOWN:
                                    mode123State = LIGHT;
                                    enterState();
                                    break;
                                    
                            }
                            break;
                            
                        case TEMP:
                            switch(event) {
                                case TICK_UP:
                                    mode123State = LIGHT;
                                    enterState();
                                    break;
                                case TICK_DOWN:
                                    mode123State = TIME;
                                    enterState();
                                    break;
                            }
                            break;
                            
                        case LIGHT:
                            switch(event) {
                                case TICK_UP:
                                    mode123State = TIME;
                                    lcd.setRGB(255, 0, 255);
                                    enterState();
                                    return;
                                case TICK_DOWN:
                                    mode123State = TEMP;
                                    lcd.setRGB(255, 0, 255);
                                    enterState();
                                    return;
                                default:
                                    switch(lightState) {
                                        case BRIGHT:
                                            switch(event) {
                                                case LIGHT_ON:
                                                    lightState = DARK;
                                                    enterState();
                                                    break;
                                            }
                                            break;
                                            
                                        case DARK:
                                            switch(event) {
                                                case LIGHT_OFF:
                                                    lightState = BRIGHT;
                                                    enterState();
                                                    break;
                                            }
                                            break;
                                    }
                                    break;
                            }
                            break;
                    }
                    break;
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
                    switch(lightState) {
                        case BRIGHT:
                            lcd.setRGB(255, 255, 255); // Backlight ON 
                            lcd.clear();
                            lcd.setCursor(0, 0);
                            lcd.print("Merry Christmas");
                            break;
                            
                        case DARK:
                            lcd.setRGB(0, 0, 0); // Backlight OFF
                            lcd.clear();
                            lcd.setCursor(0, 0);
                            lcd.print("Happy New Year");
                            break;
                    }
                    break;
            }
            break;
            
        case CHRISTMAS:
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("25 : 12");
            playMusic = true;
            if (!musicPaused) {
                currentNote = 0;
            }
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

void playClickSound() {
    playTone(1000, 50); 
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

float readTemperature() {
    int val = analogRead(pinTemp);
    float resistance = (float)(1023 - val) * 10000 / val;
    float temperature = 1 / (log(resistance / 10000) / B + 1 / 298.15) - 273.15;
    return temperature;
}

int readDiscretePotValue() {
    int analogValue = analogRead(pinPot);
    return map(analogValue, 0, 1023, 0, 9);
}

bool isLightBright() {
    int lightValue = analogRead(pinLight);
    return lightValue >= lightThreshold;
}