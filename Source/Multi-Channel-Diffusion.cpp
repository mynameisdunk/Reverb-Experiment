/*
  ==============================================================================

    Multi-Channel-Diffusion.cpp
    Created: 18 Dec 2026 1:12:10pm
    Author:  Harry Dunk

  ==============================================================================
*/

#include "Multi-Channel-Diffusion.h"

static constexpr int numChannels = ReverbParameters::numChannels;
using samplesBlock = ReverbParameters::samplesBlock;

// The diffusers index must be given when declared eg "MultiChannelDiffusion diffuser(0)"
MultiChannelDiffusion::MultiChannelDiffusion(int index){
    jassert (index >= 0 && index < ReverbParameters::numDiffusers);
    randomSeed = ReverbParameters::seeds[index];
    delayTimeMs = ReverbParameters::delayTimesMs[index];
    lfoOffset = ReverbParameters::lfoOffset[index];
}

void MultiChannelDiffusion::prepare(double sampleRate){
    this->sampleRate = sampleRate;
    maxDelaySamples = msToSamples(ReverbParameters::maxDelayMs);
    
    
    // in prepare:
    for (int c = 0; c < numChannels; ++c)
    {
        lfos[c].prepare (sampleRate, lfoOffset + c / (float) numChannels);
        lfos[c].setFrequency (ReverbParameters::lfoFrequency);
    }
    
    if (delayTimeMs == 0){ bypassStage = true;}
    
    delayInSamples = msToSamples(delayTimeMs);
    jassert (delayInSamples >= 0 && delayInSamples < maxDelaySamples);
    
             
    multiDelay.resize(numChannels, maxDelaySamples);
    setDelayTimes();
    
    shuffler.shuffleTheOrder(randomSeed);
}

void MultiChannelDiffusion::update(){
    int newDelaySamples = std::min (msToSamples (delayTimeMs), maxDelaySamples);

    if (newDelaySamples != delayInSamples) {
        delayInSamples = newDelaySamples;
        setDelayTimes();
    }
    if (delayTimeMs == 0){ bypassStage = true;}
}

samplesBlock MultiChannelDiffusion::process(samplesBlock inputSamples){
    
    if (bypassStage){return inputSamples;};

    for (int c = 0; c < numChannels; ++c)
    {
        float mod = lfos[c].process() * ReverbParameters::lfoScaler;
        modulatedDelayTimes[c] = std::max (1.0f, delayTimes[c] + mod);
    }
    
//    for (int c = 0; c < numChannels; ++c){
//        modulatedDelayTimes[c] = std::max(1.0f, (delayTimes[c] + lfoValue));
//        
////            if (c ==0){DBG(lfoValue);}
//    }
    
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

void MultiChannelDiffusion::reset(){
    multiDelay.reset();
    lfo.reset();
    lfoValue = 0.0f;
}
