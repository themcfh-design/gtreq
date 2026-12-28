#pragma once
#include "PluginProcessor.h"

class Vintage560AudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit Vintage560AudioProcessorEditor(Vintage560AudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    struct Control { juce::Slider slider; juce::Label label; std::unique_ptr<Vintage560AudioProcessor::APVTS::SliderAttachment> attachment; };
    struct Choice { juce::ComboBox box; juce::Label label; std::unique_ptr<Vintage560AudioProcessor::APVTS::ComboBoxAttachment> attachment; };
    Vintage560AudioProcessor& proc;
    std::array<Control,10> graphic;
    std::array<Control,4> gain, freq;
    Control tune, output, saturation, hpFreq, lpFreq;
    Choice hpSlope, lpSlope, lfShape, hfShape, range, taper;
    juce::ToggleButton bypass {"BYPASS"}, graphicIn {"EQ IN"}, peqIn {"EQ IN"}, hpIn {"IN"}, lpIn {"IN"};
    std::unique_ptr<Vintage560AudioProcessor::APVTS::ButtonAttachment> bypassA, graphicA, peqA, hpA, lpA;
    void setupRotary(Control&,const juce::String&,const juce::String&,const juce::String&,double,double,double);
    void setupChoice(Choice&,const juce::String&,const juce::String&,const juce::StringArray&);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Vintage560AudioProcessorEditor)
};
