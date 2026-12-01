#pragma once
#include "Skins.h"

namespace durum
{
// Petit sélecteur de skin (bulle à côté de la barre) : 4 pastilles rondes, le durum reste visible et change en direct.
class SkinPicker : public juce::Component
{
public:
    std::function<void (const juce::String&)> onSkin;
    std::function<void (bool)> onHit, onSmoke;
    std::function<void()> onLicence;

    SkinPicker (const juce::String& current, bool hit, bool smoke, bool licenceConfigured = false, bool licensed = true, juce::String copyright = {})
        : selected (current), licConfigured (licenceConfigured), licOk (licensed), copy (std::move (copyright))
    {
        addAndMakeVisible (licBtn);
        licBtn.setColour (juce::TextButton::buttonColourId, juce::Colour (0xffd9a24f));
        licBtn.setColour (juce::TextButton::textColourOffId, juce::Colour (0xff3a0e10));
        licBtn.setEnabled (licConfigured);
        licBtn.onClick = [this] { if (onLicence) onLicence(); };
        for (auto* t : { &hitBox, &smokeBox })
        {
            addAndMakeVisible (*t);
            t->setColour (juce::ToggleButton::textColourId, juce::Colour (0xffF8E6C4));
            t->setColour (juce::ToggleButton::tickColourId, juce::Colour (0xffE7B04C));
            t->setColour (juce::ToggleButton::tickDisabledColourId, juce::Colour (0xffb98a4b));
        }
        hitBox.setToggleState (hit, juce::dontSendNotification);
        smokeBox.setToggleState (smoke, juce::dontSendNotification);
        hitBox.onClick = [this] { if (onHit) onHit (hitBox.getToggleState()); };
        smokeBox.onClick = [this] { if (onSmoke) onSmoke (smokeBox.getToggleState()); };
        setSize (292, 232);
    }

    void paint (juce::Graphics& g) override
    {
        g.setColour (juce::Colour (0xffE7B04C)); g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
        g.drawText (juce::String::fromUTF8 ("SKIN \xc2\xb7 R\xc3\x89GLAGES"), 12, 6, 200, 14, juce::Justification::left);
        const auto& all = skins();
        for (int i = 0; i < (int) all.size(); ++i)
        {
            const auto& k = all[(size_t) i];
            auto r = swatch (i);
            const bool on = k.id == selected, over = i == hover;
            auto c = r.getCentre(); const float R = r.getWidth() * 0.5f;
            if (on) { g.setColour (juce::Colour (0x55E7B04C)); g.fillEllipse (r.expanded (5)); }
            g.setColour (juce::Colours::black.withAlpha (0.45f)); g.fillEllipse (r.translated (0, 2));
            // anneau métal, écusson, galette au centre
            g.setGradientFill (juce::ColourGradient (k.metal.brighter (0.4f), c.x, r.getY(), k.metal.darker (0.5f), c.x, r.getBottom(), false));
            g.fillEllipse (r);
            g.setGradientFill (juce::ColourGradient (k.panel.brighter (0.25f), c.x, r.getY(), k.panel.darker (0.4f), c.x, r.getBottom(), false));
            g.fillEllipse (r.reduced (R * 0.12f));
            auto core = r.reduced (R * 0.34f);
            g.setGradientFill (juce::ColourGradient (k.base.brighter (0.2f), core.getX(), core.getY(), k.base.darker (0.25f), core.getRight(), core.getBottom(), false));
            g.fillEllipse (core);
            juce::Random rnd (i + 3);
            g.setColour (k.spot.withAlpha (0.55f));
            for (int s = 0; s < 6; ++s)
            {
                const float a = rnd.nextFloat() * juce::MathConstants<float>::twoPi, d = rnd.nextFloat() * core.getWidth() * 0.32f, sz = 2.0f + rnd.nextFloat() * 2.5f;
                g.fillEllipse (c.x + d * std::cos (a) - sz * 0.5f, c.y + d * std::sin (a) - sz * 0.5f, sz, sz);
            }
            g.setColour (on ? juce::Colour (0xffffe2a0) : over ? juce::Colour (0xccE7B04C) : juce::Colour (0x66000000));
            g.drawEllipse (r, on ? 2.0f : 1.2f);
            g.setColour (on ? juce::Colour (0xffF8E6C4) : juce::Colour (0xb3F8E6C4));
            g.setFont (juce::FontOptions (10.0f, on ? juce::Font::bold : juce::Font::plain));
            g.drawFittedText (k.label, juce::Rectangle<int> ((int) r.getX() - 8, (int) r.getBottom() + 5, (int) r.getWidth() + 16, 24), juce::Justification::centredTop, 2);
        }
        g.setColour (juce::Colour (0x40E7B04C)); g.drawHorizontalLine (102, 12, (float) getWidth() - 12);
        g.drawHorizontalLine (156, 12, (float) getWidth() - 12);
        g.setColour (juce::Colour (0xffE7B04C)); g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
        g.drawText ("LICENCE", 12, 162, 100, 14, juce::Justification::left);
        g.setColour (juce::Colour (0xe6F8E6C4)); g.setFont (juce::FontOptions (12.0f));
        g.drawText (! licConfigured ? juce::String ("Version libre (licence pas encore active)") : licOk ? juce::String::fromUTF8 ("Licence activée") : juce::String::fromUTF8 ("Licence non activée"),
                    12, 178, 180, 18, juce::Justification::left, true);
        g.setColour (juce::Colour (0x99F8E6C4)); g.setFont (juce::FontOptions (10.0f));
        g.drawText (copy, 12, 206, getWidth() - 24, 14, juce::Justification::left, true);
    }

    void resized() override
    {
        hitBox.setBounds (8, 106, getWidth() - 16, 22);
        smokeBox.setBounds (8, 128, getWidth() - 16, 22);
        licBtn.setBounds (getWidth() - 100, 176, 88, 22);
    }

    void mouseMove (const juce::MouseEvent& e) override { const int h = hit (e.position); if (h != hover) { hover = h; repaint(); } }
    void mouseExit (const juce::MouseEvent&) override { hover = -1; repaint(); }
    void mouseUp (const juce::MouseEvent& e) override
    {
        const int h = hit (e.position);
        if (h < 0) return;
        selected = skins()[(size_t) h].id;
        repaint();
        if (onSkin) onSkin (selected);
    }

private:
    juce::Rectangle<float> swatch (int i) const { return { 18.0f + (float) i * 68.0f, 26.0f, 50.0f, 50.0f }; }
    int hit (juce::Point<float> p) const { for (int i = 0; i < 4; ++i) if (swatch (i).expanded (6).contains (p)) return i; return -1; }

    juce::String selected;
    bool licConfigured = false, licOk = true; juce::String copy;
    juce::TextButton licBtn { "Activer..." };
    int hover = -1;
    juce::ToggleButton hitBox { "Le durum vibre quand on joue" }, smokeBox { juce::String::fromUTF8 ("Fumée sur le Synthé Proute") };
};
} // namespace durum
