#include "lowPassFilter.h"

namespace {
constexpr float PI = 3.14159265358979323846f;
}

LowPassFilter::LowPassFilter(float cutoffFreq, float sr) {
    sampleRate = sr;
    y_prev = 0.0f;
    setCutoffFrequency(cutoffFreq);
}

bool LowPassFilter::setCutoffFrequency(float cutoffFreq) {
    // cutoffFreq must be below Nyquist (sampleRate/2)
    if (cutoffFreq >= sampleRate * 0.5f) return false;
    // compute alpha for the first-order filter
    alpha = 2.0f * PI *cutoffFreq / (2.0f * PI *cutoffFreq + sampleRate);
    return true;
}

float LowPassFilter::processSample(float x) {
    float y = alpha * x + (1.0f - alpha) * y_prev;
    y_prev = y;
    return y;
}

void LowPassFilter::processBuffer(std::vector<float>& buffer) {
    for (auto& sample : buffer) {
        sample = processSample(sample);
    }
}
    