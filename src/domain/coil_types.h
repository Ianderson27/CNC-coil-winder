#pragma once

#include <Arduino.h>

struct CoilParam {
    float wireDia;
    float turnNum;
    float turnSpace;
    long startPos;
    long stopPos;
    long spindleSpeed;

    CoilParam();
};

struct Settings {
    long spindleMaxSpeedValue;
    long gantryMaxSpeedValue;
    long accelSpeedValue;
    bool accelMode;
    bool buzzerEnabled;
    bool tensionSwitchEnabled;

    Settings();
};

struct PhysicalParameters {
    long gantryStepsPerRev;
    long gantryMicrosteps;
    long gantryPitch_mm;
    long spindleStepsPerRev;
    long spindleMicrosteps;
    float spindleGearRatio;
    long gantryLength;

    PhysicalParameters();
};

struct ParameterConfig {
    const __FlashStringHelper* title;
    const __FlashStringHelper* unit;
    float initialValue;
    long minValue;
    long maxValue;
    long stepSize;
    bool incrementMode;
    void (*onSave)(long value);
    void (*stepperRun)(long value);
    float (*toDisplay)(long value);
    long (*fromDisplay)(float value);
    float (*loopFunction)(long value);
};
