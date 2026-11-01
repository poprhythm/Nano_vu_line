// Beat detection shared by the beat-reactive patterns
#pragma once

#include <Arduino.h>

// Beat detector for one channel: call every frame, returns true on the frame a beat is found.
bool beatDetected(uint8_t channel);

// Beat envelope for one channel: jumps to 255 on that channel's beat and decays over about half
// a second. hit is set on the frame a beat is found. Call once per frame per channel.
uint8_t beatSwell(uint8_t channel, bool &hit);
