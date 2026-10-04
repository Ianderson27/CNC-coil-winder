#include "winding.h"

#include <limits.h>

#include "../domain/conversions.h"
#include "../hardware/motion.h"
#include "../hardware/storage.h"
#include "../ui/input.h"

void windCoil(const CoilParam& params) {
    beepBuzzer();

    const float wireDia = params.wireDia;
    const long turns = static_cast<long>(params.turnNum);
    const float spacing = params.turnSpace;
    const long startPos = params.startPos;
    const long stopPos = params.stopPos;
    const long spindleSpeed = params.spindleSpeed;

    const float gantryStepPerSpindleStep =
        static_cast<float>(gantry_stepsPerMM) * (wireDia + spacing) / static_cast<float>(spindleSpeed);

    spindleStepper.setSpeed(spindleSpeed);
    gantryStepper.setSpeed(settings.gantryMaxSpeedValue);
    gantryStepper.setAcceleration(800);

    long lastSpindlePos = spindleStepper.currentPosition();
    float gantryAccumulator = 0.0f;
    bool movingRight = true;
    bool cancelled = false;

    const long travel = (stopPos > startPos) ? (stopPos - startPos) : 0;
    const long spindleTurns = turns * 2;

    gantryStepper.moveTo(startPos);
    while (gantryStepper.distanceToGo() != 0 && !cancelled) {
        gantryStepper.run();
    }

    spindleStepper.move(spindleTurns);
    while (!cancelled) {
        spindleStepper.run();
        if (spindleStepper.distanceToGo() == 0) {
            break;
        }

        long spindlePos = spindleStepper.currentPosition();
        long delta = spindlePos - lastSpindlePos;
        lastSpindlePos = spindlePos;

        gantryAccumulator += delta * gantryStepPerSpindleStep;

        while (abs(gantryAccumulator) >= 1.0f) {
            gantryStepper.move((gantryAccumulator > 0.0f) ? 1 : -1);
            gantryAccumulator += (gantryAccumulator > 0.0f) ? -1.0f : 1.0f;
        }
        gantryStepper.run();

        long gpos = gantryStepper.currentPosition();
        if (movingRight && gpos >= stopPos) {
            movingRight = false;
        }
        if (!movingRight && gpos <= startPos) {
            movingRight = true;
        }

        char key = keypad.getKey();
        if (key && key == 'S') {
            cancelled = true;
            break;
        }
    }

    spindleStepper.stop();
    gantryStepper.stop();

    if (cancelled) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print(F("Cancelled"));
        beepBuzzer(1000);
    } else {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print(F("Winding Done!"));
        alarmBuzzer();
    }

    delay(2000);
}

void start(MenuComponent* menu_component) {
    (void)menu_component;

    lcd.clear();
    boolean run = true;
    boolean valid = false;
    long coilLength = 0;

    const char* parentName = "";
    if (menu_component != nullptr) {
        // Menu pointer is optional for cleanup; this code keeps the logic in one place.
    }

    if (true) {
        valid = (CoilParameters.wireDia > 0 && CoilParameters.turnNum > 0 &&
                 CoilParameters.turnSpace >= 0 && CoilParameters.startPos >= 0 &&
                 CoilParameters.spindleSpeed > 0);
        coilLength = ((physicalParams.gantryStepsPerRev * physicalParams.gantryMicrosteps) /
                      physicalParams.gantryPitch_mm) *
                     CoilParameters.turnNum * (CoilParameters.wireDia + CoilParameters.turnSpace);
        CoilParameters.stopPos = coilLength + CoilParameters.startPos;
    }

    if (!valid) {
        displayText(F("Invalid Param"));
        delay(2000);
        return;
    }

    displayText(F("Wind coil"));
    if (!bool_input("Run", run) || !run) {
        return;
    }

    bool dryRun = false;
    displayText(F("Parameter Test"));
    if (bool_input("Dry Run", dryRun) && dryRun) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print(F("Start Position"));
        gantryStepper.moveTo(CoilParameters.startPos);
        while (gantryStepper.distanceToGo() != 0) {
            gantryStepper.run();
        }
        delay(1000);
        beepBuzzer(500);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print(F("End Position"));
        long endPos = CoilParameters.stopPos;
        gantryStepper.moveTo(endPos);
        while (gantryStepper.distanceToGo() != 0) {
            gantryStepper.run();
        }
        delay(1000);
        beepBuzzer();
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print(F("Dry Run Complete"));
        delay(1000);

        displayText(F("Start Winding?"));
        if (!bool_input("Start?", run) || !run) {
            return;
        }
    }

    bool save_config = false;
    bool_input("Save config", save_config);
    if (save_config) {
        unsigned short num_savedSettings = 0;
        readEEPROM(num_savedSettings, numSavedSettings_location);
        saveEEPROM(CoilParameters, savedSettings_location + CoilParameters_size * num_savedSettings);
        saveEEPROM(num_savedSettings + 1, numSavedSettings_location);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print(F("Config Saved!"));
        delay(1000);
    }

    lcd.clear();
    beepBuzzer();
    windCoil(CoilParameters);
}
