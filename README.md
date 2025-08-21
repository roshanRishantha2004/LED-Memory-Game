🎮 LED Memory Game

An Arduino-based memory game where players test their memory by repeating sequences of LED flashes and tones. The game gradually increases in difficulty, challenges the player to remember longer sequences, and keeps track of high scores using EEPROM.

🚀 Features

LCD Menu System (20x4 I2C Display)

Navigate menus with a joystick (analog inputs A0, A1).

Options include Start Game, Difficulties, High Score, and Settings.

Multiple Game Modes

Easy: 3 LEDs, slower speed (500ms).

Medium: 5 LEDs, faster speed (100ms).

Hard: 5 LEDs, very fast speed (20ms).

Gameplay Mechanics

Game generates a random LED + buzzer sequence.

Player must repeat the sequence correctly using buttons.

If correct → sequence grows longer, score increases.

If wrong → game ends with a “Game Over” animation and sound.

Scoring & Persistence

Points awarded depending on difficulty (Easy = +1, Medium = +3, Hard = +5).

High Score saved in EEPROM (persists after reset).

Option to reset scores from settings menu.

Audio Feedback

Intro music, button press sounds, success tones, and game over sounds.

Option to Mute/Unmute in settings.

Animations & UI

Startup animation with moving text and tones.

Centered text printing on LCD for polished look.

LED + Buzzer synced feedback for each input.

🛠️ Hardware Requirements

Arduino Mega (or compatible board)

20x4 I2C LCD Display

5 LEDs (game sequence indicators)

5 Push Buttons (player inputs)

5 Buzzers (audio tones)

Joystick module (analog X = A1, Y = A0)

Resistors (220Ω for LEDs, pull-down resistors if needed)

Breadboard + jumper wires

📂 File Overview

main.ino → Core game logic, menu navigation, EEPROM scoring system.

EEPROM → Stores and retrieves high score.

LCD Functions → Display menus, centered text, animations.

Game Logic → Sequence generation, user input validation, scoring system.

🎯 How to Play

Power up the Arduino → game plays intro animation & sound.

Navigate menus with joystick:

Start Game → begin memory challenge.

Difficulties → select Easy/Medium/Hard.

High Score → view saved score.

Settings → reset score or mute/unmute sounds.

When playing:

Watch the LED + buzzer sequence.

Repeat the sequence by pressing the correct buttons.

Game continues until a mistake is made.

Game Over → score saved to EEPROM, return to main menu.

🔧 Future Improvements

Add multiplayer mode (head-to-head challenges).

Save multiple high scores instead of one.

Introduce timed mode where players must respond quickly.

Add RGB LEDs for color-based sequences.
