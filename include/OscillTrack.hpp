#pragma once

#include <math.h>

class OscillTrack {
public:
    OscillTrack(float f_hp, float fs, float fc, float g);
    void loop(float sample);
private:
    const float f_hp;        // Highpass DC removal corner freq (Hz)
    const float fs;          // Sample frequency (Hz)
    const float fc;          // OscillTrack centre frequency (Hz)
    const float g;           // OscillTrack error update coefficient


    const float w;          // Reference waves angular step size (rad)
    const float hp;         // Offset removal coefficient

    void trk(float input, float &re, float &im);
    float highPass(float q);
};