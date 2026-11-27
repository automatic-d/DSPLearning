#pragma once
#include <vector>

/*
First-order low-pass filter
This form comes from discretizing an analog low-pass filter:
    y[n] = alpha*x[n] +(1-alpha)*y[n-1]
The output depends on the previous output y[n-1],
so it has feedback and it is an Infinite Impulse Response(IIR) Filter.
*/

class LowPassFilter {
private:
    float alpha;
    float y_prev;
    float sampleRate;

public:
    LowPassFilter(float cutoffFreq, float sr);

    bool setCutoffFrequency(float cutoffFreq);

    float processSample(float x);

    void processBuffer(std::vector<float>& buffer);
};