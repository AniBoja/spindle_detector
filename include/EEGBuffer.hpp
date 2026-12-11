#pragma once

#include "CircularBuffer.hpp"

class EEGBuffer {
public:
    EEGBuffer(int samplingRate, double windowDuration);

    void addSample(double sample);

    void addSamples(const std::vector<double>& samples);

    bool isWindowReady() const;

    std::vector<double> getWindow() const;

private:
    int samplingRate;
    std::size_t windowSize;

    CircularBuffer buffer;
};