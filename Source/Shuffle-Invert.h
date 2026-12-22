/*
  ==============================================================================

    Shuffle-Invert.h
    Created: 8 Dec 2026 4:40:23pm
    Author:  Harry Dunk

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include <random>
#include "Reverb-Parameters.h"

class ShuffleInvert {
    public:
    
    static constexpr int numChannels = ReverbParameters::numChannels;
    using samplesBlock = ReverbParameters::samplesBlock;
    
    void shuffleTheOrder(int randomSeed){
        
        std::mt19937 rng (randomSeed);   // a seeded random generator from the standard library

        for (int c = 0; c < numChannels; ++c)
            shuffleOrder[c] = c;

        std::shuffle (shuffleOrder.begin(), shuffleOrder.end(), rng);
        std::shuffle (polarity.begin(), polarity.end(), rng);
    }
    
    samplesBlock shuffleSamples(const samplesBlock& delayedSamples){
        
        samplesBlock result;
        for (int i = 0; i < numChannels; i++){
            result[i] = delayedSamples[shuffleOrder[i]] * polarity[i];
        }
        return result;
    }
    
    
    private:
    
    std::array<int, numChannels> shuffleOrder{};
    
    // POLARITY 8 CHANNELS
//    std::array<int, numChannels> polarity{1, 1, 1, 1, -1, -1, 1, -1};
    // POLARITY 16 CHANNELS
    std::array<int, numChannels> polarity{1, 1, 1, 1, -1, -1, 1, -1, -1, 1, 1, -1, 1, -1, 1, -1};
    
};
