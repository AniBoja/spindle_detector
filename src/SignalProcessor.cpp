#include <vector>
#include <iir/Butterworth.h>

class SignalProcessor {
public:
    SignalProcessor(int samplingRate, double windowDuration)
        : samplingRate(samplingRate),
          windowSize(windowDuration * samplingRate) {
        sigmaFilter.setup(samplingRate, 13.5, 5.0);
        slowFilter.setup(samplingRate, 1.25, 1.5);
    }
    void process(const std::vector <double>& newSamples) {
        filterSigma(newSamples);
        filterSigma(newSamples);

        updateBuffer(sigmaBuffer, sigmaSignal);
        updateBuffer(slowBuffer, slowSignal);
    };
    std::vector<double> getSigmaSignal() const;
    std::vector<double> getSlowSignal() const;


private:
    int samplingRate;
    int windowSize;

    std::vector<double> sigmaSignal;
    std::vector<double> slowSignal;

    std::vector<double> sigmaBuffer;
    std::vector<double> slowBuffer;

    Iir::Butterworth::BandPass<4> sigmaFilter;
    Iir::Butterworth::BandPass<4> slowFilter;

    void updateBuffer(std::vector<double>& buffer, const std::vector<double>& newSamples) {
        buffer.insert(buffer.end(), newSamples.begin(), newSamples.end());
        if (buffer.size() > windowSize) {
            int dif = buffer.size() - windowSize;
            buffer.erase(buffer.begin(), buffer.begin() + dif);
        }
    }

    void filterSigma(const std::vector <double>& eegWindow) {
        sigmaSignal.clear();
        for (double sample: eegWindow) {
            double filteredSample = sigmaFilter.filter(sample);
            sigmaSignal.push_back(filteredSample);
        }
    }
    void filterSlow(const std::vector <double>& eegWindow) {
        slowSignal.clear();
        for (double sample: eegWindow) {
            double filteredSample = slowFilter.filter(sample);
            slowSignal.push_back(filteredSample);
        }
    }
};
