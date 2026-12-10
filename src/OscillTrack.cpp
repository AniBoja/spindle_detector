#include <math.h>
const float f_hp = 5;               // Highpass DC removal corner freq (Hz)
const float fs = 2000;              // Sample frequency (Hz)
const float fc = 35;                // OscillTrack centre frequency (Hz)
const float g = 125 / fs;           // OscillTrack error update coefficient


const float w = M_2_PI * fc / fs;       // Reference waves angular step size (rad)
const float hp = M_2_PI * f_hp / fs;    // Offset removal coefficient

void trk(float input, float &re, float &im) {
    /*  Implementation of OscillTrack. Calculates a complex estimate of the
    input signal corresponding to the *next* sample when called for each
    input sample.

    Preconditions
      input: analogue sample
         re: real estimate from previous call (0 on first call)
          g: (global const) error update coefficient (sets passband width)
          w: (global const) reference waves angular step size in radians
    Postconditions
         re: real estimate corresponding to the next analogue sample
         im: imaginary estimate corresponding to the next analogue sample
    State information is retained in local static variables.
    */
    static float theta = 0;             // reference angle
    static float s = 0, c = 1;          // reference sine and cosine waves
    static float a = 0, b = 0;

    float e = (input - re) * g;
    a += s * e;
    b += c * e;

    theta += w;
    if (theta >= M_PI) theta -= M_2_PI;
    s = sin(theta);
    c = cos(theta);

    re = a * s + b * c;
    im = b * s - a * c;
}

float highPass(float q) {
    /*  DC offset removal high-pass filter. Calculates filtered signal when
        called for each input sample.

        Preconditions
              q: analogue input sample
             hp: (global const) Sets filter corner freq hp = TWO_PI*f_hp/fs
                                where f_hp is the corner freq
                                and fs is the sample rate.
        Postconditions
             Returns filtered signal sample corresponding to the current sample.
        State information is retained in local static variables.
    */
    static float x = 0;
    float s = q - x;
    x = x + hp * s;
    return s;
}

void loop() {
    static float re = 0;
    float offsetRemoved, im, ph;
    offsetRemoved = highPass(sample);
    trk(offsetRemoved, re, im);
    ph = atan2(im, re);
}

