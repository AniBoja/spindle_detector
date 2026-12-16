#include "FeatureExtractor.hpp"


FeatureExtractor::FeatureExtractor(const EEGBuffer& eegBuffer) :
    eegBuffer(eegBuffer) {}

std::vector<double> FeatureExtractor::calculatePSD() const {
    std::vector<double> eegWindow = eegBuffer.getWindow();
    std::size_t N = eegWindow.size();
    std::size_t numBins = N / 2 + 1;
    double *in = fftw_alloc_real(N);
    fftw_complex* out =fftw_alloc_complex(numBins);
    for (int i = 0; i < N; i++) {
        in[i] = eegWindow[i];
    }
    fftw_plan plan = fftw_plan_dft_r2c_1d(N, in, out, FFTW_ESTIMATE);
    fftw_execute(plan);
    std::vector<double> powerSpectrum(numBins);
    double normFactor = static_cast<double>(N) * N;
    // Compute power across all frequency bins
    for (std::size_t k = 0; k < numBins; k++) {
        double real = out[k][0];
        double imag = out[k][1];
        double power = (real * real + imag * imag) / normFactor;
        if (k > 0 && (N % 2 != 0 || k < N / 2)) {
            power *= 2.0;
        }
        powerSpectrum[k] = power;
    }
    fftw_destroy_plan(plan);
    fftw_free(in);
    fftw_free(out);
    return powerSpectrum;
}

// Calculate Shannon's spectral entropy within the sigma band
double FeatureExtractor::calculateSpectralEntropy(const std::vector<double>& psd) const {
    std::size_t numBins = psd.size();
    double totalPower = std::accumulate(psd.begin(), psd.end(), 0.0);
    // Convert binned power into probabilities
    std::vector<double> probabilities(numBins);
    std::transform(psd.begin(), psd.end(), probabilities.begin(),
        std::bind(std::multiplies<double>(), std::placeholders::_1,  1 / totalPower));
    double entropy = 0;
    // Compute Shannon's entropy
    for (std::size_t k = 0; k < numBins; k++) {
        if (probabilities[k] == 0) continue;
        entropy += probabilities[k] * log2(probabilities[k]);
    }
    entropy *= -1;
    // Scale between 0 and 1
    entropy /= log2(numBins);
    return entropy;
}

double FeatureExtractor::inVsOutPower(const std::vector<double>& psd) const {
    double sigmaPower = 0;
    double outOfBandPower = 0;
    std::size_t N = eegBuffer.getWindow().size();
    for (std::size_t k = 0; k < psd.size(); k++) {
        double frequency = static_cast<double>(k) * eegBuffer.samplingRate / N;
        if (frequency >= 11 && frequency <= 16) sigmaPower += psd[k];
        else outOfBandPower += psd[k];
    }
    double inOutRatio = sigmaPower / outOfBandPower;
    return inOutRatio;
}

std::vector<double> FeatureExtractor::computeFeatures() {
    std::vector<double> psd = calculatePSD();
    double inVsOutRatio = inVsOutPower(psd);
    double sse = calculateSpectralEntropy(psd);
}

