/*
  ==============================================================================

    Reverb-Parameters.h
    Created: 8 Dec 2026 5:21:25pm
    Author:  Harry Dunk

  ==============================================================================
*/

#pragma once
#include <array>


namespace ReverbParameters {

    static constexpr int numChannels  = 8;
    static constexpr int numDiffusers = 5;

    static constexpr int maxDelayMs = 2000;
                        // 2 second max delay time

    using samplesBlock = std::array<float, numChannels>;

    // Random Genenator Seeds
    static constexpr std::array<int, numDiffusers> seeds {101, 202, 303, 404, 505 };

    // Diffuser Delay Times
    static constexpr std::array<int, numDiffusers> delayTimesMs {0, 0, 8, 15, 25};

    static constexpr std::array<float, numDiffusers> lfoOffset { -0.7f, -0.3f, 0.0f, 0.4f, 0.8f};

// Reverb Multi Delay Block Times

//static constexpr std::array<int, numChannels> reverbTimesMs {100, 113, 129, 141, 157, 173, 189, 199};
//static constexpr std::array<int, numChannels> reverbTimesMsShort {4, 6, 9, 11, 13, 19, 21, 25};

static constexpr std::array<float, numChannels> reverbTimesMsShort {4.22, 6.37, 9.53, 11.77, 13.53, 19.13, 21.76, 25.36};

// Weightings for Early Reflections
static constexpr std::array<float, numDiffusers> earlyWeightings {0.0f, 0.3f, 0.3f, 0.2f, 0.1f};

static constexpr float lfoFrequency = 1;
static constexpr int lfoScaler = 25;

}


// OPERATOR OVERLOADS
inline ReverbParameters::samplesBlock operator* (ReverbParameters::samplesBlock block, float gain)
{
    for (auto& sample : block)
        sample *= gain;

    return block;
}


inline ReverbParameters::samplesBlock operator+ (ReverbParameters::samplesBlock a,
                                                 const ReverbParameters::samplesBlock& b)
{
    for (int c = 0; c < ReverbParameters::numChannels; ++c)
        a[c] += b[c];

    return a;
}


// ENSURE PRIME NUMBER IS IN USE
inline bool isPrime (int n)
{
    if (n < 2) return false;

    for (int i = 2; i * i <= n; ++i)
        if (n % i == 0)
            return false;

    return true;
}

inline int nextPrime (int n)
{
    while (! isPrime (n))
        ++n;

    return n;
}
