#pragma once

#include <Arduino.h>

void numeric_input(const __FlashStringHelper* header,
                   const __FlashStringHelper* paramName,
                   float& value);

bool bool_input(const char* paramName, bool& value);
void displayText(const __FlashStringHelper* text = nullptr);
void startText();
