#include "DurumShell.h"

namespace durum
{
DurumShell::DurumShell()
{
    setInterceptsMouseClicks (false, false);
    setSkin (skins().front());
}

void DurumShell::setSkin (const Skin& k) { assets = &Assets::forSkin (k.id); repaint(); }

void DurumShell::setAnim (float p, float b, float h) { P = p; breath = b; hit = h; repaint(); }

void DurumShell::addSmoke()
{
    for (int i = 0; i < 3; ++i)
        puffs.push_back ({ 410.0f + (rng.nextFloat() - 0.5f) * 80, 650.0f + (rng.nextFloat() - 0.5f) * 40, (rng.nextFloat() - 0.5f) * 140, -0.12f * (float) i });
}

void DurumShell::tickSmoke (float dt)
{
    for (auto& p : puffs) p.age += dt;
    puffs.erase (std::remove_if (puffs.begin(), puffs.end(), [] (const Puff& p) { return p.age > 1.6f; }), puffs.end());
}

static juce::Rectangle<float> frameRect (int i)
{
    // image fermée : 1120 px de large (centrée) ; les autres : 1560 px -> boîte 780 x 720
    return i == 0 ? juce::Rectangle<float> (130, 60, 560, 720) : juce::Rectangle<float> (20, 60, 780, 720);
}

void DurumShell::paint (juce::Graphics& g)
{
    const auto& A = *assets;
    g.setOpacity (1.0f);
    g.drawImage (A.fond, getLocalBounds().toFloat(), juce::RectanglePlacement::fillDestination);

    const float sc = 1.0f + breath + hit;
    juce::Graphics::ScopedSaveState state (g);
    g.addTransform (juce::AffineTransform::scale (sc, sc, 410, 420));

    const int i = juce::jlimit (0, 3, (int) std::floor (P));
    const float f = juce::jlimit (0.0f, 1.0f, P - (float) i);
    const float vw = galetteVisibleWidth[i] + (galetteVisibleWidth[i + 1] - galetteVisibleWidth[i]) * f;
    const float open = P / 4.0f;

    // ombre au sol
    {
        const float w = vw + 60;
        g.setGradientFill (juce::ColourGradient (juce::Colours::black.withAlpha (0.55f), 410, 775, juce::Colours::transparentBlack, 410 + w * 0.5f, 775, true));
        g.fillEllipse (410 - w * 0.5f, 752, w, 46);
    }

    // galette : fondu enchaîné entre deux images voisines
    const float fs = juce::jlimit (0.0f, 1.0f, (f - 0.25f) / 0.5f);
    g.setOpacity (1.0f);
    g.drawImage (A.frames[(size_t) i], frameRect (i));
    if (fs > 0.0f && P < 4.0f)
    {
        g.setOpacity (fs);
        g.drawImage (A.frames[(size_t) i + 1], frameRect (i + 1));
    }

    // garniture
    {
        const float cw = juce::jmin (620.0f, vw * 1.08f), gw = cw / 0.5975f, gh = juce::jmin (gw * 0.2f, 150.0f);
        g.setOpacity (1.0f);
        g.drawImage (A.garniture, { 410 - gw * 0.5f, 150 - gh, gw, gh });
    }
    // aluminium (quart bas)
    {
        const float ah = 175.0f - 35.0f * open, aw = vw + 18;
        g.setOpacity (1.0f);
        g.drawImage (A.alu, { 410 - aw * 0.5f, 782 - ah, aw, ah });
    }
    // écussons
    const float ec = juce::jlimit (0.0f, 1.0f, 1.0f - P / 1.1f), eo = juce::jlimit (0.0f, 1.0f, (P - 2.7f) / 1.1f);
    if (ec > 0)
    {
        g.setOpacity (ec);
        g.drawImage (A.ecuClosed, { 292, 140, 236, 470 });
    }
    if (eo > 0)
    {
        const float s = 0.92f + 0.08f * eo;
        juce::Rectangle<float> r (62, 128, 696, 528);
        g.setOpacity (eo);
        g.drawImage (A.ecuOpen, r.withSizeKeepingCentre (r.getWidth() * s, r.getHeight() * s));
    }
    g.setOpacity (1.0f);

    // fumée (Synthé Proute)
    for (auto& p : puffs)
    {
        if (p.age < 0) continue;
        const float k = p.age / 1.6f, rad = 17.0f * (0.5f + k * 2.5f), x = p.x + p.dx * k, y = p.y - 130 * k;
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xffaabe78).withAlpha (0.6f * (1 - k)), x, y, juce::Colour (0x00aabe78), x + rad, y, true));
        g.fillEllipse (x - rad, y - rad, rad * 2, rad * 2);
    }
}
} // namespace durum
