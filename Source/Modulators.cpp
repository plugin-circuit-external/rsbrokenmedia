/*
  ==============================================================================

 Ramping random modulation source implementation

  ==============================================================================
*/

#include "Modulators.h"

//================ Line with start/end and ramp time ================
//==============================================================================
template <typename SampleType>
Line<SampleType>::Line() {}

template <typename SampleType>
Line<SampleType>::~Line() = default;

template <typename SampleType>
bool Line<SampleType>::reset(SampleType _sampleRate)
{
    mSampleRate = _sampleRate;
    //rampTimeSamps = sampleRate * rampTimeSecs;
    
    mStartingValue = mDestinationValue = mOutput = 1.0;
    mPhaseInc = 0.0;
    
    return true;
}

template <typename SampleType>
SampleType Line<SampleType>::getParameters() { return mRampTimeSamps; }

template <typename SampleType>
void Line<SampleType>::setParameters(const SampleType& newRampTime)
{
    if (mRampTimeSamps != newRampTime)
        mRampTimeSamps = newRampTime;
    
    //rampTimeSamps = sampleRate * rampTimeSecs;
}

template <typename SampleType>
void Line<SampleType>::setDestination(const SampleType& newDestination)
{
    if (mDestinationValue != newDestination)
    {
        mDestinationValue = newDestination;
        mStartingValue = mOutput;
    }
    
    mPhaseInc = (mDestinationValue - mStartingValue) / mRampTimeSamps;
}

template <typename SampleType>
const SampleType Line<SampleType>::renderAudioOutput()
{
    if (mStartingValue < mDestinationValue)
    {
        if (mOutput < mDestinationValue)
            mOutput += mPhaseInc;
        else
            mOutput = mDestinationValue;
    }
    else
    {
        if (mOutput > mDestinationValue)
            mOutput += mPhaseInc;
        else
            mOutput = mDestinationValue;
    }
    
    return mOutput;
}

template class Line<double>;
template class Line<float>;
