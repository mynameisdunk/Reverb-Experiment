/*
  ==============================================================================

    Multi-Channel-Diffusion.h
    Created: 8 Dec 2026 2:42:19pm
    Author:  Harry Dunk

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "delay.h"
#include "Shuffle-Invert.h"
#include "Reverb-Parameters.h"
#include "Mix-Matrix.h"

class MultiChannelDiffusion {
    
    public:
    
    // The diffusers index must be given when declared eg "MultiChannelDiffusion diffuser(0)"
    MultiChannelDiffusion(int index){
        jassert (index >= 0 && index < ReverbParameters::numDiffusers);
        randomSeed = ReverbParameters::seeds[index];
        delayTimeMs = ReverbParameters::delayTimesMs[index];
    }
    
    static constexpr int numChannels = ReverbParameters::numChannels;
    using samplesBlock = ReverbParameters::samplesBlock;
    
    void prepare(double sampleRate){
        this->sampleRate = sampleRate;
        maxDelaySamples = msToSamples(ReverbParameters::maxDelayMs);
        
        if (delayTimeMs == 0){ bypassStage = true;}
        
        delayInSamples = msToSamples(delayTimeMs);
        jassert (delayInSamples >= 0 && delayInSamples < maxDelaySamples);
        
                 
        multiDelay.resize(numChannels, maxDelaySamples);
        setDelayTimes();
        
        shuffler.shuffleTheOrder(randomSeed);
        
    }
    
    void update(float diffusionParam){
        int newDelaySamples = std::min (msToSamples (delayTimeMs * diffusionParam), maxDelaySamples);

        if (newDelaySamples != delayInSamples) {
            delayInSamples = newDelaySamples;
            setDelayTimes();
        }
        if (delayTimeMs == 0){ bypassStage = true;}
    }
    
    samplesBlock process(samplesBlock inputSamples){
        
        if (bypassStage){return inputSamples;};
        
        pushSamples(inputSamples);
        auto delayedSamples = popSamples();
        auto shuffledSamples = shuffler.shuffleSamples(delayedSamples);
        Hadamard<float, numChannels>::inPlace(shuffledSamples.data());
        
        return shuffledSamples;
    }
    
    
    void reset(){
        multiDelay.reset();
    }
    
    private:
    
    void pushSamples(samplesBlock input){
            multiDelay.write(input);
        }
        
    samplesBlock popSamples(){
            multiDelay.readMulti(delayTimes, output);
            return output;
        }
    
    void setDelayTimes(){
        if (bypassStage) return;
        
        for (int c = 0; c < numChannels; ++c)
            delayTimes[c] = delayInSamples * (c + 1) / (float)numChannels;
        varyDelayTimes();
        // Adds some randomness here to avoid echoes that collide
    }
    
    void varyDelayTimes(){
        auto bandSize = delayInSamples / numChannels;
        juce::Random random(randomSeed);
        
        for (int c = 0; c < numChannels; c++) {
            
            randomShiftValue = random.nextInt(bandSize-1) / 2.0f;
            
            delayTimes[c] -= randomShiftValue;

        }
    }
    
    int msToSamples(float value){return (int) (value * sampleRate /1000);}
    
    
    

    
    double sampleRate = 44000;
    int delayTimeMs = 0;
    int delayInSamples = 300;
    int maxDelaySamples = 0;
    
    int randomShiftValue;
    int randomSeed = 0;
    
    bool bypassStage = false;
    
    std::array<float, numChannels> delayTimes {};
    
    samplesBlock output;
    
    signalsmith::delay::MultiDelay<float> multiDelay;
    
    ShuffleInvert shuffler;
};
