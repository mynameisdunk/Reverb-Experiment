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

    static constexpr std::array<int, numDiffusers> seeds {101, 202, 303, 404, 505 };

    static constexpr std::array<int, numDiffusers> delayTimesMs {20, 34, 58, 98, 167};
                                                // Doubling base number
    static constexpr std::array<int, numDiffusers> delayTimesMsTwo {40, 72, 130, 233, 420};
                                                // Multiply base by ~1.8 (convert to nearest whole number)

                    // Can multiple versions of this delayTime array exist to allow for presets so small medium and large all begin with different starting sizes?  I should research and see what types of reverbs use what pattern of delay time values. Different types of places probably use different number values..

static constexpr std::array<int, numChannels> reverbTimesMs {100, 113, 129, 141, 157, 173, 189, 199};

static constexpr std::array<float, numDiffusers> earlyWeightings {0.1f, 0.3f, 0.3f, 0.2f, 0.1f};

}


inline ReverbParameters::samplesBlock operator* (ReverbParameters::samplesBlock block, float gain)
{
    for (auto& sample : block)
        sample *= gain;

    return block;
}
// overload the * operator to allow for multiplication of sample blocks

inline ReverbParameters::samplesBlock operator+ (ReverbParameters::samplesBlock a,
                                                 const ReverbParameters::samplesBlock& b)
{
    for (int c = 0; c < ReverbParameters::numChannels; ++c)
        a[c] += b[c];

    return a;
}
