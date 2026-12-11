#pragma once

#include <vector>
#include <cstddef>
#include <stdexcept>
#include <cmath>

#include <iir/Butterworth.h>
#include "CircularBuffer.hpp"

class SignalProcessor {
public:
    SignalProcessor(int samplingRate, double windowDuration);

    void process(const std::vector<double>& newSamples);

    bool isWindowReady() const;

    // Latest filtered blocks
    std::vector<double> getSigmaSignal() const;
    std::vector<double> getSlowSignal() const;

    // Complete rolling windows
    std::vector<double> getSigmaWindow() const;
    std::vector<double> getSlowWindow() const;

private:
    int samplingRate;
    std::size_t windowSize;

    std::vector<double> sigmaSignal;
    std::vector<double> slowSignal;

    CircularBuffer sigmaBuffer;
    CircularBuffer slowBuffer;

    Iir::Butterworth::BandPass<4> sigmaFilter;
    Iir::Butterworth::BandPass<4> slowFilter;

    void filterSigma(const std::vector<double>& newSamples);
    void filterSlow(const std::vector<double>& newSamples);
};