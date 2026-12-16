#pragma once

#include "CircularBuffer.hpp"

class EEGBuffer {
public:
    EEGBuffer(int samplingRate, double windowDuration);

    int samplingRate;

    void addSample(double sample);

    void addSamples(const std::vector<double>& samples);

    bool isWindowReady() const;

    std::vector<double> getWindow() const;

private:

    std::size_t windowSize;

    CircularBuffer buffer;
};