/*
  ==============================================================================

 Ramping random modulation source interface

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//================ Line with start/end and ramp time ================
//==============================================================================
template <typename SampleType>
class Line
{
public:
    Line();
    virtual ~Line();
    
    virtual bool reset(SampleType _sampleRate);
    
    SampleType getParameters();
    
    void setParameters(const SampleType& newRampTime);
    
    void setDestination(const SampleType& newDestination);
    
    virtual const SampleType renderAudioOutput();
        
private:
    int mSampleRate = 44100;
    
    SampleType mPhaseInc = 0.0;
    SampleType mRampTimeSecs = 0.15;
    SampleType mRampTimeSamps = 6615;
    
    SampleType mStartingValue = 1.0;
    SampleType mDestinationValue = 1.0;
    
    SampleType mOutput = 1.0;
};
