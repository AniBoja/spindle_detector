#include "OscillTrack.hpp"

OscillTrack::OscillTrack(const float f_hp, const float fs, const float fc, const float g)
    : f_hp(f_hp),
      fs(fs),
      fc(fc),
      g(g / fs),
      w(M_2_PI * fc / fs),
      hp(M_2_PI * f_hp / fs)
{}

void OscillTrack::trk(const float input, float &im) {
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

float OscillTrack::highPass(float q) {
    float filtered = q - x;
    x += hp * s;

    return filtered;
}

float OscillTrack::loop(float sample) {
    float im;

    float offsetRemoved = highPass(sample);
    trk(offsetRemoved,  im);

    return atan2(im, re);
}