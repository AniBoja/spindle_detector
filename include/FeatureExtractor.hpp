#pragma once

#include <vector>
#include "SignalProcessor.hpp"

class FeatureExtractor {
public:
    explicit FeatureExtractor(const SignalProcessor& processor);

    double calculateSigmaPower() const;

private:
    const SignalProcessor& processor;
};