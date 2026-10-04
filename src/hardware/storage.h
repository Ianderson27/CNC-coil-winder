#pragma once

#include <Arduino.h>
#include <EEPROM.h>

template<typename T>
void saveEEPROM(const T& value, int address) {
    EEPROM.put(address, value);
}

template<typename T>
void readEEPROM(T& value, int address) {
    EEPROM.get(address, value);
}
