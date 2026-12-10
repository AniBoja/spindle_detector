#include <vector>

class SignalProcessor {
public:
    SignalProcessor(int samplingRate);
    void process(const std::vector <double>& eegWindow);
    std::vector<double> getSigmaSignal() const;
    std::vector<double> getSlowSignal() const;
private:
    int samplingRate;
    std::vector<double> sigmaSignal;
    std::vector<double> slowSignal;

    void filterSigma(const std::vector <double>& eegWindow);
    void filterSlow(const std::vector <double>& eegWindow);
};
