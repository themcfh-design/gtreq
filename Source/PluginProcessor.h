#pragma once
#include <JuceHeader.h>

class Vintage560AudioProcessor final : public juce::AudioProcessor
{
public:
    Vintage560AudioProcessor();
    ~Vintage560AudioProcessor() override = default;
    void prepareToPlay(double, int) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Vintage 560"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;
    using APVTS = juce::AudioProcessorValueTreeState;
    APVTS parameters;
    static APVTS::ParameterLayout createParameterLayout();
private:
    struct Biquad { double b0=1,b1=0,b2=0,a1=0,a2=0,z1=0,z2=0; float process(float x) noexcept { double y=b0*x+z1; z1=b1*x-a1*y+z2; z2=b2*x-a2*y; return (float)y; } void clear(){z1=z2=0;} };
    struct FilterBank { std::array<Biquad,4> sec; int count=0; float process(float x){for(int i=0;i<count;++i)x=sec[(size_t)i].process(x);return x;} void clear(){for(auto& s:sec)s.clear();} };
    std::array<std::array<Biquad,10>,2> graphic;
    std::array<std::array<Biquad,4>,2> peq;
    std::array<std::array<FilterBank,2>,2> filters;
    double sampleRate=44100.0;
    float bypassMix=1.f, graphicMix=1.f, peqMix=1.f, hpMix=0.f, lpMix=0.f;
    float smooth(float current,float target,float step) const { return current<target?std::min(target,current+step):std::max(target,current-step); }
    void updateCoefficients();
    static void setPeak(Biquad&,double,double,double,double);
    static void setShelf(Biquad&,double,double,double,bool);
    static void setButterworth(FilterBank&,bool,double,int,double);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Vintage560AudioProcessor)
};
