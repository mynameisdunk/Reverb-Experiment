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
    
    
    void prepare(double sampleRate){
        
        this ->sampleRate = sampleRate;
        
        for (int d = 0; d < numDiffusers; ++d){
            diffuser[d].prepare(sampleRate);
        }
        
        maxDelaySamples = msToSamples(maxDelayMs);
        multiDelay.resize(numChannels, maxDelaySamples);
        
        for (int c = 0; c < numChannels; ++c){
            reverbTimes[c] = nextPrime(msToSamples(ReverbParameters::reverbTimesMsShort[c]));
                                   // THIS IS WHERE TO CHANGE THE REVERB DELAY BLOCK TIMES
        }
        
        
    }
    
    void update(float diffusionParam, float feedbackAmount){
        for (int d = 0; d < numDiffusers; ++d){
            diffuser[d].update(diffusionParam);
        }
        
        feedback = juce::jmin(feedbackAmount, maxFeedback);
    }
    
    float process(float input){
        
        inputBlock.fill(input);
        auto diffused = diffuser[0].process(inputBlock);
        
        for (int d = 1; d < numDiffusers; ++d){
            diffused = diffuser[d].process(diffused);
            earlyReflections[d] = diffused;
            
        }
        
        /*
        // ========================================================================
        // EARLY REFLECTIONS DBG
        for (int d = 0; d < numDiffusers; ++d)
            for (int c = 0; c < numChannels; ++c)
                peaks[d] = std::max (peaks[d], std::abs (earlyReflections[d][c]));

        if (++debugCounter >= (int) sampleRate)
        {
            debugCounter = 0;

            for (int d = 0; d < numDiffusers; ++d)
                DBG ("diffuser " << d << " peak: " << peaks[d]);

            peaks.fill (0.0f);   // start again for the next second
        }
        
        // ========================================================================
        */
         
        weightReflections();
        
        pushSamples(diffused + feedbackBlock);
        samplesBlock delayed = popSamples();
        feedbackBlock = delayed * feedback;
        
        Householder<float, numChannels>::inPlace(feedbackBlock.data());
        
        auto output = delayed + summedReflections;
        


        
        
        return sumToMono(output);
    }
    
    
    void reset(){
        for (int d = 0; d < numDiffusers; ++d){
            diffuser[d].reset();
        }
        
        multiDelay.reset();
        feedbackBlock.fill (0.0f);
        inputBlock.fill(0.0f);
    }
    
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
            multiDelay.readMulti(reverbTimes, output);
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
    
    
    // DEBUGGING
    std::array<float, numDiffusers> peaks {};
    int debugCounter = 0;
};
