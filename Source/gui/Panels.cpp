#include "Panels.h"
#include "Assets.h"

namespace durum
{
const Skin& currentSkin (const juce::Component& c)
{
    if (auto* laf = dynamic_cast<DurumLAF*> (&c.getLookAndFeel())) return laf->getSkin();
    return skins().front();
}

static juce::Font font (float size, bool bold = false) { return juce::FontOptions (size, bold ? juce::Font::bold : juce::Font::plain); }

void drawLogo (juce::Graphics& g, juce::Rectangle<float> r, const Skin& k)
{
    // D monogramme du SVG (viewBox 80 15 150 150)
    auto tr = juce::AffineTransform::translation (-80, -15).scaled (r.getWidth() / 150.0f, r.getHeight() / 150.0f).translated (r.getX(), r.getY());
    const float sw = r.getWidth() / 150.0f;
    juce::Path d;
    d.startNewSubPath (91, 30); d.lineTo (91, 134);
    d.quadraticTo (91, 152, 109, 152); d.lineTo (152, 152);
    d.cubicTo (190, 152, 219, 123, 219, 84); d.cubicTo (219, 45, 190, 16, 152, 16);
    d.lineTo (109, 16); d.quadraticTo (91, 16, 91, 30); d.closeSubPath();
    g.setColour (k.accent);
    g.strokePath (d, juce::PathStrokeType (14 * sw, juce::PathStrokeType::curved, juce::PathStrokeType::rounded), tr);
    juce::Path bars;
    bars.startNewSubPath (92, 48); bars.lineTo (121, 66);
    bars.startNewSubPath (132, 93); bars.lineTo (132, 109);
    bars.startNewSubPath (155, 78); bars.lineTo (155, 124);
    bars.startNewSubPath (178, 88); bars.lineTo (178, 114);
    g.setColour (k.metal);
    g.strokePath (bars, juce::PathStrokeType (9 * sw, juce::PathStrokeType::curved, juce::PathStrokeType::rounded), tr);
}

void drawMeatIcon (juce::Graphics& g, int meat, juce::Rectangle<float> r)
{
    auto c = r.getCentre(); const float s = r.getWidth() / 40.0f;
    auto at = [&] (float x, float y) { return juce::Point<float> (r.getX() + x * s, r.getY() + y * s); };
    auto rot = juce::AffineTransform::rotation (-juce::MathConstants<float>::pi / 4, c.x, c.y);
    if (meat <= 1)
    {
        g.setColour (juce::Colour (0xffbbbbbb)); g.drawLine ({ at (4, 36), at (36, 4) }, 2 * s);
        if (meat == 0)
        {
            const juce::uint32 cols[] { 0xff7a3e1d, 0xff8c4a22, 0xff6a3418 };
            for (int i = 0; i < 3; ++i)
            {
                juce::Path e; auto p = at (13.0f + 8.0f * (float) i, 27.0f - 8.0f * (float) i);
                e.addEllipse (p.x - 7 * s, p.y - 4.5f * s, 14 * s, 9 * s);
                e.applyTransform (juce::AffineTransform::rotation (-juce::MathConstants<float>::pi / 4, p.x, p.y));
                g.setColour (juce::Colour (cols[i])); g.fillPath (e);
            }
        }
        else
        {
            juce::Path k; k.addRoundedRectangle (c.x - 17 * s, c.y - 4 * s, 34 * s, 8 * s, 4 * s); k.applyTransform (rot);
            g.setColour (juce::Colour (0xff8a3d1c)); g.fillPath (k);
            g.setColour (juce::Colour (0xffee2233));
            for (auto p : { at (16, 22), at (22, 17), at (26, 13) }) g.fillEllipse (p.x - 1.4f * s, p.y - 1.4f * s, 2.8f * s, 2.8f * s);
        }
    }
    else if (meat == 2)
    {
        juce::Path p; p.addPieSegment (r.reduced (5 * s).translated (0, 6 * s), -juce::MathConstants<float>::halfPi, juce::MathConstants<float>::halfPi, 0);
        g.setColour (juce::Colour (0xffE4B36A)); g.fillPath (p);
        g.setColour (juce::Colour (0xffa87533)); g.strokePath (p, juce::PathStrokeType (2 * s));
        g.setColour (juce::Colour (0xff7a3e1d)); g.drawLine ({ at (10, 25), at (30, 25) }, 4 * s);
    }
    else
    {
        const juce::uint32 cols[] { 0xff8a7a2a, 0xff7c6c22, 0xff9a8a35 };
        juce::Point<float> ps[] { at (13, 24), at (26, 24), at (20, 13) };
        for (int i = 0; i < 3; ++i) { g.setColour (juce::Colour (cols[i])); g.fillEllipse (ps[i].x - 7 * s, ps[i].y - 7 * s, 14 * s, 14 * s); }
    }
}

//==============================================================================
void TabButton::paintButton (juce::Graphics& g, bool over, bool)
{
    const auto& k = currentSkin (*this);
    const auto& A = Assets::forSkin (k.id);
    auto r = getLocalBounds().toFloat();
    const bool on = getToggleState();
    g.setOpacity (1.0f);
    g.drawImage (on ? A.tabActive : A.tabNormal, r.translated (0, over && ! on ? -1.0f : 0.0f));
    if (over) { g.setColour (juce::Colours::white.withAlpha (0.07f)); g.fillRoundedRectangle (r.reduced (4), r.getHeight() * 0.35f); }
    g.setFont (font (13, true));
    auto tw = juce::GlyphArrangement::getStringWidth (g.getCurrentFont(), getName());
    float x = r.getCentreX() - (tw + 26) * 0.5f, cy = r.getCentreY();
    auto txt = on ? juce::Colour (0xfffff8e6) : k.ink;
    // icône
    g.setColour (txt);
    juce::Path ic;
    if (iconType == 0)
    {
        ic.startNewSubPath (x + 8, cy - 8); ic.quadraticTo (x + 15, cy, x + 14, cy + 3);
        ic.addCentredArc (x + 8, cy + 3, 6, 6, 0, juce::MathConstants<float>::halfPi, juce::MathConstants<float>::pi * 1.5f, false); ic.closeSubPath();
        g.setColour (juce::Colour (0xffe33b1f)); g.fillPath (ic); g.setColour (txt);
    }
    else if (iconType == 1) { g.drawLine (x + 2, cy + 7, x + 15, cy - 7, 2); g.fillEllipse (x + 6, cy - 5, 7, 5); g.fillEllipse (x + 2, cy - 1, 7, 5); }
    else { for (int i = 0; i < 2; ++i) { juce::Path w; float yy = cy - 3 + 6 * (float) i; w.startNewSubPath (x, yy); w.quadraticTo (x + 4, yy - 4, x + 8, yy); w.quadraticTo (x + 12, yy + 4, x + 16, yy); g.strokePath (w, juce::PathStrokeType (2)); } }
    auto tr = juce::Rectangle<float> (x + 26, r.getY(), tw + 4, r.getHeight());
    g.setColour (juce::Colours::black.withAlpha (0.6f)); g.drawText (getName(), tr.translated (0, 1), juce::Justification::centredLeft);
    g.setColour (txt); g.drawText (getName(), tr, juce::Justification::centredLeft);
}

void BowlButton::paintButton (juce::Graphics& g, bool over, bool)
{
    const auto& k = currentSkin (*this);
    const auto& A = Assets::forSkin (k.id);
    auto r = getLocalBounds().toFloat().reduced (1);
    const bool on = getToggleState();
    if (on)
    {
        g.setGradientFill (juce::ColourGradient (juce::Colour (0x48E7B04C), r.getCentreX(), r.getCentreY(), juce::Colour (0x00E7B04C), r.getRight(), r.getCentreY(), true));
        g.fillRoundedRectangle (r, 10);
        g.setColour (juce::Colour (0xbfE7B04C)); g.drawRoundedRectangle (r, 10, 1.2f);
    }
    else if (over) { g.setColour (juce::Colours::white.withAlpha (0.05f)); g.fillRoundedRectangle (r, 10); }
    const float s = juce::jmin (r.getWidth(), r.getHeight() - 14) * 1.3f;
    g.setOpacity (1.0f);
    g.drawImage (A.sauces[(size_t) sauce], { r.getCentreX() - s * 0.5f, r.getY() - s * 0.14f - (over ? 2.0f : 0.0f), s, s });
    g.setColour (k.ink); g.setFont (font (10.5f, true));
    g.drawText (sauceLabelsUpper()[sauce], r.removeFromBottom (14), juce::Justification::centred);
}

void MeatButton::paintButton (juce::Graphics& g, bool over, bool)
{
    const auto& k = currentSkin (*this);
    const auto& A = Assets::forSkin (k.id);
    auto r = getLocalBounds().toFloat().reduced (1);
    const bool on = getToggleState();
    g.setColour (on ? juce::Colour (0x24E7B04C) : juce::Colours::white.withAlpha (over ? 0.07f : 0.03f)); g.fillRoundedRectangle (r, 10);
    if (on) { g.setColour (juce::Colour (0xccE7B04C)); g.drawRoundedRectangle (r, 10, 1.2f); }
    const float s = r.getHeight() + 10;
    g.setOpacity (1.0f);
    g.drawImage (A.meats[(size_t) meat], { r.getX() - 6, r.getCentreY() - s * 0.5f, s, s });
    auto tr = r.withTrimmedLeft (s - 8);
    g.setColour (k.ink); g.setFont (font (12, true));
    g.drawText (getName(), tr.withTrimmedBottom (r.getHeight() * 0.48f), juce::Justification::bottomLeft);
    g.setColour (k.ink.withAlpha (0.65f)); g.setFont (font (9.5f));
    g.drawText (meatTaste()[meat], tr.withTrimmedTop (r.getHeight() * 0.54f), juce::Justification::topLeft);
}

//==============================================================================
void ComboPreview::paint (juce::Graphics& g)
{
    const auto& k = currentSkin (*this);
    const auto& A = Assets::forSkin (k.id);
    auto b = getLocalBounds().toFloat();
    float R = juce::jmin (b.getWidth(), b.getHeight() - 18) * 0.5f - 3;
    juce::Point<float> c (b.getCentreX(), b.getY() + R + 3);
    juce::Path disc; disc.addEllipse (c.x - R, c.y - R, R * 2, R * 2);
    juce::StringArray names;
    {
        juce::Graphics::ScopedSaveState s (g);
        g.reduceClipRegion (disc);
        g.setOpacity (1.0f);
        g.drawImage (A.frames[4], (int) (c.x - R), (int) (c.y - R), (int) (R * 2), (int) (R * 2), 560, 520, 440, 440);
        for (int i = 0; i < 2; ++i)
        {
            const int sc = proc.sauce (i);
            if (sc == 0) continue;
            names.add (sauceLabels()[sc]);
            juce::Path w;
            for (int t = 0; t <= 50; ++t)
            {
                float u = (float) t / 50.0f, px = c.x - R * 0.8f + u * R * 1.6f;
                float py = c.y + (i ? 0.14f : -0.14f) * R + std::sin (u * juce::MathConstants<float>::pi * 3 + (i ? juce::MathConstants<float>::pi : 0)) * R * 0.38f * (i ? -1.0f : 1.0f);
                t ? w.lineTo (px, py) : w.startNewSubPath (px, py);
            }
            const auto st = juce::PathStrokeType (R * (0.06f + proc.dose (i) * 0.13f), juce::PathStrokeType::curved, juce::PathStrokeType::rounded);
            g.setColour (juce::Colours::black.withAlpha (0.3f)); g.strokePath (w, st, juce::AffineTransform::translation (0, 2));
            g.setColour (sauceColour (sc)); g.strokePath (w, st);
        }
    }
    g.setColour (juce::Colour (0xffC9963F)); g.drawEllipse (c.x - R, c.y - R, R * 2, R * 2, 2.5f);
    g.setColour (k.ink); g.setFont (font (10.5f));
    g.drawFittedText (names.isEmpty() ? juce::String ("Instrument seul") : names.joinIntoString (" + "),
                      juce::Rectangle<int> (0, (int) (c.y + R + 3), getWidth(), 15), juce::Justification::centred, 1);
}

SaucePanel::SaucePanel (DurumLabsProcessor& p) : proc (p), preview (p)
{
    addAndMakeVisible (preview);
    for (int i = 0; i < 2; ++i)
    {
        for (int s = 1; s <= 4; ++s)
        {
            auto* b = bowls[i].add (new BowlButton (s));
            addAndMakeVisible (b);
            b->onClick = [this, i, s] { sauceAtt[i]->setValueAsCompleteGesture ((float) (sel[i] == s ? 0 : s)); };
        }
        sauceAtt[i] = std::make_unique<juce::ParameterAttachment> (*proc.apvts.getParameter (i ? pid::sauce2 : pid::sauce1),
            [this, i] (float v) { sel[i] = (int) v; for (auto* b : bowls[i]) b->setToggleState (b->sauce == sel[i], juce::dontSendNotification); preview.repaint(); repaint(); });
        sauceAtt[i]->sendInitialUpdate();
        dose[i].setSliderStyle (juce::Slider::LinearHorizontal);
        dose[i].setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        dose[i].onValueChange = [this] { preview.repaint(); };
        addAndMakeVisible (dose[i]);
        doseAtt[i] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, i ? pid::dose2 : pid::dose1, dose[i]);
        doseLbl[i].setText ("Dose", juce::dontSendNotification); doseLbl[i].setFont (font (11));
        addAndMakeVisible (doseLbl[i]);
    }
}

void SaucePanel::paint (juce::Graphics& g)
{
    const auto& k = currentSkin (*this);
    const int h = getHeight() / 2;
    for (int i = 0; i < 2; ++i)
    {
        auto r = juce::Rectangle<int> (0, i * h, getWidth() - 130, 16);
        g.setColour (k.metal); g.setFont (font (10.5f, true));
        g.drawText ("SAUCE " + juce::String (i + 1), r, juce::Justification::left);
        g.setColour (k.ink.withAlpha (0.8f)); g.setFont (font (10.5f));
        g.drawText (sel[i] ? juce::String::fromUTF8 ("· + ") + sauceRoles()[sel[i]] : juce::String::fromUTF8 ("· vide"), r.withTrimmedLeft (62), juce::Justification::left);
    }
}

void SaucePanel::resized()
{
    const int w = getWidth() - 130, h = getHeight() / 2;
    preview.setBounds (w + 10, 0, 120, getHeight());
    for (int i = 0; i < 2; ++i)
    {
        auto r = juce::Rectangle<int> (0, i * h, w, h);
        auto head = r.removeFromTop (16);
        auto doseArea = head.removeFromRight (190);
        doseLbl[i].setBounds (doseArea.removeFromLeft (36));
        dose[i].setBounds (doseArea);
        const int bw = r.getWidth() / 4;
        for (int s = 0; s < 4; ++s) bowls[i][s]->setBounds (r.getX() + s * bw, r.getY() + 2, bw, r.getHeight() - 4);
    }
}

//==============================================================================
GrainPad::GrainPad (DurumLabsProcessor& p) : proc (p)
{
    ax = std::make_unique<juce::ParameterAttachment> (*proc.apvts.getParameter (pid::grainX), [this] (float v) { gx = v; repaint(); });
    ay = std::make_unique<juce::ParameterAttachment> (*proc.apvts.getParameter (pid::grainY), [this] (float v) { gy = v; repaint(); });
    ax->sendInitialUpdate(); ay->sendInitialUpdate();
    setMouseCursor (juce::MouseCursor::CrosshairCursor);
}

void GrainPad::setFrom (juce::Point<float> p)
{
    ax->setValueAsPartOfGesture (juce::jlimit (0.0f, 1.0f, p.x / (float) getWidth()));
    ay->setValueAsPartOfGesture (juce::jlimit (0.0f, 1.0f, p.y / (float) getHeight()));
}
void GrainPad::mouseDown (const juce::MouseEvent& e) { ax->beginGesture(); ay->beginGesture(); setFrom (e.position); }
void GrainPad::mouseDrag (const juce::MouseEvent& e) { setFrom (e.position); }
void GrainPad::mouseUp (const juce::MouseEvent&) { ax->endGesture(); ay->endGesture(); }

void GrainPad::tick()
{
    const int meat = (int) proc.apvts.getRawParameterValue (pid::meat)->load();
    const float cook = proc.apvts.getRawParameterValue (pid::cook)->load();
    static const float dens[] { 45, 28, 14, 0 };
    if (meat != 3)
    {
        int n = (int) (dens[meat] * (0.5f + cook) / 15.0f) + (proc.level.load() > 0.02f ? 2 : 0);
        for (int i = 0; i < n; ++i)
            dots.push_back ({ gx + (rng.nextFloat() * 2 - 1) * 0.12f * (0.3f + gx), 0.1f + rng.nextFloat() * 0.8f, 2 + (1 - gy) * 8, 1 });
    }
    for (auto& d : dots) d.a -= 0.05f;
    dots.erase (std::remove_if (dots.begin(), dots.end(), [] (const Dot& d) { return d.a <= 0; }), dots.end());
    repaint();
}

void GrainPad::paint (juce::Graphics& g)
{
    const auto& k = currentSkin (*this);
    auto b = getLocalBounds().toFloat();
    const float W = b.getWidth(), H = b.getHeight();
    g.setColour (juce::Colour (0x8c080101)); g.fillRoundedRectangle (b, 10);
    const int meat = (int) proc.apvts.getRawParameterValue (pid::meat)->load();
    // dessin de la viande, déformé par la position du point
    {
        juce::Graphics::ScopedSaveState s (g);
        auto c = b.getCentre();
        g.addTransform (juce::AffineTransform::shear ((gx - 0.5f) * 0.7f, 0).scaled (0.85f + (1 - gy) * 0.5f, 0.65f + gy * 0.7f).translated (c.x, c.y));
        g.setOpacity (0.32f);
        g.drawImage (Assets::forSkin (k.id).meats[(size_t) meat], { -85, -85, 170, 170 });
    }
    g.setColour (juce::Colour (0x24E7B04C));
    for (int i = 1; i < 10; ++i) g.drawVerticalLine ((int) (W * (float) i / 10), 0, H);
    for (int i = 1; i < 5; ++i) g.drawHorizontalLine ((int) (H * (float) i / 5), 0, W);
    // forme d'onde
    juce::Path wave; const int sw = proc.scopeWrite.load();
    for (int i = 0; i < (int) W; ++i)
    {
        float v = proc.scope[(sw + (int) ((float) i / W * DurumLabsProcessor::scopeSize)) % DurumLabsProcessor::scopeSize];
        float y = H * 0.5f - v * H * 0.45f;
        i ? wave.lineTo ((float) i, y) : wave.startNewSubPath (0, y);
    }
    g.setColour (juce::Colour (0xffF08A3A)); g.strokePath (wave, juce::PathStrokeType (1.8f));
    for (auto& d : dots) { g.setColour (juce::Colour (0xfff6c46a).withAlpha (d.a * 0.8f)); g.fillEllipse (d.x * W - d.r, d.y * H - d.r, d.r * 2, d.r * 2); }
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xffffe2a0), gx * W - 3, gy * H - 3, juce::Colour (0xffb0602a), gx * W + 9, gy * H + 9, true)); g.fillEllipse (gx * W - 9, gy * H - 9, 18, 18);
    g.setColour (juce::Colour (0xff4a1a0c)); g.drawEllipse (gx * W - 9, gy * H - 9, 18, 18, 2);
    static const float smin[] { .025f, .05f, .12f, .1f }, smax[] { .12f, .24f, .45f, .1f };
    g.setColour (k.ink.withAlpha (0.7f)); g.setFont (font (11));
    g.drawText (meat == 3 ? juce::String::fromUTF8 ("Végan : son clean, pas de granulaire")
                          : meatLabels()[meat] + " - grains " + juce::String (juce::roundToInt ((smin[meat] + (smax[meat] - smin[meat]) * (1 - gy)) * 1000)) + " ms",
                10, 4, (int) W - 20, 16, juce::Justification::left);
    g.setColour (juce::Colour (0x73E7B04C)); g.drawRoundedRectangle (b.reduced (0.5f), 10, 1);
}

ViandePanel::ViandePanel (DurumLabsProcessor& p) : proc (p), pad (p)
{
    for (int m = 0; m < 4; ++m)
    {
        auto* b = meats.add (new MeatButton (m));
        addAndMakeVisible (b);
        b->onClick = [this, m] { meatAtt->setValueAsCompleteGesture ((float) m); };
    }
    meatAtt = std::make_unique<juce::ParameterAttachment> (*proc.apvts.getParameter (pid::meat),
        [this] (float v) { sel = (int) v; for (auto* b : meats) b->setToggleState (b->meat == sel, juce::dontSendNotification); pad.repaint(); });
    meatAtt->sendInitialUpdate();
    addAndMakeVisible (pad);
    for (auto* s : { &cook, &spice }) { s->setSliderStyle (juce::Slider::LinearHorizontal); s->setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0); addAndMakeVisible (*s); }
    cookL.setText ("Cuisson", juce::dontSendNotification); spiceL.setText (juce::String::fromUTF8 ("Épices"), juce::dontSendNotification);
    for (auto* l : { &cookL, &spiceL }) { l->setFont (font (11)); addAndMakeVisible (*l); }
    cookA = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, pid::cook, cook);
    spiceA = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, pid::spice, spice);
}

void ViandePanel::paint (juce::Graphics& g)
{
    g.setColour (currentSkin (*this).ink.withAlpha (0.6f)); g.setFont (font (10.5f));
    g.drawText (juce::String::fromUTF8 ("Glisse sur la grille : gauche/droite = position des grains, haut/bas = taille des grains."),
                getLocalBounds().removeFromBottom (14).withTrimmedLeft (128), juce::Justification::left);
}

void ViandePanel::resized()
{
    auto r = getLocalBounds();
    auto left = r.removeFromLeft (118);
    const int bh = (left.getHeight() - 9) / 4;
    for (int i = 0; i < 4; ++i) meats[i]->setBounds (left.getX(), left.getY() + i * (bh + 3), left.getWidth(), bh);
    r.removeFromLeft (10);
    r.removeFromBottom (16);
    auto row = r.removeFromBottom (24);
    auto half = row.getWidth() / 2;
    auto a = row.removeFromLeft (half).withTrimmedRight (8), b = row.withTrimmedLeft (8);
    cookL.setBounds (a.removeFromLeft (56)); cook.setBounds (a);
    spiceL.setBounds (b.removeFromLeft (50)); spice.setBounds (b);
    r.removeFromBottom (6);
    pad.setBounds (r);
}

//==============================================================================
FluiditePanel::FluiditePanel (DurumLabsProcessor& p)
{
    const char* ids[] { pid::reverb, pid::chorus, pid::flanger };
    const juce::uint32 cols[] { 0xffcfe9ff, 0xfff2c14e, 0xfff0a3a3 };
    for (int i = 0; i < 3; ++i)
    {
        auto& k = knobs[i];
        k.setSliderStyle (juce::Slider::RotaryVerticalDrag);
        k.setRotaryParameters (juce::degreesToRadians (-140.0f), juce::degreesToRadians (140.0f), true);
        k.setTextBoxStyle (juce::Slider::TextBoxBelow, true, 70, 18);
        k.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (cols[i]));
        k.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        k.setMouseDragSensitivity (180);
        k.getProperties().set ("drop", i);
        k.setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xffF8E6C4));
        addAndMakeVisible (k);
        att[i] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (p.apvts, ids[i], k);
    }
}

void FluiditePanel::paint (juce::Graphics& g)
{
    const auto& k = currentSkin (*this);
    const char* names[] { "REVERB", "CHORUS", "FLANGER" };
    const char* subs[] { "salle", "largeur", "tourbillon" };
    const int w = getWidth() / 3;
    for (int i = 0; i < 3; ++i)
    {
        g.setColour (juce::Colour (0xffE7B04C)); g.setFont (font (12, true));
        g.drawText (names[i], i * w, 0, w, 16, juce::Justification::centred);
        g.setColour (k.ink.withAlpha (0.55f)); g.setFont (font (10));
        g.drawText (subs[i], i * w, getHeight() - 13, w, 13, juce::Justification::centred);
    }
}

void FluiditePanel::resized()
{
    const int w = getWidth() / 3;
    for (int i = 0; i < 3; ++i) knobs[i].setBounds (i * w + 10, 18, w - 20, getHeight() - 32);
}

//==============================================================================
BottomBar::BottomBar (DurumLabsProcessor& p) : proc (p)
{
    for (auto* b : std::initializer_list<juce::Component*> { &back, &prev, &next, &midi, &gear }) addAndMakeVisible (*b);
    back.onClick = [this] { if (onBack) onBack(); };
    prev.onClick = [this] { if (onPresetStep) onPresetStep (-1); };
    next.onClick = [this] { if (onPresetStep) onPresetStep (1); };
    gear.onClick = [this] { if (onSettings) onSettings(); };
    midi.setTooltip ("MIDI Learn : clique, touche un controle du plugin, puis tourne un bouton de ton controleur");
    midi.onClick = [this] { proc.midiLearn = ! proc.midiLearn.load(); setMidiState (proc.midiLearn.load(), proc.lastLearned.load()); };
    volume.setSliderStyle (juce::Slider::LinearHorizontal);
    volume.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    volume.getProperties().set ("light", true);
    addAndMakeVisible (volume);
    volA = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, pid::master, volume);
    const juce::Colour ink (0xff4a1a0c);
    for (auto* b : { &midi, &gear })
    {
        b->setColour (juce::TextButton::buttonColourId, ink.withAlpha (0.1f));
        b->setColour (juce::TextButton::textColourOffId, ink);
        b->setColour (juce::ComboBox::outlineColourId, juce::Colours::transparentBlack);
    }
    back.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff7a2a12));
    back.setColour (juce::TextButton::textColourOffId, juce::Colour (0xfffff4dc));
}

void BottomBar::setMidiState (bool learning, int lastCC)
{
    auto txt = learning ? juce::String ("Touche un bouton") : lastCC >= 0 ? "CC " + juce::String (lastCC) + " OK" : juce::String();
    if (txt == midiText && midi.getToggleState() == learning) return;
    midi.setToggleState (learning, juce::dontSendNotification);
    midi.setColour (juce::TextButton::buttonColourId, learning ? juce::Colour (0xffa8461c) : juce::Colour (0x1a4a1a0c));
    midi.setColour (juce::TextButton::textColourOffId, learning ? juce::Colours::white : juce::Colour (0xff4a1a0c));
    midiText = txt;
    resized();
    repaint();
}

void BottomBar::paint (juce::Graphics& g)
{
    auto r = getLocalBounds().toFloat().reduced (0.5f);
    g.setColour (juce::Colours::black.withAlpha (0.35f)); g.fillRoundedRectangle (r.translated (0, 3), 12);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xfff6e6c4), 0, r.getY(), juce::Colour (0xffe3c792), 0, r.getBottom(), false));
    g.fillRoundedRectangle (r, 12);
    g.setColour (juce::Colour (0xffb98a4b)); g.drawRoundedRectangle (r, 12, 1);
    const juce::Colour ink (0xff4a1a0c);
    g.setColour (ink.withAlpha (0.6f)); g.setFont (font (11, true));
    g.drawText ("PRESET", back.getRight() + 10, 0, 52, getHeight(), juce::Justification::centredLeft);
    g.setColour (ink); g.setFont (font (12.5f, true));
    g.drawText (presetName, prev.getRight() + 6, 0, next.getX() - prev.getRight() - 12, getHeight(), juce::Justification::centred, true);
    g.setFont (font (11, true)); g.drawText ("Vol.", volume.getX() - 30, 0, 28, getHeight(), juce::Justification::centredRight);
    if (midiText.isNotEmpty()) { g.setFont (font (11)); g.drawText (midiText, midi.getX() - 98, 0, 92, getHeight(), juce::Justification::centredRight); }
}

void BottomBar::resized()
{
    auto r = getLocalBounds().reduced (6, 5);
    back.setBounds (r.removeFromLeft (84));
    r.removeFromLeft (62);
    prev.setBounds (r.removeFromLeft (26).withSizeKeepingCentre (12, 12));
    auto presetArea = r.removeFromLeft (150);
    next.setBounds (presetArea.removeFromRight (26).withSizeKeepingCentre (12, 12));
    gear.setBounds (r.removeFromRight (54));
    r.removeFromRight (6);
    midi.setBounds (r.removeFromRight (48));
    r.removeFromRight (midiText.isNotEmpty() ? 96 : 4);
    r.removeFromLeft (34);
    volume.setBounds (r.withSizeKeepingCentre (juce::jmin (130, r.getWidth()), r.getHeight()));
}
} // namespace durum
