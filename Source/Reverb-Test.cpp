/*
  ==============================================================================

    Reverb-Test.cpp
    Created: 14 Dec 2026 7:32:15pm
    Author:  Harry Dunk

  ==============================================================================
*/

#include "Reverb-Test.h"

void ReverbTest::prepare(double sampleRate, juce::dsp::ProcessSpec spec, float lowPassCutoff, float highPassCutoff){
    
    this ->sampleRate = sampleRate;
    
    for (int d = 0; d < numDiffusers; ++d){
        diffuser[d].prepare(sampleRate);
    }
    
    maxDelaySamples = msToSamples(maxDelayMs);
    multiDelay.resize(numChannels, maxDelaySamples);
    
    varyLfoRate();
    
    for (int c = 0; c < numChannels; ++c){
        reverbTimes[c] = nextPrime(msToSamples(ReverbParameters::reverbTimesMsShort[c]));
                               // THIS IS WHERE TO CHANGE THE REVERB DELAY BLOCK TIMES
        
        lfos[c].prepare (sampleRate, c / (float) numChannels);
        lfos[c].setFrequency (variedLfoRates[c]);
    }
    
    
    lowPassFilter.prepare(spec);
    lowPassFilter.reset();
    lowPassFilter.setType(juce::dsp::StateVariableTPTFilterType::lowpass);
    lowPassFilter.setCutoffFrequency(lowPassCutoff);
    
    highPassFilter.prepare(spec);
    highPassFilter.reset();
    highPassFilter.setType(juce::dsp::StateVariableTPTFilterType::highpass);
    highPassFilter.setCutoffFrequency(highPassCutoff);
    
}

void ReverbTest::update(float feedbackAmount, float lowPassCutoff, float highPassCutoff){
    lowPassFilter.setCutoffFrequency(lowPassCutoff);
    highPassFilter.setCutoffFrequency(highPassCutoff);
    
    for (int d = 0; d < numDiffusers; ++d){
        diffuser[d].update();
    }
    
    feedback = juce::jmin(feedbackAmount, maxFeedback);
}

float ReverbTest::process(float input){
    
    inputBlock.fill(input);
    
    for (int c = 0; c < numChannels; ++c){
        auto sample = highPassFilter.processSample(c, inputBlock[c]);
        inputBlock[c] = sample;
        
        float mod = lfos[c].process() * ReverbParameters::lfoScaler;
        modulatedDelayTimes[c] = std::max (1.0f, reverbTimes[c] + mod);
    }
    
//        debugCounter ++;
//        if (debugCounter == 400){
//            debugCounter = 0;
//            DBG (highPassFilter.getCutoffFrequency());
//        }
    
    auto diffused = diffuser[0].process(inputBlock);
    
    for (int d = 1; d < numDiffusers; ++d){
        diffused = diffuser[d].process(diffused);
        earlyReflections[d] = diffused;
        
    }
     
    weightReflections();
    
    pushSamples(diffused + feedbackBlock);
    auto delayed = popSamples();
    
//    for (int c = 0; c < numChannels; ++c){
//       modulatedDelayTimes[c] = delayTimes[c];
//    }
    
    feedbackBlock = delayed * feedback;
    
    for (int c = 0; c < numChannels; ++c){
        auto sample = lowPassFilter.processSample(c, feedbackBlock[c]);
        feedbackBlock[c] = sample;
    }
    
    Householder<float, numChannels>::inPlace(feedbackBlock.data());
    
    auto output = delayed + summedReflections;

    
    return sumToMono(output);
}

void ReverbTest::reset(){
    for (int d = 0; d < numDiffusers; ++d){
        diffuser[d].reset();
    }
    
    multiDelay.reset();
    feedbackBlock.fill (0.0f);
    inputBlock.fill(0.0f);
    
    lowPassFilter.reset();
    highPassFilter.reset();
    
    for (int c = 0; c < numChannels; ++c){
        lfos[c].reset();
    }
}
