#include <Arduino.h>
#include <AccelStepper.h>
#include <EEPROM.h>
#include <Keypad.h>
#include <LiquidCrystal_I2C.h>

#include "config/board.h"
#include "domain/coil_types.h"
#include "domain/conversions.h"
#include "features/winding.h"
#include "hardware/motion.h"
#include "hardware/storage.h"
#include "ui/input.h"

CoilParam::CoilParam()
    : wireDia(-1),
      turnNum(-1),
      turnSpace(-1),
      startPos(-1),
      stopPos(-1),
      spindleSpeed(-1) {}

Settings::Settings()
    : spindleMaxSpeedValue(4000),
      gantryMaxSpeedValue(4000),
      accelSpeedValue(0),
      accelMode(false),
      buzzerEnabled(true),
      tensionSwitchEnabled(false) {}

PhysicalParameters::PhysicalParameters()
    : gantryStepsPerRev(200),
      gantryMicrosteps(4),
      gantryPitch_mm(2),
      spindleStepsPerRev(200),
      spindleMicrosteps(2),
      spindleGearRatio(1.66667f),
      gantryLength(100000) {}

const int spindleDir = 1;
const int spindleStep = 10;
const int gantryDir = 0;
const int gantryStep = 9;
const int buzzer = 13;
const int tensionSwi = A1;
const int eStopPin = 2;
const int gantryLimMax = A3;
const int gantryLimMin = A2;
const int LCD_SDA = A4;
const int LCD_SCL = A5;

const byte ROWS = 5;
const byte COLS = 4;
char keys[ROWS][COLS] = {
    {'T', 'P', '.', 'C'},
    {'1', '2', '3', 'U'},
    {'4', '5', '6', 'D'},
    {'7', '8', '9', 'S'},
    {'<', '0', '>', 'E'}
};
const byte rowPins[ROWS] = {A0, 12, 11, 8, 7};
const byte colPins[COLS] = {3, 4, 5, 6};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);
AccelStepper spindleStepper(1, spindleStep, spindleDir);
AccelStepper gantryStepper(1, gantryStep, gantryDir);
LiquidCrystal_I2C lcd(0x27, 20, 4);

bool spindle_jogActive = false;
bool gantry_jogActive = false;
volatile bool emergencyStopTriggered = false;

CoilParam CoilParameters;
Settings settings;
PhysicalParameters physicalParams;

int spindle_stepsPerRev = 0;
int gantry_stepsPerMM = 0;

const int CoilParameters_size = sizeof(CoilParameters);
const int settings_location = sizeof(physicalParams.gantryLength);
const int numSavedSettings_location = settings_location + sizeof(settings);
const int savedSettings_location = numSavedSettings_location + 2;

void settingRecal() {
    readEEPROM(physicalParams.gantryLength, 0);
    readEEPROM(settings, 1);
    spindle_stepsPerRev = physicalParams.spindleStepsPerRev * physicalParams.spindleMicrosteps * static_cast<int>(physicalParams.spindleGearRatio);
    gantry_stepsPerMM = (physicalParams.gantryStepsPerRev * physicalParams.gantryMicrosteps) / physicalParams.gantryPitch_mm;
}

void setup() {
    attachInterrupt(digitalPinToInterrupt(eStopPin), eStop, RISING);
    beepBuzzer();

    lcd.init();
    lcd.backlight();

    pinMode(spindleDir, OUTPUT);
    pinMode(spindleStep, OUTPUT);
    pinMode(gantryDir, OUTPUT);
    pinMode(gantryStep, OUTPUT);
    pinMode(buzzer, OUTPUT);
    pinMode(tensionSwi, INPUT_PULLUP);
    pinMode(eStopPin, INPUT);
    pinMode(gantryLimMax, INPUT_PULLUP);
    pinMode(gantryLimMin, INPUT_PULLUP);
    pinMode(LCD_SDA, OUTPUT);
    pinMode(LCD_SCL, OUTPUT);

    settingRecal();
    spindleStepper.setMaxSpeed(settings.spindleMaxSpeedValue);
    gantryStepper.setMaxSpeed(settings.gantryMaxSpeedValue);

    startText();
    keypad.addEventListener(motorJog);
}

void loop() {
    if (emergencyStopTriggered) {
        int eStopState = LOW;
        spindleStepper.stop();
        gantryStepper.stop();
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Emergency Stop!");
        lcd.setCursor(0, 3);
        lcd.print("ESC to reset");
        alarmBuzzer(1000);

        while (keypad.getKey() != 'S' || eStopState == HIGH) {
            delay(100);
            eStopState = digitalRead(2);
        }

        emergencyStopTriggered = false;
        beepBuzzer(500);
    }

    char key = keypad.getKey();
    if (key) {
        beepBuzzer();
        switch (key) {
            case 'T':
                start(nullptr);
                break;
            case 'S':
                homeGantry();
                break;
            default:
                break;
        }
    }
}
