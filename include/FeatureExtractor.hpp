#pragma once

#include <vector>
#include <numeric>
#include <algorithm>
#include <fftw3.h>
#include <functional>
#include <cmath>
#include "EEGBuffer.hpp"

class FeatureExtractor {
public:
    explicit FeatureExtractor(const EEGBuffer& eegBuffer);

    std::vector<double> calculatePSD() const;

    std::vector<double> computeFeatures();



private:
    const EEGBuffer& eegBuffer;

    double calculateSpectralEntropy(const std::vector<double>& psd) const;

    double inVsOutPower(const std::vector<double>& psd) const;
};