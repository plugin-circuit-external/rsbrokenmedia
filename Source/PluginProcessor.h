/*
  ==============================================================================

    Audio processor class interface

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "BrokenPlayer.h"
#include "CircularBuffer.h"
#include "LofiProcessors.h"
#include "Utilities.h"

// one of each, as creating them allocates
struct CodecProcessors
{
    LofiProcessorBase* get(int type)
    {
        switch (type)
        {
            case 1: return &muLaw;
            case 2: return &gsm;
            default: return nullptr;
        }
    }
    
    MuLawProcessor muLaw;
    GSMProcessor gsm;
};

//==============================================================================
/**
*/
class RSBrokenMediaAudioProcessor  : public juce::AudioProcessor
                            #if JucePlugin_Enable_ARA
                             , public juce::AudioProcessorARAExtension
                            #endif
{
public:
    //==============================================================================
    RSBrokenMediaAudioProcessor();
    ~RSBrokenMediaAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void reset() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;
    
    //==============================================================================
    void resetClockParameters();
private:
    juce::AudioProcessorValueTreeState parameters;
    
    float lastClock { -1 };
    
    CodecProcessors codecProcessors;
    LofiProcessorBase* slotProcessor { nullptr };
    LofiProcessorParameters processorParameters;
    
    BrokenPlayer brokenPlayer;
    juce::dsp::DryWetMixer<float> dryWetMixer;
    
    int slotCodec { 0 };
    int prevSlotCodec { 0 };
    
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RSBrokenMediaAudioProcessor)
};
