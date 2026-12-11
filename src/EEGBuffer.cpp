#include "EEGBuffer.hpp"
#include <stdexcept>
#include <cmath>

EEGBuffer::EEGBuffer(int samplingRate, double windowDuration)
    : samplingRate(samplingRate),
      windowSize(0),
      buffer(
          samplingRate > 0 && windowDuration > 0.0
              ? static_cast<std::size_t>(
                    std::round(samplingRate * windowDuration)
                )
              : 1
      )
{
    if (samplingRate <= 0 || !std::isfinite(windowDuration) ||
        windowDuration <= 0.0) {
        throw std::invalid_argument("Invalid EEG buffer parameters.");
        }

    windowSize = buffer.getCapacity();
}

void EEGBuffer::addSample(double sample) {
    buffer.addSample(sample);
}

void EEGBuffer::addSamples(const std::vector<double>& samples) {
    buffer.addSamples(samples);
}

bool EEGBuffer::isWindowReady() const {
    return buffer.isFull();
}

std::vector<double> EEGBuffer::getWindow() const {
    return buffer.getWindow();
}