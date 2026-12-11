#include <vector>
#include <iir/Butterworth.h>

class SignalProcessor {
public:
    SignalProcessor(int samplingRate)
        : samplingRate(samplingRate) {
        sigmaFilter.setup(samplingRate, 13.5, 5.0);
        slowFilter.setup(samplingRate, 1.25, 1.5);
    }
    void process(const std::vector <double>& eegWindow);
    std::vector<double> getSigmaSignal() const;
    std::vector<double> getSlowSignal() const;


private:
    int samplingRate;
    std::vector<double> sigmaSignal;
    std::vector<double> slowSignal;

    Iir::Butterworth::BandPass<4> sigmaFilter;
    Iir::Butterworth::BandPass<4> slowFilter;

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
