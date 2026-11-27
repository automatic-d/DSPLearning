#include <iomanip>
#include <fstream>
#include <filesystem>
#include <iostream>

#include "lowPassFilter.h"

namespace {
constexpr float PI = 3.14159265358979323846f;
}

static bool writeSamplesToCsv(const std::string& filePath,float sampleRate,
                        const std::vector<float>& input,const std::vector<float>& output) {
    std::ofstream outFile(filePath);
    // Check if the file opened successfully
    if (!outFile.is_open()) {
        std::cerr << "Failed to open CSV: " << filePath << '\n';
        return false;
    }

    // Write to the CSV file
    outFile << "time_ms,input,output\n";
    outFile << std::setprecision(8);
    for (std::size_t n = 0; n < input.size(); ++n) {
        const float timeMs = (static_cast<float>(n) / sampleRate) * 1000.0f;
        outFile << timeMs << ',' << input[n] << ',' << output[n] << '\n';
    }
    return true;
}

int main() {
    constexpr float kSampleRate = 44100.0f;
    // between 500 Hz and 6000 Hz
    constexpr float kCutoffHz = 1000.0f;
    // 10 ms window for waveform inspection
    constexpr float kDurationSec = 0.01f;

    const std::size_t numSamples = static_cast<std::size_t>(kSampleRate * kDurationSec);
    std::vector<float> input(numSamples, 0.0f);

    // Mixed signal: 0.7 * 500 Hz sine(low) + 0.3 * 6000 Hz sine(high)
    for (std::size_t n = 0; n < numSamples; ++n) {
        const float t = static_cast<float>(n) / kSampleRate;
        input[n] = 0.7f * std::sin(2.0f * PI * 500.0f * t)
                 + 0.3f * std::sin(2.0f * PI * 6000.0f * t);
    }

    // Filter output buffer using LowPassFilter
    std::vector<float> output = input;
    LowPassFilter filter(kCutoffHz, kSampleRate);
    filter.processBuffer(output);

    // Write input and output into CSV file
    const std::filesystem::path csvPath = std::filesystem::current_path() / "filter_output.csv";
    if (!writeSamplesToCsv(csvPath.string(), kSampleRate, input, output)) {
        return 1;
    }
    std::cout << "Wrote " << numSamples << " samples to " << csvPath << '\n';
    return 0;
}
