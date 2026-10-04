#include "motion.h"

#include "../config/board.h"
#include "../ui/input.h"

void eStop() {
    emergencyStopTriggered = true;
}

void beepBuzzer(int duration, int freq) {
    if (settings.buzzerEnabled) {
        tone(buzzer, freq, duration);
        delay(duration);
        noTone(buzzer);
    }
}

void alarmBuzzer(int duration, int freq) {
    if (settings.buzzerEnabled) {
        for (int i = 0; i < 3; ++i) {
            tone(buzzer, freq, duration / 3);
            delay(duration / 3);
            noTone(buzzer);
            delay(duration / 3);
        }
    }
}

void homeGantry() {
    lcd.setCursor(0, 0);
    displayText(F("Homing Gantry..."));
    lcd.setCursor(0, 3);
    displayText(F("ESC to cancel"));

    gantryStepper.setCurrentPosition(gantryStepper.currentPosition());
    gantryStepper.setSpeed(settings.gantryMaxSpeedValue);
    gantryStepper.setAcceleration(300);
    gantryStepper.move(-LONG_MAX);

    while (digitalRead(gantryLimMin) == HIGH) {
        gantryStepper.run();
        char key = keypad.getKey();
        if (key && key == 'S') {
            displayText(F("Cancelled"));
            delay(1000);
            return;
        }
    }

    gantryStepper.stop();
    gantryStepper.setCurrentPosition(0);
    lcd.setCursor(0, 1);
    lcd.print(F("Homed!"));
    delay(1000);
}

void motorJog(KeypadEvent key) {
    if (!spindle_jogActive && !gantry_jogActive) {
        return;
    }

    KeyState state = keypad.getState();
    bool minTriggered = (digitalRead(gantryLimMin) == LOW);
    bool maxTriggered = (digitalRead(gantryLimMax) == LOW);
    long maxLongVal = LONG_MAX;

    if (state == PRESSED) {
        if (key == '<' && !minTriggered && gantry_jogActive) {
            gantryStepper.move(-maxLongVal);
        } else if (key == '>' && !maxTriggered && gantry_jogActive) {
            gantryStepper.move(maxLongVal);
        } else if (key == 'U' && spindle_jogActive) {
            spindleStepper.move(-maxLongVal);
        } else if (key == 'D' && spindle_jogActive) {
            spindleStepper.move(maxLongVal);
        }
    } else if (state == RELEASED) {
        if ((key == '<' || key == '>') && gantry_jogActive) {
            gantryStepper.setCurrentPosition(gantryStepper.currentPosition());
            gantryStepper.stop();
        }
        if ((key == 'U' || key == 'D') && spindle_jogActive) {
            spindleStepper.setCurrentPosition(spindleStepper.currentPosition());
            spindleStepper.stop();
        }
    }
}
