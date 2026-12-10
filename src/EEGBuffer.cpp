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

    void addSamples(std::vector<double>& samples) {
        for (double sample: samples) {
            addSample(sample);
        }
    }
    bool isWindowReady() const {
        if (samplesStored == windowSize) return true;
        return false;
    }
    std::vector<double> getWindow() const {
        if (!isWindowReady()) return std::vector<double>();
        int index = writeIndex;
        std::vector<double> window;
        for (int i = 0; i < windowSize; i++) {
            window.push_back(buffer[index]);
            index += 1;
            if (index == windowSize) index = 0;
        }
        return window;
    }

private:
    std::vector<double> buffer;
    int samplingRate;
    int windowSize;
    int writeIndex;
    int samplesStored;
};
