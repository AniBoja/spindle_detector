#pragma once

#include <vector>
#include <numeric>
#include <algorithm>
#include <fftw3.h>
#include <functional>
#include "SignalProcessor.hpp"

class FeatureExtractor {
public:
    explicit FeatureExtractor(const SignalProcessor& processor);

    double calculateSigmaPower() const;

    double calculateSlowPower() const;

    double calculateSpectralEntropy() const;

private:
    const SignalProcessor& processor;
};