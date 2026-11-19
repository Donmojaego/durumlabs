#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <map>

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

    juce::Font getComboBoxFont (juce::ComboBox&) override { return juce::FontOptions (14.0f, juce::Font::bold); }
    juce::Font getPopupMenuFont() override { return juce::FontOptions (14.0f); }

    void drawComboBox (juce::Graphics& g, int w, int h, bool, int, int, int, int, juce::ComboBox&) override
    {
        auto r = juce::Rectangle<float> (0, 0, (float) w, (float) h).reduced (0.5f);
        g.setColour (juce::Colours::black.withAlpha (0.35f)); g.fillRoundedRectangle (r, 10);
        g.setColour (skin.metal.withAlpha (0.6f)); g.drawRoundedRectangle (r, 10, 1);
        juce::Path p; float cx = (float) w - 16, cy = (float) h * 0.5f;
        p.addTriangle (cx - 5, cy - 3, cx + 5, cy - 3, cx, cy + 4);
        g.setColour (skin.accent); g.fillPath (p);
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
        g.setColour (onLight ? juce::Colours::black.withAlpha (0.18f) : juce::Colours::white.withAlpha (0.12f));
        g.fillRoundedRectangle ((float) x, cy - 3, (float) w, 6, 3);
        g.setColour (onLight ? skin.panel : skin.accent);
        g.fillRoundedRectangle ((float) x, cy - 3, pos - (float) x, 6, 3);
        g.setColour (onLight ? skin.accent : skin.metal);
        g.fillEllipse (pos - 7, cy - 7, 14, 14);
        g.setColour (juce::Colours::white.withAlpha (0.6f)); g.drawEllipse (pos - 7, cy - 7, 14, 14, 1.5f);
    }

    // Les "gouttes" de la section Fluidité
    void drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float a0, float a1, juce::Slider& s) override
    {
        auto r = juce::Rectangle<float> ((float) x, (float) y, (float) w, (float) h);
        auto c = r.getCentre(); float R = juce::jmin (r.getWidth(), r.getHeight()) * 0.45f;
        juce::Colour drop = s.findColour (juce::Slider::rotarySliderFillColourId);
        juce::Path bg; bg.addCentredArc (c.x, c.y, R, R, 0, a0, a1, true);
        g.setColour (juce::Colours::white.withAlpha (0.12f)); g.strokePath (bg, juce::PathStrokeType (5, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        float ang = a0 + pos * (a1 - a0);
        if (pos > 0.001f)
        {
            juce::Path arc; arc.addCentredArc (c.x, c.y, R, R, 0, a0, ang, true);
            g.setColour (skin.accent); g.strokePath (arc, juce::PathStrokeType (5, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }
        g.setColour (skin.metal);
        g.fillEllipse (c.x + R * std::sin (ang) - 6, c.y - R * std::cos (ang) - 6, 12, 12);

        // goutte
        float dw = R * 0.95f, dh = R * 1.35f;
        juce::Path d;
        float top = c.y - dh * 0.55f, bot = c.y + dh * 0.45f;
        d.startNewSubPath (c.x, top);
        d.cubicTo (c.x + dw * 0.25f, top + dh * 0.3f, c.x + dw * 0.5f, c.y, c.x + dw * 0.5f, c.y + dh * 0.12f);
        d.cubicTo (c.x + dw * 0.5f, bot, c.x - dw * 0.5f, bot, c.x - dw * 0.5f, c.y + dh * 0.12f);
        d.cubicTo (c.x - dw * 0.5f, c.y, c.x - dw * 0.25f, top + dh * 0.3f, c.x, top);
        d.closeSubPath();
        g.setColour (juce::Colours::white.withAlpha (0.07f)); g.fillPath (d);
        {
            juce::Graphics::ScopedSaveState ss (g);
            g.reduceClipRegion (d);
            float lvl = bot - (bot - top) * (0.05f + pos * 0.9f);
            g.setColour (drop.withAlpha (0.8f)); g.fillRect (c.x - dw, lvl, dw * 2, bot - lvl + 2);
        }
        g.setColour (drop); g.strokePath (d, juce::PathStrokeType (2));
        g.setColour (juce::Colours::white.withAlpha (0.45f)); g.fillEllipse (c.x - dw * 0.22f, c.y - dh * 0.05f, dw * 0.12f, dh * 0.2f);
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
