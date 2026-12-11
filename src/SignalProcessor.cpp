#include "SignalProcessor.hpp"

SignalProcessor::SignalProcessor(int samplingRate, double windowDuration)
    : samplingRate(samplingRate),
      windowSize(
          samplingRate > 0 && std::isfinite(windowDuration) &&
          windowDuration > 0.0
              ? static_cast<std::size_t>(
                    std::round(samplingRate * windowDuration)
                )
              : 1
      ),
      sigmaBuffer(windowSize),
      slowBuffer(windowSize)
{
    if (samplingRate <= 32 ||
        !std::isfinite(windowDuration) ||
        windowDuration <= 0.0 ||
        windowSize == 0) {
        throw std::invalid_argument("Invalid SignalProcessor parameters.");
        }

    sigmaFilter.setup(samplingRate, 13.5, 5.0);
    slowFilter.setup(samplingRate, 1.25, 1.5);
}

void SignalProcessor::process(const std::vector<double>& newSamples) {
    filterSigma(newSamples);
    filterSlow(newSamples);

    sigmaBuffer.addSamples(sigmaSignal);
    slowBuffer.addSamples(slowSignal);
}

void SignalProcessor::filterSigma(const std::vector<double>& newSamples) {
    sigmaSignal.clear();

    for (const double sample : newSamples) {
        sigmaSignal.push_back(sigmaFilter.filter(sample));
    }
}

void SignalProcessor::filterSlow(const std::vector<double>& newSamples) {
    slowSignal.clear();

    for (const double sample : newSamples) {
        slowSignal.push_back(slowFilter.filter(sample));
    }
}

bool SignalProcessor::isWindowReady() const {
    return sigmaBuffer.isFull() && slowBuffer.isFull();
}

std::vector<double> SignalProcessor::getSigmaSignal() const {
    return sigmaSignal;
}

std::vector<double> SignalProcessor::getSlowSignal() const {
    return slowSignal;
}

std::vector<double> SignalProcessor::getSigmaWindow() const {
    return sigmaBuffer.getWindow();
}

std::vector<double> SignalProcessor::getSlowWindow() const {
    return slowBuffer.getWindow();
}