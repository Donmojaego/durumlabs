#include "DurumShell.h"

namespace durum
{
DurumShell::DurumShell()
{
    setInterceptsMouseClicks (false, false);
    setSkin (skins().front());
}

void DurumShell::setSkin (const Skin& k) { skinId = k.id; assets = &Assets::forSkin (k.id); repaint(); }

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
    {   // halo d'ambiance propre au skin derrière le durum
        juce::Colour glow = skinId == "gourmet_cream" ? juce::Colour (0x55fff0d6) : skinId == "pepper_sesame" ? juce::Colour (0x38b0aaa0)
                          : skinId == "electronic_night" ? juce::Colour (0x6043c4c2) : juce::Colour (0x50ff9a3c);
        g.setGradientFill (juce::ColourGradient (glow, 410, 380, glow.withAlpha (0.0f), 410, 860, true));
        g.fillRect (getLocalBounds());
        if (skinId == "electronic_night")
        {
            g.setGradientFill (juce::ColourGradient (juce::Colour (0x40a47bc5), 120, 120, juce::Colour (0x00a47bc5), 520, 120, true));
            g.fillRect (getLocalBounds());
        }
    }

    const float sc = 1.0f + breath + hit;
    juce::Graphics::ScopedSaveState state (g);
    if (P > 0.0f && P < 4.0f) g.setImageResamplingQuality (juce::Graphics::lowResamplingQuality);   // fluidité pendant le mouvement
    g.addTransform (juce::AffineTransform::scale (sc, sc, 410, 420));

    // Déroulé continu : la galette ouverte s'enroule de chaque côté autour d'un rouleau virtuel.
    const float t4 = juce::jlimit (0.0f, 1.0f, P / 4.0f);
    const float u = t4 < 0.5f ? 4 * t4 * t4 * t4 : 1 - std::pow (-2 * t4 + 2, 3.0f) / 2;
    constexpr float R = 136.0f, HALF = 390.0f, CX = 410.0f, Y0 = 60.0f, H = 720.0f;
    const float flat = HALF * u, rollLen = HALF - flat, th = rollLen / R;
    const float ext = flat + (th >= juce::MathConstants<float>::halfPi ? R : R * std::sin (th));
    const float vw = 2.0f * ext;
    const float open = u;

    // ombre au sol
    {
        const float w = vw + 60;
        g.setGradientFill (juce::ColourGradient (juce::Colours::black.withAlpha (0.55f), 410, 775, juce::Colours::transparentBlack, 410 + w * 0.5f, 775, true));
        g.fillEllipse (410 - w * 0.5f, 752, w, 46);
    }

    g.setOpacity (1.0f);
    if (u >= 0.999f)
    {
        g.drawImage (A.frames[4], frameRect (4));
    }
    else if (u > 0.001f)
    {
        const auto& top = A.shades[Assets::numShades - 1];
        // partie à plat
        if (flat > 0.5f)
            g.drawImage (top, (int) (CX - flat), (int) Y0, (int) (2 * flat), (int) H, (int) (390 - flat), 0, (int) (2 * flat), 720);
        // ombre du rouleau sur la partie plate
        for (int side = -1; side <= 1; side += 2)
        {
            if (flat < 1 || rollLen < 1) continue;
            const float xs = CX + (float) side * flat;
            g.setGradientFill (juce::ColourGradient (juce::Colour (0x73280c00), xs, 0, juce::Colour (0x00280c00), xs - (float) side * 40, 0, false));
            g.fillRect (juce::Rectangle<float> (juce::jmin (xs, xs - (float) side * 40), Y0 + 40, 40, H - 80));
        }
        // parties enroulées : bandes de 2 px peintes de l'arrière vers l'avant
        const float ds = 2.0f;
        for (int side = -1; side <= 1; side += 2)
            for (float a = 0; a < rollLen; a += ds)
            {
                const float s = flat + a, t0 = a / R, t1 = (a + ds) / R;
                const float x0 = CX + (float) side * (flat + R * std::sin (t0)), x1 = CX + (float) side * (flat + R * std::sin (t1));
                const float c = std::cos ((t0 + t1) * 0.5f);
                float light = std::abs (c);
                light = c < 0 ? 0.55f + 0.45f * light : 0.25f + 0.6f * light;
                const int k = juce::jlimit (0, Assets::numShades - 1, juce::roundToInt (light * (float) (Assets::numShades - 1)));
                const float dx = juce::jmin (x0, x1), w = juce::jmax (0.6f, std::abs (x1 - x0)) + 0.4f;
                const int srcX = juce::jlimit (0, 780 - (int) ds, side > 0 ? (int) (390 + s) : (int) (390 - s - ds));
                const auto& src = c < 0 ? A.shadesUnder[(size_t) k] : A.shades[(size_t) k];   // dessus du rouleau = dessous cuit de la galette
                g.drawImage (src.getClippedImage ({ srcX, 0, (int) ds, 720 }), { dx, Y0, w, H }, juce::RectanglePlacement::stretchToFit);
            }
        // bord libre posé sur le rouleau : ombre douce + liseré clair
        for (int side = -1; side <= 1; side += 2)
        {
            if (rollLen < 2 || th <= juce::MathConstants<float>::halfPi) continue;  // bord posé sur le rouleau seulement
            const float tip = CX + (float) side * (flat + R * std::sin (th));
            const float dir = -(float) side * (th > juce::MathConstants<float>::halfPi ? 1.0f : -1.0f);
            g.setGradientFill (juce::ColourGradient (juce::Colour (0x80320f02), tip, 0, juce::Colour (0x00320f02), tip + dir * 26, 0, false));
            g.fillRect (juce::Rectangle<float> (juce::jmin (tip, tip + dir * 26), Y0 + 40, 26, H - 80));
            g.setColour (juce::Colour (0x59ffecc8));
            g.fillRect (juce::Rectangle<float> (tip - (float) side * 1.2f - 0.6f, Y0 + 40, 1.2f, H - 80));
        }
    }
    // image « fermée » d'origine par-dessus au tout début du déroulé
    if (u < 0.1f)
    {
        g.setOpacity (1.0f - u / 0.1f);
        g.drawImage (A.frames[0], frameRect (0));
        g.setOpacity (1.0f);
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
    // écussons : le fermé se retire au début, l'ouvert apparaît sur la partie déjà déroulée
    const float ec = juce::jlimit (0.0f, 1.0f, 1.0f - u / 0.22f), eo = juce::jlimit (0.0f, 1.0f, (u - 0.55f) / 0.3f);
    if (ec > 0)
    {
        const float s = 1.0f - 0.06f * (1.0f - ec);
        juce::Rectangle<float> r (292, 140, 236, 470);
        g.setOpacity (ec);
        g.drawImage (A.ecuClosed, r.withSizeKeepingCentre (r.getWidth() * s, r.getHeight() * s));
    }
    if (eo > 0)
    {
        const float s = 0.96f + 0.04f * juce::jlimit (0.0f, 1.0f, (u - 0.55f) / 0.45f);
        juce::Rectangle<float> r (62, 128, 696, 528);
        juce::Graphics::ScopedSaveState clip (g);
        g.reduceClipRegion (juce::Rectangle<float> (CX - flat - 10, 0, 2 * flat + 20, 900).toNearestInt());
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
