/*
  ==============================================================================

    Reverb-Test.h
    Created: 8 Dec 2026 2:43:40pm
    Author:  Harry Dunk

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "Multi-Channel-Diffusion.h"
#include "Reverb-Parameters.h"

class ReverbTest {
    
    public:
    
    using samplesBlock = ReverbParameters::samplesBlock;
    static constexpr int numDiffusers = ReverbParameters::numDiffusers;
    static constexpr int numChannels = ReverbParameters::numChannels;
    static constexpr int maxDelayMs = ReverbParameters::maxDelayMs;
    
    
    void prepare(double sampleRate, juce::dsp::ProcessSpec spec, float lowPassCutoff, float highPassCutoff);
    
    void update(float feedbackAmount, float lowPassCutoff, float highPassCutoff);
    
    float process(float input);
    
    void reset();
    
    private:
    
    float sumToMono (const samplesBlock& samples)
    {
        constexpr float scale = 1.0f / numChannels;   // 1/8

        float mono = 0.0f;
        for (int c = 0; c < numChannels; ++c)
            mono += samples[c] * scale;

        return mono;
    }
    
    
    void pushSamples(samplesBlock input){
            multiDelay.write(input);
        }
        
    samplesBlock popSamples(){
            multiDelay.readMulti(modulatedDelayTimes, output);
            return output;
        }
    
    
    void weightReflections(){
        
        summedReflections.fill (0.0f);
        
        for (int d = 0; d < numDiffusers; ++d){
            earlyReflections[d] = earlyReflections[d] * ReverbParameters::earlyWeightings[d];
        }
        
        for (int d = 0; d < numDiffusers; ++d){
            summedReflections = summedReflections + earlyReflections[d];
        }
    }
    
    int msToSamples(float value){return (int) (value * sampleRate /1000);}
    
    samplesBlock inputBlock{};


    std::array<MultiChannelDiffusion, numDiffusers> diffuser { MultiChannelDiffusion (0),
                                                     MultiChannelDiffusion (1),
                                                     MultiChannelDiffusion (2),
                                                     MultiChannelDiffusion (3),
                                                     MultiChannelDiffusion (4) };
    
    
    void varyLfoRate(){
        

        
        for (int c = 0; c < numChannels; ++c){
            variedLfoRates[c] = ReverbParameters::lfoFrequency * (1.0f + c * 0.078f);
        }
        
    }
    
    signalsmith::delay::MultiDelay<float> multiDelay;
    
    double sampleRate = 44100;
    double maxDelaySamples = 0;
    float feedback = 0.0f;
    static constexpr float maxFeedback = 0.98f;
    
    std::array<float, numChannels> reverbTimes;
    
    samplesBlock feedbackBlock{};
    samplesBlock output{};
    samplesBlock summedReflections{};
    std::array<samplesBlock, numDiffusers> earlyReflections{};
    
    juce::dsp::StateVariableTPTFilter<float> lowPassFilter;
    juce::dsp::StateVariableTPTFilter<float> highPassFilter;
    
    
    // DEBUGGING
    std::array<float, numDiffusers> peaks {};
    int debugCounter = 0;
    
    std::array<float, numChannels> delayTimes {};
    
    std::array<sineLFO, numChannels> lfos;
    std::array<float, numChannels> modulatedDelayTimes {};
    
    std::array<float, numChannels> variedLfoRates{};
};
