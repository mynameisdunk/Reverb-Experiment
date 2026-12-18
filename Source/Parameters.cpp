#include "Parameters.h"

template<typename T>
static void castParameter(juce::AudioProcessorValueTreeState& apvts,
                          const juce::ParameterID& id, T& destination)
{
    destination = dynamic_cast<T>(apvts.getParameter(id.getParamID()));
    jassert(destination); // parameter does not exist or wrong type
}


Parameters::Parameters(juce::AudioProcessorValueTreeState& apvts)
{
    castParameter(apvts, reverbFeedbackParamID, reverbFeedbackParam);
    castParameter(apvts, brightnessParamID, brightnessParam);
    castParameter(apvts, bypassParamID, bypassParam);
    castParameter(apvts, highPassParamID, highPassParam);
}

juce::AudioProcessorValueTreeState::ParameterLayout Parameters::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(reverbFeedbackParamID, "Dampening", juce::NormalisableRange<float> {0.6f, 0.95f, 0.01f, 1.8f}, 0.5f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(brightnessParamID, "Brightness", juce::NormalisableRange<float>{5000.0f, 15000.0f, 1.0f}, 8000.0f));
    
    layout.add(std::make_unique<juce::AudioParameterBool>(bypassParamID, "Bypass", false));
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(highPassParamID, "HighPass", juce::NormalisableRange<float>{20.0f, 400.0f, 1.0f}, 80.0f));
    
    return layout;
}

void Parameters::update() noexcept
{

    bypassed = bypassParam->get();

    
    reverbFeedbackSmoother.setTargetValue(reverbFeedbackParam->get());
    brightnessSmoother.setTargetValue(brightnessParam->get());
    highPassSmoother.setTargetValue(highPassParam->get());
    
}

void Parameters::prepareToPlay(double sampleRate) noexcept
{
    double duration = 0.002f;
    
    reverbFeedbackSmoother.reset(sampleRate, duration);
    brightnessSmoother.reset(sampleRate, duration);
    highPassSmoother.reset(sampleRate, duration);
}

void Parameters::reset() noexcept
{
    
    reverbFeedback = 0.5f;
    reverbFeedbackSmoother.setCurrentAndTargetValue(reverbFeedbackParam->get());
    
    brightness = 8000;
    brightnessSmoother.setCurrentAndTargetValue(brightnessParam->get());
    
    highPassCutoff = 80.0f;
    highPassSmoother.setCurrentAndTargetValue(highPassParam->get());
}

void Parameters::smoothen() noexcept
{
    reverbFeedback = reverbFeedbackSmoother.getNextValue();
    brightness = brightnessSmoother.getNextValue();
    highPassCutoff = highPassSmoother.getNextValue();
}
