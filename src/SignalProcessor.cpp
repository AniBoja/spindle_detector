#include <vector>
#include <cstddef>
#include <iir/Butterworth.h>

class SignalProcessor {
public:
    SignalProcessor(const int samplingRate, const double windowDuration)
        : samplingRate(samplingRate),
          windowSize(windowDuration * samplingRate) {
        sigmaFilter.setup(samplingRate, 13.5, 5.0);
        slowFilter.setup(samplingRate, 1.25, 1.5);
    }
    void process(const std::vector <double>& newSamples) {
        filterSigma(newSamples);
        filterSlow(newSamples);

        updateBuffer(sigmaBuffer, sigmaSignal);
        updateBuffer(slowBuffer, slowSignal);
    };

    bool isWindowReady() const {
        return sigmaBuffer.size() == windowSize && slowBuffer.size() == windowSize;
    }

    std::vector<double> getSigmaSignal() const {
        return sigmaSignal;
    }
    std::vector<double> getSlowSignal() const {
        return slowSignal;
    }

    std::vector<double> getSigmaWindow() const {
        return sigmaBuffer;
    }

    std::vector<double> getSlowWindow() const {
        return slowBuffer;
    }

private:
    int samplingRate;
    std::size_t windowSize;

    std::vector<double> sigmaSignal;
    std::vector<double> slowSignal;

    std::vector<double> sigmaBuffer;
    std::vector<double> slowBuffer;

    Iir::Butterworth::BandPass<4> sigmaFilter;
    Iir::Butterworth::BandPass<4> slowFilter;

    void updateBuffer(std::vector<double>& buffer, const std::vector<double>& newSamples) const {
        buffer.insert(buffer.end(), newSamples.begin(), newSamples.end());
        if (buffer.size() > windowSize) {
            const std::size_t dif = buffer.size() - windowSize;
            buffer.erase(buffer.begin(), buffer.begin() + dif);
        }
    }

    void filterSigma(const std::vector <double>& newSamples) {
        sigmaSignal.clear();
        for (const double sample: newSamples) {
            double filteredSample = sigmaFilter.filter(sample);
            sigmaSignal.push_back(filteredSample);
        }
    }
    void filterSlow(const std::vector <double>& newSamples) {
        slowSignal.clear();
        for (const double sample: newSamples) {
            double filteredSample = slowFilter.filter(sample);
            slowSignal.push_back(filteredSample);
        }
    }
};
