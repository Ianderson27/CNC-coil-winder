#include "input.h"

#include "../config/board.h"
#include "../hardware/motion.h"

void numeric_input(const __FlashStringHelper* header,
                   const __FlashStringHelper* paramName,
                   float& value) {
    char input[12] = {0};
    byte length = 0;
    bool hasDecimal = false;

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(header);
    lcd.setCursor(0, 1);
    lcd.print(paramName);
    lcd.print(F(": "));
    lcd.print(value, 2);
    lcd.setCursor(0, 3);
    lcd.print(F("ESC:Cancel ENT:OK"));
    lcd.setCursor(0, 2);

    while (true) {
        char key = keypad.getKey();
        if (key) {
            beepBuzzer();

            if (key >= '0' && key <= '9') {
                if (length < 11) {
                    input[length++] = key;
                    input[length] = '\0';
                }
            } else if (key == '.' && !hasDecimal) {
                if (length < 11) {
                    input[length++] = '.';
                    input[length] = '\0';
                    hasDecimal = true;
                }
            } else if (key == 'C') {
                length = 0;
                hasDecimal = false;
                input[0] = '\0';
            } else if (key == 'E') {
                if (length > 0) {
                    value = atof(input);
                    break;
                }
            } else if (key == 'S') {
                length = 0;
                input[0] = '\0';
                break;
            }

            lcd.setCursor(0, 2);
            lcd.print("                    ");
            lcd.setCursor(0, 2);
            lcd.print(input);
        }
    }
}

bool bool_input(const char* paramName, bool& value) {
    bool selected = value;
    bool confirmed = false;
    bool cancelled = false;

    while (!confirmed && !cancelled) {
        lcd.setCursor(0, 1);
        lcd.print(paramName);
        lcd.print(F(": "));
        lcd.setCursor(0, 2);

        if (selected) {
            lcd.print(F("> Yes  No "));
        } else {
            lcd.print(F(" Yes > No "));
        }

        char key = keypad.getKey();
        if (key) {
            beepBuzzer();
            if (key == '<' || key == '>') {
                selected = !selected;
            } else if (key == 'E') {
                confirmed = true;
            } else if (key == 'C') {
                cancelled = true;
            }
        }
        delay(100);
    }

    if (confirmed) {
        value = selected;
        return true;
    }
    return false;
}

void displayText(const __FlashStringHelper* text) {
    lcd.clear();
    lcd.setCursor(0, 0);
    if (text) {
        lcd.print(text);
    } else {
        lcd.print(F("Setting Saved"));
    }
}

void startText() {
    lcd.clear();
    lcd.print(F("     Automated"));
    lcd.setCursor(0, 1);
    lcd.print(F("    Coil Winder"));
    lcd.setCursor(0, 2);
    lcd.print(F("    Version 1.0"));
    lcd.setCursor(0, 3);
    lcd.print(F(" Designed by IsaacA"));
    delay(5000);
}
