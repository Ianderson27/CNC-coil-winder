#pragma once

#include <Arduino.h>
#include <Keypad.h>

void eStop();
void beepBuzzer(int duration = 50, int freq = 2000);
void alarmBuzzer(int duration = 500, int freq = 2000);
void homeGantry();
void motorJog(KeypadEvent key);
