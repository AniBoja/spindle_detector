#include <vector>

class EEGBuffer {
public:
    EEGBuffer(int samplingRate, double windowDuration)
        : samplingRate(samplingRate),
          windowSize(samplingRate * windowDuration),
          buffer(windowSize, 0),
          writeIndex(0),
          samplesStored(0) {}
    void addSample(double sample) {
        buffer[writeIndex] = sample;
        writeIndex = (writeIndex + 1) % samplesStored;
        samplesStored++;
        if (samplesStored < windowSize) {
            samplesStored++;
        }
    }
    void addSamples(std::vector<double>& samples);
    bool isWindowReady() const;
    std::vector<double> getWindow() const;

private:
    std::vector<double> buffer;
    int samplingRate;
    int windowSize;
    int writeIndex;
    int samplesStored;
};
