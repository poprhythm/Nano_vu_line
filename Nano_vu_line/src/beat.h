// Beat detection shared by the beat-reactive patterns
#pragma once

#include <Arduino.h>

// Beat detector for one channel: call every frame, returns true on the frame a beat is found.
bool beatDetected(uint8_t channel);

// Beat envelope: jumps to 255 on a beat in either channel and decays over about half a second.
// hit is set on the frame a beat is found.
uint8_t beatSwell(bool &hit);
