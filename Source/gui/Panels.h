#pragma once
#include "Skins.h"
#include "../PluginProcessor.h"

namespace durum
{
const Skin& currentSkin (const juce::Component&);
void drawLogo (juce::Graphics&, juce::Rectangle<float> icon, const Skin&);
void drawMeatIcon (juce::Graphics&, int meat, juce::Rectangle<float>);

//==============================================================================
class TabButton : public juce::Button
{
public:
    TabButton (const juce::String& name, int icon) : juce::Button (name), iconType (icon) { setClickingTogglesState (false); }
    void paintButton (juce::Graphics&, bool over, bool down) override;
private:
    int iconType;
};

class BowlButton : public juce::Button
{
public:
    explicit BowlButton (int sauceIndex) : juce::Button (sauceLabels()[sauceIndex]), sauce (sauceIndex) {}
    void paintButton (juce::Graphics&, bool over, bool down) override;
    int sauce;
};

class MeatButton : public juce::Button
{
public:
    explicit MeatButton (int m) : juce::Button (meatLabels()[m]), meat (m) {}
    void paintButton (juce::Graphics&, bool over, bool down) override;
    int meat;
};

//==============================================================================
class ComboPreview : public juce::Component
{
public:
    explicit ComboPreview (DurumLabsProcessor& p) : proc (p) {}
    void paint (juce::Graphics&) override;
private:
    DurumLabsProcessor& proc;
};

class SaucePanel : public juce::Component
{
public:
    explicit SaucePanel (DurumLabsProcessor&);
    void resized() override;
    void paint (juce::Graphics&) override;
private:
    DurumLabsProcessor& proc;
    juce::OwnedArray<BowlButton> bowls[2];
    juce::Slider dose[2];
    juce::Label doseLbl[2];
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> doseAtt[2];
    std::unique_ptr<juce::ParameterAttachment> sauceAtt[2];
    int sel[2] {};
    ComboPreview preview;
};

//==============================================================================
class GrainPad : public juce::Component
{
public:
    explicit GrainPad (DurumLabsProcessor&);
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void tick();
private:
    void setFrom (juce::Point<float>);
    DurumLabsProcessor& proc;
    std::unique_ptr<juce::ParameterAttachment> ax, ay;
    float gx = 0.5f, gy = 0.5f;
    struct Dot { float x, y, r, a; };
    std::vector<Dot> dots;
    juce::Random rng;
};

class ViandePanel : public juce::Component
{
public:
    explicit ViandePanel (DurumLabsProcessor&);
    void resized() override;
    void paint (juce::Graphics&) override;
    void tick() { pad.tick(); }
private:
    DurumLabsProcessor& proc;
    juce::OwnedArray<MeatButton> meats;
    std::unique_ptr<juce::ParameterAttachment> meatAtt;
    GrainPad pad;
    juce::Slider cook, spice;
    juce::Label cookL, spiceL;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> cookA, spiceA;
    int sel = 3;
};

//==============================================================================
class FluiditePanel : public juce::Component
{
public:
    explicit FluiditePanel (DurumLabsProcessor&);
    void resized() override;
    void paint (juce::Graphics&) override;
private:
    juce::Slider knobs[3];
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> att[3];
};

//==============================================================================
class BottomBar : public juce::Component
{
public:
    explicit BottomBar (DurumLabsProcessor&);
    void resized() override;
    void paint (juce::Graphics&) override;
    void setPresetName (const juce::String& n) { presetName = n; repaint(); }
    void setMidiState (bool learning, int lastCC);
    std::function<void (int)> onPresetStep;
    std::function<void()> onSettings, onBack;
private:
    DurumLabsProcessor& proc;
    juce::TextButton back { "Replier" }, midi { "MIDI" }, gear { juce::String::fromUTF8 ("Skins") };
    juce::ArrowButton prev { "prev", 0.5f, juce::Colour (0xff4a1a0c) }, next { "next", 0.0f, juce::Colour (0xff4a1a0c) };
    juce::Slider volume;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> volA;
    juce::String presetName, midiText;
};
} // namespace durum
