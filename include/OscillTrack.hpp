#pragma once

#include <cmath>

class OscillTrack {
public:
    OscillTrack(float f_hp, float fs, float fc, float g);

    void trk(float input, float &im);
    float highPass(float q);
    float loop(float sample);

private:
    // Configuration parameters
    float f_hp;         // Highpass DC removal corner freq (Hz)
    float fs;           // Sample frequency (Hz)
    float fc;           // OscillTrack centre frequency (Hz)
    float g;            // OscillTrack error update coefficient
    float w;            // Reference waves angular step size (rad)
    float hp;           // Offset removal coefficient

    // Oscillator tracking state
    float theta = 0.0f;
    float s = 0.0f;
    float c = 1.0f;
    float a = 0.0f;
    float b = 0.0f;
    float re = 0.0f;

    // High-pass filter state
    float x = 0.0f;
};