/*
   Project: LED Memory Game
   Description: An Arduino-based memory game where players repeat a sequence of LED lights and tones.
   Author: Roshan Rishantha
   Date: August 10, 2025
   Hardware: Arduino Uno, 20x4 I2C LCD, 5 LEDs, 5 buttons, 5 buzzers, joystick (analog inputs A0, A1)
   Libraries: Wire.h, LiquidCrystal_I2C.h, EEPROM.h
*/


#include <Wire.h> // This library is used for I2C communication.
#include <LiquidCrystal_I2C.h> // This is library is specifically for I2C LCD Display
#include <EEPROM.h> // The EEPROM Library allows you to read and write data to the EEPROM of the Arduino

// LCD Initializtion
LiquidCrystal_I2C lcd(0x27, 20, 4);

//Tone Frequencies
#define NOTE_A3  220
#define NOTE_C4  262
#define NOTE_E4  330
#define NOTE_F4  349
#define NOTE_G4  392
#define NOTE_A4  440
#define NOTE_B4  494

// ---------------------Pin Configurations----------------------------
const uint8_t ledPins[] = {0, 1, 2, 3, 4};
const uint8_t buttonPins[] = {8, 9, 10, 11, 12};
const uint8_t buzzerPins[] = {18, 17, 16, 15, 14};

// ---------------------Navigation Timing-----------------------------
unsigned long lastNavTime = 0;
const unsigned long navDelay = 250;

// ---------------------Joystick Configurations-----------------------

const int joyX = A1; // Joystick X-axis
const int joyY = A0; // Joystick Y-axis

int joyYPos = 0; // Current X-axis reading
int joyXPos = 0; // Current Y-axis reading

// ---------------------Game Audio Sequences-------------------------
const int gameIntroTones[] = { NOTE_A3, NOTE_C4, NOTE_E4, NOTE_A4 };
const int gameOverTones[] = { NOTE_B4, NOTE_A4, NOTE_G4, NOTE_F4, NOTE_E4};

// ---------------------Menu state Handling-------------------------
enum MenuState { MAIN, SETTINGS, HIGH_SCORE, MODES, PLAYING };
MenuState menuState = MAIN;

int mainX = 0; // Main Menu selection index
int settingX = 1; // Settings menu selection index
int modesX = 0; // Modes menu selection index

// ---------------------Game Settings-------------------------
bool isMuted = false;
int currentScore;
int newScore = 0;

#define MAX_GAME_LENGTH 100 // Max sequence length
uint8_t gameSequence[MAX_GAME_LENGTH] = {0}; // Stores LED sequence
uint8_t gameIndex = 0; // Current sequence index
int ledSize = 3; // Number of LED used in the game (Easy Mode)
int gameSpeed = 500; // Delay speed between lights (Easy Mode)

// Difficulty levels
enum GameModes { EASY, MEDIUM, HARD};
GameModes currentMode = EASY;

// --------------------------EEPROM functions--------------
void writeScore(int score) {
  EEPROM.update(0, score); // Save score
}

int readScore() {
  return EEPROM.read(0); // Read score
}

void resetScore() {
  EEPROM.update(0, 0); // Reset score
  currentScore = 0;
}

// -----------------------------Utility functions--------------

void playSound() {
  if (!isMuted) {
    tone(buzzerPins[0], 200);
    delay(250);
    noTone(buzzerPins[0]);
  }
}

// Print centered text on the LCD
void textCentered(String text, int row) {
  int col = (20 - text.length()) / 2;
  lcd.setCursor(col, row);
  lcd.print(text);
}

// Intro animation
void gameIntro() {
  lcd.clear();
  for (byte i = 0; i < 18; i++) {
    lcd.clear();
    lcd.setCursor(i, 0);
    lcd.print(">>");
    lcd.setCursor(18 - i, 3);
    lcd.print("<<");
    textCentered("Remember", 1);
    textCentered("Me", 2);
    delay(100);
  }
  for (byte i = 0; i < 4; i++) {
    tone(buzzerPins[i], gameIntroTones[i], 500);
    delay(500);
    noTone(buzzerPins[i]);
  }

}

//-----------------------Menu functions----------------
void mainMenu() {
  lcd.clear();
  for (int i = 0; i < 4; i++) {
    lcd.setCursor(4, i);
    switch (i) {
      case 0: lcd.print("Start Game"); break;
      case 1: lcd.print("Difficulties"); break;
      case 2: lcd.print("High Score"); break;
      case 3: lcd.print("Settings"); break;
    }
  }
  lcd.setCursor(1, mainX);
  lcd.print(">>");
}

void highScore() {
  lcd.clear();
  textCentered("High Score", 1);
  lcd.setCursor(9, 2);
  lcd.print(currentScore);
  delay(1000);
  menuState = MAIN;
  mainMenu();
}

void settingsMenu() {
  lcd.clear();
  lcd.setCursor(4, 1);
  lcd.print("Reset Score");
  lcd.setCursor(4, 2);
  lcd.print("Mute");
  lcd.setCursor(4, 3);
  lcd.print("Back");
  lcd.setCursor(2, settingX);
  lcd.print(">>");
}

void gameModes() {
  lcd.clear();
  lcd.setCursor(4, 0);
  lcd.print("Easy");
  lcd.setCursor(4, 1);
  lcd.print("Medium");
  lcd.setCursor(4, 2);
  lcd.print("Hard");
  lcd.setCursor(4, 3);
  lcd.print("Back");
  lcd.setCursor(0, modesX);
  lcd.print(">>");;
}

//------------------Menu Navigation Handlers----------------------
void handleMainNavigation() {

  if (millis() - lastNavTime < navDelay) return;
  menuState = MAIN;

  if (joyYPos < 400) {

    mainX++;
    if (!isMuted) playSound();
    if (mainX > 3) mainX = 0;
    mainMenu();
    lastNavTime = millis();

  } else if (joyYPos > 600) {

    mainX--;
    if (!isMuted) playSound();
    if (mainX < 0) mainX = 3;
    mainMenu();
    lastNavTime = millis();

  }

  if (joyXPos < 400) {
    switch (mainX) {
      case 0:
        menuState = PLAYING;
        currentScore = 0;
        gameIndex = 0;
        break;

      case 1:
        menuState = MODES;
        gameModes();
        break;

      case 2:
        menuState = HIGH_SCORE;
        highScore();
        break;

      case 3:
        menuState = SETTINGS;
        settingsMenu();
        break;
    }
    lastNavTime = millis();
  }
}

void handleSettingNavigation() {

  if (millis() - lastNavTime < navDelay) return;

  if (joyYPos < 400) {

    settingX++;
    if (!isMuted) playSound();
    if (settingX > 3) settingX = 1;
    settingsMenu();
    lastNavTime = millis();

  } else if (joyYPos > 600) {

    settingX--;
    if (!isMuted) playSound();
    if (settingX < 1) settingX = 3;
    settingsMenu();
    lastNavTime = millis();

  }

  if (joyXPos < 400) {
    switch (settingX) {
      case 1:
        resetScore();
        lcd.clear();
        textCentered("Score reset!", 2);
        delay(1000);
        settingsMenu();
        break;

      case 2:
        if (isMuted == false) {
          isMuted = true;
          lcd.clear();
          textCentered("Muted", 2);
          delay(500);
          settingsMenu();
        } else {
          isMuted = false;
          lcd.clear();
          textCentered("Unmuted", 2);
          delay(500);
          settingsMenu();
        }
        break;

      case 3:
        menuState = MAIN;
        mainMenu();
        break;
    }
    lastNavTime = millis();
  }
}

void handleGameModes() {

  if (millis() - lastNavTime < navDelay) return;

  if (joyYPos < 400) {

    modesX++;
    if (!isMuted) playSound();
    if (modesX > 3) modesX = 0;
    gameModes();
    lastNavTime = millis();

  } else if (joyYPos > 600) {

    modesX--;
    if (!isMuted) playSound();
    if (modesX < 0) modesX = 3;
    gameModes();
    lastNavTime = millis();

  }

  if (joyXPos < 400) {
    switch (modesX) {
      case 0:
        lcd.clear();
        currentMode = EASY;
        ledSize = 3;
        gameSpeed = 500;
        textCentered("Updated", 2);
        delay(1000);
        gameModes();
        break;

      case 1:
        lcd.clear();
        currentMode = MEDIUM;
        ledSize = 5;
        gameSpeed = 100;
        textCentered("Updated", 2);
        delay(1000);
        gameModes();
        break;

      case 2:
        lcd.clear();
        currentMode = HARD;
        ledSize = 5;
        gameSpeed = 20;
        textCentered("Updated", 2);
        delay(1000);
        gameModes();
        break;

      case 3:
        menuState = MAIN;
        mainMenu();
        break;
    }
    lastNavTime = millis();
  }
}

//-------------------------------------- Game Logic------------------------

// Turn on LED and buzzer for specific LED index
void lightLedAndPlayTone(byte ledIndex) {
  digitalWrite(ledPins[ledIndex], HIGH);
  if (!isMuted) tone(buzzerPins[ledIndex], gameIntroTones[ledIndex]);
  delay(gameSpeed);
  digitalWrite(ledPins[ledIndex], LOW);
  noTone(buzzerPins[ledIndex]);
  delay(gameSpeed);
}

// Play the current sequence
void playSequence() {
  lcd.clear();
  textCentered("Playing..", 1);
  delay(2000);
  for (int i = 0; i < gameIndex; i++) {
    byte currentLed = gameSequence[i];
    lightLedAndPlayTone(currentLed);
  }
  lcd.clear();
  textCentered("Repeat...", 2);
  lcd.setCursor(2, 0);
  lcd.print("L:" + String(gameIndex));
  delay(gameSpeed);
}

// Wait for a button press and return button index
byte readButtons() {
  while (true) {
    for (byte i = 0; i < 5; i++) {
      byte buttonPin = buttonPins[i];
      if (digitalRead(buttonPin) == LOW) {
        delay(50); // Debounce delay
        if (digitalRead(buttonPin) == LOW) { // Confirm button press
          return i;
        }
      }
    }
    delay(1);
  }
}

// Verify user's inout matches the sequence
bool checkUserSequence() {
  for (int i = 0; i < gameIndex; i++) {
    byte expectedButton = gameSequence[i];
    byte actualButton = readButtons();
    lightLedAndPlayTone(actualButton);
    if (expectedButton != actualButton) {
      return false;
    }
  }
  return true;
}

// Main game algorithm
void gameAlgo() {

  gameSequence[gameIndex] = random(0, ledSize);
  gameIndex++;
  if (gameIndex >= MAX_GAME_LENGTH) {
    gameIndex = MAX_GAME_LENGTH - 1;

  }

  playSequence();
  if (!checkUserSequence()) {
    lcd.clear();
    textCentered("Game Over!", 1);
    for (uint8_t i = 0; i < 5; i++) {
      tone(buzzerPins[i], gameOverTones[i], 250);
      delay(200);
      noTone(buzzerPins[i]);
    }
    delay(1000);
    menuState = MAIN;
    mainMenu();
  } else {
    // Success: Award fixed points per round based on mode
    switch (currentMode) {
      case EASY:
        newScore = 1;
        break;
      case MEDIUM:
        newScore = 3;
        break;
      case HARD:
        newScore = 5;
        break;
    }
    currentScore += newScore; // Accumulate to total
    writeScore(currentScore); // Save to EEPROM
    lcd.clear();
    textCentered("Good! Score: " + String(currentScore), 1);
    delay(1000);
  }
}

//-----------------------Update function--------------------------------
void Update() {
  switch (menuState) {
    case MAIN:
      handleMainNavigation();
      break;

    case PLAYING:
      gameAlgo();
      break;

    case MODES:
      handleGameModes();
      break;

    case HIGH_SCORE:
      highScore();
      break;

    case SETTINGS:
      handleSettingNavigation();
      break;
  }
}

//-------------------------Setup & Loop----------------------------
void setup() {
  // LCD Initialize
  lcd.init();
  lcd.backlight();

  // LED, Button and Buzzer pins Initialize
  for (byte i = 0; i < 5; i++) {
    pinMode(ledPins[i], OUTPUT);
    pinMode(buttonPins[i], INPUT_PULLUP);
    pinMode(buzzerPins[i], OUTPUT);
  }

  writeScore(currentScore);
  currentScore = readScore();

  gameIntro();
  mainMenu();
}

void loop() {

  joyXPos = analogRead(joyX);
  joyYPos = analogRead(joyY);

  Update();

}