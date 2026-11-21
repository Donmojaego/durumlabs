#pragma once
#include <juce_audio_utils/juce_audio_utils.h>

namespace durum
{
// Touches ivoire / ébène dessinées à la main, touche enfoncée dorée.
class DurumKeys : public juce::MidiKeyboardComponent
{
public:
    explicit DurumKeys (juce::MidiKeyboardState& s) : juce::MidiKeyboardComponent (s, horizontalKeyboard)
    {
        setScrollButtonsVisible (false);
        setAvailableRange (24, 108);
        setBlackNoteLengthProportion (0.6f);
        setColour (keySeparatorLineColourId, juce::Colours::transparentBlack);
        setColour (shadowColourId, juce::Colours::transparentBlack);
        setColour (upDownButtonBackgroundColourId, juce::Colours::transparentBlack);
        setOpaque (false);
    }

    void drawWhiteNote (int note, juce::Graphics& g, juce::Rectangle<float> area, bool isDown, bool isOver, juce::Colour, juce::Colour) override
    {
        auto r = area.reduced (0.5f, 0).withTrimmedTop (isDown ? 1.0f : 0.0f);
        juce::Path p; p.addRoundedRectangle (r.getX(), r.getY(), r.getWidth(), r.getHeight(), 5, 5, false, false, true, true);
        juce::ColourGradient cg (isDown ? juce::Colour (0xfff2c57c) : juce::Colour (0xffe9dfcd), 0, r.getY(),
                                 isDown ? juce::Colour (0xffe9a24a) : juce::Colour (0xffe6d7bd), 0, r.getBottom(), false);
        cg.addColour (0.12, isDown ? juce::Colour (0xffffe2a6) : juce::Colour (0xfffffdf6));
        cg.addColour (0.80, isDown ? juce::Colour (0xffeeac58) : juce::Colour (0xfff6eee0));
        g.setGradientFill (cg); g.fillPath (p);
        // lèvre avant
        g.setColour (isDown ? juce::Colour (0xffc07a2a) : juce::Colour (0xffd7c3a2));
        g.fillRect (r.withTop (r.getBottom() - (isDown ? 3.0f : 6.0f)).reduced (1.0f, 0));
        if (isOver && ! isDown) { g.setColour (juce::Colour (0x18E7B04C)); g.fillPath (p); }
        g.setColour (juce::Colour (0x47461f0a)); g.drawVerticalLine ((int) r.getRight(), r.getY(), r.getBottom());
        if (note % 12 == 0)
        {
            g.setColour (isDown ? juce::Colour (0xff5a2a0c) : juce::Colour (0xff9a7c5c));
            g.setFont (juce::FontOptions (9.5f, juce::Font::bold));
            g.drawText ("C" + juce::String (note / 12 - 1), r.withTrimmedBottom (9).removeFromBottom (14), juce::Justification::centred);
        }
    }

    void drawBlackNote (int, juce::Graphics& g, juce::Rectangle<float> area, bool isDown, bool isOver, juce::Colour) override
    {
        auto r = area.reduced (0.5f, 0);
        g.setColour (juce::Colours::black.withAlpha (0.55f)); g.fillRoundedRectangle (r.translated (0, 3), 3);
        juce::Path p; p.addRoundedRectangle (r.getX(), r.getY(), r.getWidth(), r.getHeight(), 3, 3, false, false, true, true);
        juce::ColourGradient cg (isDown ? juce::Colour (0xff7a3a12) : juce::Colour (0xff0e0807), 0, r.getY(),
                                 isDown ? juce::Colour (0xffe09a42) : juce::Colour (0xff140c0b), 0, r.getBottom(), false);
        if (! isDown) { cg.addColour (0.7, juce::Colour (0xff2c1f1c)); cg.addColour (0.88, juce::Colour (0xff3b2a26)); }
        g.setGradientFill (cg); g.fillPath (p);
        auto hl = r.reduced (r.getWidth() * 0.22f, 0).withTrimmedTop (4).withHeight (r.getHeight() * 0.65f);
        g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (isOver ? 0.22f : 0.15f), 0, hl.getY(), juce::Colours::white.withAlpha (0.0f), 0, hl.getBottom(), false));
        g.fillRoundedRectangle (hl, 2);
    }
};

// Tiroir bordeaux et or qui contient le clavier et les boutons d'octave.
class KeyboardDrawer : public juce::Component
{
public:
    explicit KeyboardDrawer (juce::MidiKeyboardState& s) : keys (s)
    {
        addAndMakeVisible (keys);
        for (auto* b : { &up, &down })
        {
            addAndMakeVisible (*b);
            b->setColour (juce::TextButton::buttonColourId, juce::Colour (0xffd9a24f));
            b->setColour (juce::TextButton::textColourOffId, juce::Colour (0xff3a0e10));
        }
        up.onClick = [this] { setOctave (octave + 1); };
        down.onClick = [this] { setOctave (octave - 1); };
        setOctave (4);
    }

    void setOctave (int o)
    {
        octave = juce::jlimit (2, 6, o);
        keys.setLowestVisibleKey (octave * 12);
        repaint();
    }

    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat();
        juce::Path p; p.addRoundedRectangle (r.getX(), r.getY(), r.getWidth(), r.getHeight() + 20, 18, 18, true, true, false, false);
        g.setColour (juce::Colours::black.withAlpha (0.4f)); g.fillPath (p, juce::AffineTransform::translation (0, -4));
        juce::ColourGradient cg (juce::Colour (0xff5a1a1c), 0, 0, juce::Colour (0xff2a090b), 0, r.getBottom(), false);
        cg.addColour (0.55, juce::Colour (0xff3a0e10));
        g.setGradientFill (cg); g.fillPath (p);
        g.setColour (juce::Colour (0xffb98a4b)); g.strokePath (p, juce::PathStrokeType (1.0f));
        g.setGradientFill (juce::ColourGradient (juce::Colour (0x00e7b04c), 18, 0, juce::Colour (0x00e7b04c), r.getRight() - 18, 0, false));
        juce::ColourGradient line (juce::Colour (0x00e7b04c), 18, 0, juce::Colour (0x00e7b04c), r.getRight() - 18, 0, false);
        line.addColour (0.5, juce::Colour (0x99e7b04c));
        g.setGradientFill (line); g.fillRect (18.0f, 4.0f, r.getWidth() - 36, 2.0f);
        // lit des touches (feutre rouge)
        auto bed = keys.getBounds().toFloat().expanded (0, 5).withTrimmedBottom (5);
        g.setColour (juce::Colour (0xff120405)); g.fillRoundedRectangle (bed, 4);
        g.setColour (juce::Colour (0xff8f1f1f)); g.fillRect (bed.withHeight (3));
        g.setColour (juce::Colour (0xffE7B04C)); g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
        g.drawText ("C" + juce::String (octave - 1), up.getX(), up.getBottom() + 2, up.getWidth(), 14, juce::Justification::centred);
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced (14, 12);
        auto col = r.removeFromLeft (36);
        up.setBounds (col.getX() + 1, col.getCentreY() - 30, 34, 24);
        down.setBounds (col.getX() + 1, col.getCentreY() + 8, 34, 24);
        r.removeFromLeft (10);
        keys.setBounds (r.withTrimmedTop (5));
        keys.setKeyWidth ((float) keys.getWidth() / 15.0f);
        keys.setLowestVisibleKey (octave * 12);
    }

    DurumKeys keys;

private:
    juce::TextButton up { "+" }, down { "-" };
    int octave = 4;
};
} // namespace durum
