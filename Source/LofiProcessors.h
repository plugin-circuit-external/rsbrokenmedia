/*
  ==============================================================================

 Distortion:
 - Bitcrusher
 - Tanh Saturation
 Codec:
 - MuLaw
 - GSM 06.10
 Removed:
 - Chebyshev Drive
 - Downsample and Filter

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "Modulators.h"
#include "Utilities.h"

// gsm files (in C)
extern "C" {
#include "gsm/config.h"
#include "gsm/gsm.h"
#include "gsm/private.h"
#include "gsm/proto.h"
#include "gsm/unproto.h"
}

// the low-pass filters for every downsampling setting, designed in prepare() because that allocates
using DownsamplingFilters = std::array<juce::ReferenceCountedArray<juce::dsp::IIR::Coefficients<float>>, 8>;

class Bitcrusher : public LofiProcessorBase
{
public:
    Bitcrusher();
    
    ~Bitcrusher() override;
    
    void prepare(const juce::dsp::ProcessSpec& spec) override;
    
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) override;
    
    void reset() override;
    
    LofiProcessorParameters& getParameters() override;
    
    void setParameters(const LofiProcessorParameters& params) override;
    
private:
    LofiProcessorParameters mParameters;
    
    int mSampleRate = 44100;
};

//==============================================================================
class SaturationProcessor : public LofiProcessorBase
{
public:
    SaturationProcessor();
    
    ~SaturationProcessor() override;
    
    void prepare(const juce::dsp::ProcessSpec& spec) override;
    
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) override;
    
    void reset() override;
    
    LofiProcessorParameters& getParameters() override;
    
    void setParameters(const LofiProcessorParameters& params) override;
private:
    int mSampleRate { 44100 };
    int mNumChannels { 2 };
    
    LofiProcessorParameters mParameters;
    
    float softClip(float x);
    
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> mLowCutFilter;
};

//==============================================================================
class MuLawProcessor : public LofiProcessorBase
{
public:
    MuLawProcessor();
    
    ~MuLawProcessor() override;
    
    void prepare(const juce::dsp::ProcessSpec& spec) override;
    
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) override;
    
    void reset() override;
    
    LofiProcessorParameters& getParameters() override;
    
    void setParameters(const LofiProcessorParameters& params) override;
    
private:
    // to 8 bits as in ITU-T G.711 and back
    static int16_t companded(int16_t sample);
    
    float mOutScale { 1.0f/32767.0f };
    
    int mSampleRate { 44100 };
    int mNumChannels { 2 };
    int mResamplingFilterOrder { 8 };
    std::vector<int> mDownsamplingCounter { 0, 0 };
    std::vector<float> mDownsamplingInput { 0.0f, 0.0f };
    
    LofiProcessorParameters mParameters;
    
    using IIR = juce::dsp::IIR::Filter<float>;
    std::vector<std::vector<IIR>> mPreFilters;
    std::vector<std::vector<IIR>> mPostFilters;
    
    void useFiltersFor(int downsampling);
    
    DownsamplingFilters mFilterCoefficients;
};

//==============================================================================
class GSMProcessor : public LofiProcessorBase
{
public:
    GSMProcessor();
    
    ~GSMProcessor() override;
    
    void prepare(const juce::dsp::ProcessSpec& spec) override;
    
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) override;
        
    void reset() override;
    
    LofiProcessorParameters& getParameters() override;
    
    void setParameters(const LofiProcessorParameters& params) override;
    
private:
    std::unique_ptr<gsm_state> mEncode = std::make_unique<gsm_state>();
    std::unique_ptr<gsm_state> mDecode = std::make_unique<gsm_state>();
    std::unique_ptr<gsm_signal[]> mGsmSignalInput = std::make_unique<gsm_signal[]>(160);
    std::unique_ptr<gsm_signal[]> mGsmSignal = std::make_unique<gsm_signal[]>(160);
    std::unique_ptr<gsm_signal[]> mGsmSignalOutput = std::make_unique<gsm_signal[]>(160);
    std::unique_ptr<gsm_byte[]> mGsmFrame = std::make_unique<gsm_byte[]>(33);
    
    LofiProcessorParameters mParameters;
    int mSampleRate { 44100 };
    int mGsmSignalCounter { 0 };
    int mDownsamplingCounter { 0 };
    int mResamplingFilterOrder { 8 };
    
    float mCurrentSample { 0.0f };
    juce::AudioBuffer<float> mMonoBuffer;
    
    using IIR = juce::dsp::IIR::Filter<float>;
    IIR mLowCutFilter;
    std::vector<IIR> mPreFilters;
    std::vector<IIR> mPostFilters;
    
    void useFiltersFor(int downsampling);
    
    DownsamplingFilters mFilterCoefficients;
};

//==============================================================================
//class ChebyDrive : public LofiProcessorBase
//{
//public:
//    ChebyDrive();
//    
//    ~ChebyDrive() override;
//    
//    void prepare(const juce::dsp::ProcessSpec& spec) override;
//    
//    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) override;
//    
//    void reset() override;
//    
//    LofiProcessorParameters& getParameters() override;
//    
//    void setParameters(const LofiProcessorParameters& params) override;
//    
//private:
//    LofiProcessorParameters parameters;
//};

//==============================================================================
//class DownsampleAndFilter : public juce::dsp::ProcessorBase
//{
//public:
//    DownsampleAndFilter() = default;
//    
//    ~DownsampleAndFilter() = default;
//    
//    void prepare(const juce::dsp::ProcessSpec& spec) override;
//    
//    void process(const juce::dsp::ProcessContextReplacing<float>& context) override;
//    
//    void processBuffer(juce::AudioBuffer<float>& buffer);
//    
//    void reset() override;
//    
//    void setDownsampling(int newDownsampling);
//    
//private:
//    int sampleRate { 44100 };
//    int downsampling { 2 };
//    int prevDownsampling { 0 };
//    std::vector<int> downsamplingCounter { 0, 0 };
//    float cutoff { 4410 };
//    
//    std::vector<float> currentSample { 0.0f, 0.0f };
//    
//    std::vector<Line<float>> resamplingRamps { Line<float>(), Line<float>() };
//    
//    using IIR = juce::dsp::IIR::Filter<float>;
//    //IIR preFilter1L;
//    //IIR preFilter1R;
//    std::vector<juce::dsp::IIR::Filter<float>> preFilter1;
//    std::vector<juce::dsp::IIR::Filter<float>> preFilter2;
//    std::vector<juce::dsp::IIR::Filter<float>> preFilter3;
//    std::vector<juce::dsp::IIR::Filter<float>> preFilter4;
//    
//    std::vector<juce::dsp::IIR::Filter<float>> postFilter1;
//    std::vector<juce::dsp::IIR::Filter<float>> postFilter2;
//    std::vector<juce::dsp::IIR::Filter<float>> postFilter3;
//    std::vector<juce::dsp::IIR::Filter<float>> postFilter4;
//    
//    juce::ReferenceCountedArray<juce::dsp::IIR::Coefficients<float>> filterCoefficientsArray;
//};
