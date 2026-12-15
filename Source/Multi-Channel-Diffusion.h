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
#include "LFO.h"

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
        
        lfo.prepare(sampleRate);
        lfo.setFrequency(ReverbParameters::lfoFrequency);
        
        if (delayTimeMs == 0){ bypassStage = true;}
        
        delayInSamples = msToSamples(delayTimeMs);
        jassert (delayInSamples >= 0 && delayInSamples < maxDelaySamples);
        
                 
        multiDelay.resize(numChannels, maxDelaySamples);
        setDelayTimes();
        
        shuffler.shuffleTheOrder(randomSeed);
        
    }
    
    void update(){
        int newDelaySamples = std::min (msToSamples (delayTimeMs), maxDelaySamples);

        if (newDelaySamples != delayInSamples) {
            delayInSamples = newDelaySamples;
            setDelayTimes();
        }
        if (delayTimeMs == 0){ bypassStage = true;}
    }
    
    samplesBlock process(samplesBlock inputSamples){
        
        if (bypassStage){return inputSamples;};
        
        lfoValue = lfo.process();
        scaleLfoValue();
        
        for (int c = 0; c < numChannels; ++c){
            modulatedDelayTimes[c] = std::max(1.0f, (delayTimes[c] + lfoValue));
            
//            if (c ==0){DBG(modulatedDelayTimes[c]);}
        }
        
//        DBG(lfoValue);
        
        pushSamples(inputSamples);
        auto delayedSamples = popSamples();
        
        for (int c = 0; c < numChannels; ++c){
           modulatedDelayTimes[c] = delayTimes[c];
        }
        
        auto shuffledSamples = shuffler.shuffleSamples(delayedSamples);
        Hadamard<float, numChannels>::inPlace(shuffledSamples.data());
        
        return shuffledSamples;
    }
    
    
    void reset(){
        multiDelay.reset();
        lfoValue = 0.0f;
    }
    
    private:
    
    void pushSamples(samplesBlock input){
            multiDelay.write(input);
        }
        
    samplesBlock popSamples(){
            multiDelay.readMulti(modulatedDelayTimes, output);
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
    
    void scaleLfoValue(){
        lfoValue *= ReverbParameters::lfoScaler;
//        DBG (lfoValue);
    }

    float lfoValue = 0.0f;
    
    double sampleRate = 44000;
    int delayTimeMs = 0;
    int delayInSamples = 300;
    int maxDelaySamples = 0;
    
    int randomShiftValue;
    int randomSeed = 0;
    
    bool bypassStage = false;
    
    std::array<float, numChannels> delayTimes {};
    std::array<float, numChannels> modulatedDelayTimes {};
    
    samplesBlock output;
    
    signalsmith::delay::MultiDelay<float> multiDelay;
    
    ShuffleInvert shuffler;
    
    sineLFO lfo;
};
