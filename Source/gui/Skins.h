#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <map>
#include "../JuceCompat.h"
#include "Assets.h"

namespace durum
{
struct Skin
{
    juce::String id, label;
    juce::Colour base, panel, accent, metal, ink, spot, bg1, bg2;
};

inline const std::vector<Skin>& skins()
{
    using C = juce::Colour;
    static const std::vector<Skin> s {
        { "gold_spice",       juce::String::fromUTF8 ("Or épicé"),          C (0xffE4B36A), C (0xff571D1E), C (0xffD99423), C (0xffB98A4B), C (0xffF8E6C4), C (0xff7a3d12), C (0xff3a2622), C (0xff140d0c) },
        { "gourmet_cream",    juce::String::fromUTF8 ("Gourmet crème"),     C (0xffF0E2C9), C (0xff5C2630), C (0xffB86C38), C (0xffD0A16F), C (0xffF7EAD8), C (0xffa8743f), C (0xff6b5a4d), C (0xff2a211c) },
        { "pepper_sesame",    juce::String::fromUTF8 ("Poivre & sésame"),   C (0xff8a6e55), C (0xff201F1C), C (0xffB97845), C (0xffA9A39A), C (0xffEFE3D3), C (0xff1a120c), C (0xff2c2622), C (0xff0c0b0a) },
        { "electronic_night", juce::String::fromUTF8 ("Nuit électronique"), C (0xff4a3460), C (0xff171D2B), C (0xff43C4C2), C (0xffA47BC5), C (0xffE5ECF5), C (0xff7d5ba8), C (0xff211833), C (0xff06080e) },
    };
    return s;
}

inline const Skin& skinById (const juce::String& id)
{
    for (auto& k : skins()) if (k.id == id) return k;
    return skins().front();
}

// Galette : tuile 300x300 générée (taches de cuisson), mise en cache par skin.
inline juce::Image galetteTile (const Skin& k)
{
    static std::map<juce::String, juce::Image> cache;
    if (auto it = cache.find (k.id); it != cache.end()) return it->second;
    juce::Image img (juce::Image::ARGB, 300, 300, true);
    juce::Graphics g (img);
    g.fillAll (k.base);
    juce::Random r (42);
    for (int i = 0; i < 70; ++i)
    {
        float rad = 3.0f + r.nextFloat() * 10.0f, x = r.nextFloat() * 300, y = r.nextFloat() * 300;
        juce::ColourGradient cg (k.spot.withAlpha (0.55f * (0.35f + r.nextFloat() * 0.65f)), x, y, k.spot.withAlpha (0.0f), x + rad, y, true);
        g.setGradientFill (cg);
        g.fillEllipse (x - rad, y - rad * 0.8f, rad * 2, rad * 1.6f);
    }
    for (int i = 0; i < 90; ++i)
    {
        g.setColour (k.spot.withAlpha (0.2f + r.nextFloat() * 0.4f));
        float rad = 0.6f + r.nextFloat() * 1.2f;
        g.fillEllipse (r.nextFloat() * 300, r.nextFloat() * 300, rad * 2, rad * 2);
    }
    cache[k.id] = img;
    return img;
}

//==============================================================================
class DurumLAF : public juce::LookAndFeel_V4
{
public:
    void setSkin (const Skin& k)
    {
        skin = k;
        setColour (juce::ComboBox::backgroundColourId, juce::Colours::black.withAlpha (0.35f));
        setColour (juce::ComboBox::textColourId, k.ink);
        setColour (juce::ComboBox::outlineColourId, k.metal.withAlpha (0.6f));
        setColour (juce::ComboBox::arrowColourId, k.accent);
        setColour (juce::PopupMenu::backgroundColourId, juce::Colour (0xff1b1416));
        setColour (juce::PopupMenu::textColourId, juce::Colour (0xfff3e6d3));
        setColour (juce::PopupMenu::highlightedBackgroundColourId, k.accent);
        setColour (juce::PopupMenu::headerTextColourId, k.accent);
        setColour (juce::Slider::thumbColourId, k.accent);
        setColour (juce::Slider::trackColourId, k.accent);
        setColour (juce::Slider::backgroundColourId, juce::Colours::black.withAlpha (0.35f));
        setColour (juce::Label::textColourId, k.ink);
        setColour (juce::TextButton::buttonColourId, juce::Colours::black.withAlpha (0.3f));
        setColour (juce::TextButton::textColourOffId, k.ink);
        setColour (juce::TextButton::buttonOnColourId, k.accent);
    }
    const Skin& getSkin() const { return skin; }

    juce::Font getComboBoxFont (juce::ComboBox&) override { return juce::FontOptions (13.5f, juce::Font::bold); }
    juce::Font getPopupMenuFont() override { return juce::FontOptions (14.0f); }

    void drawComboBox (juce::Graphics& g, int w, int h, bool, int, int, int, int, juce::ComboBox&) override
    {
        auto r = juce::Rectangle<float> (0, 0, (float) w, (float) h).reduced (0.5f);
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xc0140404), 0, 0, juce::Colour (0xc0280a08), 0, (float) h, false));
        g.fillRoundedRectangle (r, 9);
        g.setColour (juce::Colour (0x99E7B04C)); g.drawRoundedRectangle (r, 9, 1);
        juce::Path p; float cx = (float) w - 14, cy = (float) h * 0.5f;
        p.addTriangle (cx - 4, cy - 3, cx + 4, cy - 3, cx, cy + 3);
        g.setColour (juce::Colour (0xffE7B04C)); g.fillPath (p);
    }
    void positionComboBoxText (juce::ComboBox& box, juce::Label& label) override
    {
        label.setBounds (8, 1, box.getWidth() - 34, box.getHeight() - 2);
        label.setFont (getComboBoxFont (box));
        label.setJustificationType (juce::Justification::centred);
    }

    void drawLinearSlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float, float, juce::Slider::SliderStyle, juce::Slider& s) override
    {
        const bool onLight = s.getProperties()["light"];
        float cy = (float) y + (float) h * 0.5f;
        g.setColour (onLight ? juce::Colour (0x334a1a0c) : juce::Colours::black.withAlpha (0.45f));
        g.fillRoundedRectangle ((float) x, cy - 2.5f, (float) w, 5, 2.5f);
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xff8a3a12), (float) x, cy, juce::Colour (0xfff0c060), pos, cy, false));
        g.fillRoundedRectangle ((float) x, cy - 2.5f, juce::jmax (0.0f, pos - (float) x), 5, 2.5f);
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xffffe2a0), pos - 3, cy - 3, juce::Colour (0xffa0602a), pos + 6, cy + 6, true));
        g.fillEllipse (pos - 7, cy - 7, 14, 14);
        g.setColour (juce::Colour (0xff4a1a0c)); g.drawEllipse (pos - 7, cy - 7, 14, 14, 1.2f);
    }

    // Les "gouttes" de la section Fluidité : anneau + image de goutte qui se remplit
    void drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float a0, float a1, juce::Slider& s) override
    {
        auto r = juce::Rectangle<float> ((float) x, (float) y, (float) w, (float) h);
        auto c = r.getCentre(); const float R = juce::jmin (r.getWidth(), r.getHeight()) * 0.45f;
        const int idx = juce::jlimit (0, 2, (int) s.getProperties()["drop"]);
        static const juce::uint32 fill[] { 0xffdfe9f2, 0xfff2b84e, 0xffd2622c };
        juce::Path bg; bg.addCentredArc (c.x, c.y, R, R, 0, a0, a1, true);
        g.setColour (juce::Colours::black.withAlpha (0.45f)); g.strokePath (bg, juce::PathStrokeType (7, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        g.setColour (juce::Colour (0x40E7B04C)); g.strokePath (bg, juce::PathStrokeType (2, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        const float ang = a0 + pos * (a1 - a0);
        if (pos > 0.002f)
        {
            juce::Path arc; arc.addCentredArc (c.x, c.y, R, R, 0, a0, ang, true);
            g.setGradientFill (juce::ColourGradient (juce::Colour (0xff8a3a12), c.x - R, c.y + R, juce::Colour (0xfff0c060), c.x + R, c.y - R, false));
            g.strokePath (arc, juce::PathStrokeType (5, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }
        const float kx = c.x + R * std::sin (ang), ky = c.y - R * std::cos (ang);
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xffffe2a0), kx - 3, ky - 3, juce::Colour (0xffa0602a), kx + 7, ky + 7, true));
        g.fillEllipse (kx - 7, ky - 7, 14, 14);
        g.setColour (juce::Colour (0xff4a1a0c)); g.drawEllipse (kx - 7, ky - 7, 14, 14, 1.2f);

        const auto& img = Assets::forSkin (skin.id).drops[(size_t) idx];
        const float dh = R * 1.15f, dw = dh * 200.0f / 260.0f;
        juce::Rectangle<float> dr (c.x - dw * 0.5f, c.y - dh * 0.55f, dw, dh);
        g.setOpacity (1.0f);
        g.drawImage (img, dr);
        {   // niveau de remplissage, découpé par la forme de la goutte
            juce::Graphics::ScopedSaveState ss (g);
            g.reduceClipRegion (img, juce::AffineTransform::scale (dw / (float) img.getWidth(), dh / (float) img.getHeight()).translated (dr.getX(), dr.getY()));
            const float lvl = dr.getBottom() - dr.getHeight() * pos;
            g.setColour (juce::Colour (fill[idx]).withAlpha (0.5f));
            g.fillRect (dr.getX(), lvl, dr.getWidth(), dr.getBottom() - lvl);
        }
    }

    void drawPopupMenuBackground (juce::Graphics& g, int w, int h) override
    {
        g.fillAll (findColour (juce::PopupMenu::backgroundColourId));
        g.setColour (skin.metal.withAlpha (0.5f)); g.drawRect (0, 0, w, h);
    }

private:
    Skin skin = skins().front();
};
} // namespace durum
