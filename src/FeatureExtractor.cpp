#include "FeatureExtractor.hpp"

FeatureExtractor::FeatureExtractor(const SignalProcessor &processor) : processor(processor) {}

double FeatureExtractor::calculateSigmaPower() const {
    std::vector<double> sigmaWindow = processor.getSigmaWindow();
    if (sigmaWindow.empty()) return 0.0;
    double sigmaSumSquare = std::inner_product(sigmaWindow.begin(), sigmaWindow.end(), sigmaWindow.begin(), 0.0);
    double power = sigmaSumSquare / sigmaWindow.size();
    return power;
}

double FeatureExtractor::calculateSlowPower() const {
    std::vector<double> slowWindow = processor.getSlowWindow();
    if (slowWindow.empty()) return 0.0;
    double slowSumSquare = std::inner_product(slowWindow.begin(), slowWindow.end(), slowWindow.begin(), 0.0);
    double power = slowSumSquare / slowWindow.size();
    return power;
}

// Calculate Shannon's spectral entropy within the sigma band
double FeatureExtractor::calculateSpectralEntropy() const {
    std::vector<double> sigmaWindow = processor.getSigmaWindow();
    std::size_t N = sigmaWindow.size();
    int numBins = N / 2 + 1;
    double* in = fftw_alloc_real(N);
    fftw_complex* out = fftw_alloc_complex(numBins);
    for (int i = 0; i < N; i++) {
        in[i] = sigmaWindow[i];
    }
    // FFT on signal within sigma band
    fftw_plan plan = fftw_plan_dft_r2c_1d(N, in, out, FFTW_ESTIMATE);
    fftw_execute(plan);
    std::vector<double> powerSpectrum(numBins);
    double normFactor = static_cast<double>(N) * N;
    // Compute power across all frequency bins within sigma band
    for (int k = 0; k < numBins; k++) {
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
    double totalPower = std::accumulate(powerSpectrum.begin(), powerSpectrum.end(), 0.0);
    // Convert binned power into probabilities
    std::transform(powerSpectrum.begin(), powerSpectrum.end(), powerSpectrum.begin(),
        std::bind(std::multiplies<double>(), std::placeholders::_1,  1 / totalPower));
    double entropy = 0;
    // Compute Shannon's entropy
    for (int k = 0; k < numBins; k++) {
        if (powerSpectrum[k] == 0) continue;
        entropy += powerSpectrum[k] * log2(powerSpectrum[k]);
    }
    entropy *= -1;
    // Scale between 0 and 1
    entropy /= log2(numBins);
    return entropy;
}
