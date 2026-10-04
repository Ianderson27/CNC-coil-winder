#pragma once

#include <AccelStepper.h>
#include <Arduino.h>
#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <MenuSystem.h>

#include "../domain/coil_types.h"

extern const int spindleDir;
extern const int spindleStep;
extern const int gantryDir;
extern const int gantryStep;
extern const int buzzer;
extern const int tensionSwi;
extern const int eStopPin;
extern const int gantryLimMax;
extern const int gantryLimMin;
extern const int LCD_SDA;
extern const int LCD_SCL;

extern const byte ROWS;
extern const byte COLS;
extern char keys[ROWS][COLS];
extern const byte rowPins[ROWS];
extern const byte colPins[COLS];

extern Keypad keypad;
extern AccelStepper spindleStepper;
extern AccelStepper gantryStepper;
extern LiquidCrystal_I2C lcd;

extern bool spindle_jogActive;
extern bool gantry_jogActive;
extern volatile bool emergencyStopTriggered;

extern CoilParam CoilParameters;
extern Settings settings;
extern PhysicalParameters physicalParams;
extern int spindle_stepsPerRev;
extern int gantry_stepsPerMM;

extern const int CoilParameters_size;
extern const int settings_location;
extern const int numSavedSettings_location;
extern const int savedSettings_location;
