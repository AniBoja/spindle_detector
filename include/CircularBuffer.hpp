#pragma once

#include <vector>
#include <cstddef>
#include <stdexcept>

class CircularBuffer {
public:
    explicit CircularBuffer(std::size_t capacity)
        : buffer(capacity, 0.0),
          capacity(capacity),
          writeIndex(0),
          samplesStored(0)
    {
        if (capacity == 0) {
            throw std::invalid_argument(
                "CircularBuffer capacity must be greater than zero."
            );
        }
    }

    void addSample(double sample) {
        buffer[writeIndex] = sample;

        writeIndex = (writeIndex + 1) % capacity;

        if (samplesStored < capacity) {
            ++samplesStored;
        }
    }

    void addSamples(const std::vector<double>& samples) {
        for (double sample : samples) {
            addSample(sample);
        }
    }

    std::vector<double> getWindow() const {
        std::vector<double> window;
        window.reserve(samplesStored);

        const std::size_t oldestIndex =
            (writeIndex + capacity - samplesStored) % capacity;

        for (std::size_t i = 0; i < samplesStored; ++i) {
            const std::size_t index =
                (oldestIndex + i) % capacity;

            window.push_back(buffer[index]);
        }

        return window;
    }

    bool isFull() const {
        return samplesStored == capacity;
    }

    std::size_t size() const {
        return samplesStored;
    }

    std::size_t getCapacity() const {
        return capacity;
    }

    void clear() {
        writeIndex = 0;
        samplesStored = 0;
    }

private:
    std::vector<double> buffer;

    std::size_t capacity;
    std::size_t writeIndex;
    std::size_t samplesStored;
};