#include "conversions.h"

#include "../config/board.h"

float stepsToCM(long steps) {
    return (steps / (static_cast<float>(gantry_stepsPerMM) * 10.0f));
}

long cmToSteps(float cm) {
    return static_cast<long>(cm * 10.0f * gantry_stepsPerMM);
}

float stepsToCM_offset(long steps) {
    return ((steps - CoilParameters.startPos) / (gantry_stepsPerMM * 10.0f));
}

long cmToSteps_offset(float cm) {
    return CoilParameters.startPos + static_cast<long>(cm * 10.0f * gantry_stepsPerMM);
}

float stepsToRPM(long steps) {
    return ((steps * 60.0f) / spindle_stepsPerRev);
}

long rpmToSteps(float rpm) {
    return static_cast<long>((rpm / 60.0f) * spindle_stepsPerRev);
}
