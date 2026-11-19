#include "DurumShell.h"

namespace durum
{
DurumShell::DurumShell()
{
    setInterceptsMouseClicks (false, false);
    buildFilling();
    buildFoil();
}

void DurumShell::setAnim (float o, float s, float b, float h)
{
    open = o; sheen = s; breath = b; hit = h; repaint();
}

juce::Rectangle<float> DurumShell::durumRect() const
{
    const float w = closedW + (openW - closedW) * open;
    return { ((float) rootW - w) * 0.5f, topY, w, height };
}

juce::Rectangle<int> DurumShell::panelRect() const
{
    auto d = durumRect();
    auto body = juce::Rectangle<float> (d.getX(), d.getY() + 96, d.getWidth(), d.getHeight() - 166);
    const float side = 20.0f + 28.0f * open;
    return body.withTrimmedLeft (side).withTrimmedRight (side).withTrimmedTop (26).withTrimmedBottom (56).toNearestInt();
}

void DurumShell::buildFilling()
{
    filling = juce::Image (juce::Image::ARGB, 800, 150, true);
    juce::Graphics g (filling);
    juce::Random r (7);
    // salade
    juce::Path sal; sal.startNewSubPath (0, 150); sal.lineTo (0, 95);
    for (float x = 0; x <= 800; x += 22) sal.quadraticTo (x + 11, 40 + r.nextFloat() * 30, x + 22, 80 + r.nextFloat() * 15);
    sal.lineTo (800, 150); sal.closeSubPath();
    g.setColour (juce::Colour (0xff5f9a2f)); g.fillPath (sal);
    g.setColour (juce::Colour (0xff8fca4a)); g.strokePath (sal, juce::PathStrokeType (3), juce::AffineTransform::translation (0, 6));
    // frites
    for (int i = 0; i < 22; ++i)
    {
        float x = 20 + r.nextFloat() * 760, y = 10 + r.nextFloat() * 30, h = 55 + r.nextFloat() * 30;
        auto tr = juce::AffineTransform::rotation (juce::degreesToRadians (-25.0f + r.nextFloat() * 50), x, 90);
        juce::Path f; f.addRoundedRectangle (x, y, 13, h, 3); f.applyTransform (tr);
        g.setColour (juce::Colour (0xffE9B44C)); g.fillPath (f);
        g.setColour (juce::Colour (0xffb9802a)); g.strokePath (f, juce::PathStrokeType (1.5f));
    }
    // viande
    const juce::uint32 meatC[] { 0xff7a3e1d, 0xff8c4a22, 0xff5e2d14 };
    for (int i = 0; i < 48; ++i)
    {
        float x = r.nextFloat() * 800, y = 55 + r.nextFloat() * 50, w = 26 + r.nextFloat() * 22;
        juce::Path m; m.addRoundedRectangle (x, y, w, w * 0.55f, 8);
        m.applyTransform (juce::AffineTransform::rotation (juce::degreesToRadians (-30.0f + r.nextFloat() * 60), x, y));
        g.setColour (juce::Colour (meatC[i % 3])); g.fillPath (m);
    }
    // tomates
    for (int i = 0; i < 9; ++i)
    {
        float x = 30 + r.nextFloat() * 740, y = 60 + r.nextFloat() * 35;
        g.setColour (juce::Colour (0xffd23a26)); g.fillEllipse (x - 22, y - 22, 44, 44);
        g.setColour (juce::Colour (0xffee5a3c)); g.fillEllipse (x - 15, y - 15, 30, 30);
        g.setColour (juce::Colour (0xfff5d16b)); g.fillEllipse (x - 7, y - 5, 5, 5); g.fillEllipse (x + 3, y + 1, 5, 5);
    }
    // oignons
    g.setColour (juce::Colour (0xff9b4a8c));
    for (int i = 0; i < 10; ++i)
    {
        float x = 20 + r.nextFloat() * 760, y = 60 + r.nextFloat() * 40;
        juce::Path a; a.addCentredArc (x, y, 16, 12, 0, -juce::MathConstants<float>::halfPi, juce::MathConstants<float>::halfPi, true);
        g.strokePath (a, juce::PathStrokeType (4));
    }
}

void DurumShell::buildFoil()
{
    const int W = 900, H = 116;
    foil = juce::Image (juce::Image::ARGB, W, H, true);
    juce::Graphics g (foil);
    juce::Random r (11);
    juce::Path clip; clip.startNewSubPath (0, 30);
    for (int x = 0; x <= W; x += 30) clip.lineTo ((float) x, (x / 30) % 2 ? 4.0f + r.nextFloat() * 12 : 22.0f + r.nextFloat() * 14);
    clip.lineTo ((float) W, (float) H); clip.lineTo (0, (float) H); clip.closeSubPath();
    g.reduceClipRegion (clip);
    const int cols = 26, rows = 5; const float cw = (float) W / cols, rh = (float) H / rows;
    std::vector<std::vector<juce::Point<float>>> p ((size_t) rows + 1, std::vector<juce::Point<float>> ((size_t) cols + 1));
    for (int y = 0; y <= rows; ++y) for (int x = 0; x <= cols; ++x)
        p[(size_t) y][(size_t) x] = { (float) x * cw + (r.nextFloat() - 0.5f) * cw * 0.7f, (float) y * rh + (r.nextFloat() - 0.5f) * rh * 0.7f };
    for (int y = 0; y < rows; ++y) for (int x = 0; x < cols; ++x)
    {
        auto a = p[(size_t) y][(size_t) x], b = p[(size_t) y][(size_t) x + 1], d = p[(size_t) y + 1][(size_t) x], e = p[(size_t) y + 1][(size_t) x + 1];
        for (int t = 0; t < 2; ++t)
        {
            juce::Path tri; tri.addTriangle (a, t ? e : b, t ? d : e);
            auto v = (juce::uint8) (140 + r.nextInt (95));
            g.setColour (juce::Colour (v, v, (juce::uint8) juce::jmin (255, v + 6))); g.fillPath (tri);
            g.setColour (juce::Colours::white.withAlpha (0.25f)); g.strokePath (tri, juce::PathStrokeType (0.6f));
        }
    }
}

void DurumShell::addSmoke()
{
    auto d = durumRect();
    for (int i = 0; i < 3; ++i)
        puffs.push_back ({ d.getCentreX() + (rng.nextFloat() - 0.5f) * 60, d.getBottom() - 20 - rng.nextFloat() * 30, (rng.nextFloat() - 0.5f) * 120, -0.12f * (float) i });
}

void DurumShell::tickSmoke (float dt)
{
    for (auto& p : puffs) p.age += dt;
    puffs.erase (std::remove_if (puffs.begin(), puffs.end(), [] (const Puff& p) { return p.age > 1.6f; }), puffs.end());
}

void DurumShell::paint (juce::Graphics& g)
{
    auto full = getLocalBounds().toFloat();
    g.setGradientFill (juce::ColourGradient (skin.bg1, full.getCentreX(), full.getHeight() * 0.2f, skin.bg2, full.getCentreX(), full.getHeight() * 1.1f, true));
    g.fillAll();

    auto d = durumRect();
    const float sc = 1.0f + breath + hit;
    juce::Graphics::ScopedSaveState state (g);
    g.addTransform (juce::AffineTransform::scale (sc, sc, d.getCentreX(), d.getCentreY()));

    auto tile = galetteTile (skin);
    auto galetteFill = [&] (const juce::Path& p)
    {
        g.setTiledImageFill (tile, 0, 0, 1.0f);
        g.fillPath (p);
    };

    // ombre portée
    g.setColour (juce::Colours::black.withAlpha (0.35f));
    g.fillEllipse (d.getX() + 10, d.getBottom() - 18, d.getWidth() - 20, 30);

    // garniture
    {
        juce::Graphics::ScopedSaveState s2 (g);
        juce::Path c; c.addRoundedRectangle (d.getX(), d.getY(), d.getWidth(), 150, 110, 110, true, true, false, false);
        g.reduceClipRegion (c);
        g.setOpacity (1.0f);
        g.drawImageAt (filling, (int) (d.getCentreX() - 400), (int) d.getY());
    }

    // rabats latéraux (visibles quand le durum s'ouvre)
    if (open > 0.01f)
    {
        g.setOpacity (1.0f);
        for (int side = 0; side < 2; ++side)
        {
            const float dir = side ? 1.0f : -1.0f;
            juce::Rectangle<float> fr (side ? d.getRight() - 84 : d.getX() - 6, d.getY() + 70, 90, d.getHeight() - 160);
            juce::Path p; p.addRoundedRectangle (fr, 40);
            p.applyTransform (juce::AffineTransform::rotation (dir * juce::degreesToRadians (3.0f * open), fr.getCentreX(), fr.getBottom())
                                  .translated (dir * 18.0f * open, 0));
            juce::Graphics::ScopedSaveState s3 (g);
            g.beginTransparencyLayer (open);
            galetteFill (p);
            g.setGradientFill (juce::ColourGradient (juce::Colour (0x00000000), fr.getCentreX(), fr.getY(), juce::Colour (0x553c1905), fr.getCentreX() + dir * 50, fr.getY(), false));
            g.fillPath (p);
            g.endTransparencyLayer();
        }
    }

    // corps de la galette
    auto body = juce::Rectangle<float> (d.getX(), d.getY() + 96, d.getWidth(), d.getHeight() - 166);
    juce::Path bp; bp.addRoundedRectangle (body.getX(), body.getY(), body.getWidth(), body.getHeight(), 46, 46, true, true, true, true);
    galetteFill (bp);
    {
        juce::Graphics::ScopedSaveState s4 (g);
        g.reduceClipRegion (bp);
        // bords arrondis (ombre interne)
        const auto shade = juce::Colour (0x5a46200a);
        g.setGradientFill (juce::ColourGradient (shade, body.getX(), 0, shade.withAlpha (0.0f), body.getX() + 34, 0, false)); g.fillRect (body);
        g.setGradientFill (juce::ColourGradient (shade, body.getRight(), 0, shade.withAlpha (0.0f), body.getRight() - 34, 0, false)); g.fillRect (body);
        g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.12f), 0, body.getY(), juce::Colours::white.withAlpha (0.0f), 0, body.getY() + 20, false)); g.fillRect (body);
        // plis du wrap fermé
        if (open < 0.99f)
        {
            g.setColour (juce::Colour (0xff5a280a).withAlpha (0.18f * (1.0f - open)));
            juce::Path f1, f2;
            f1.addTriangle (body.getX(), body.getY(), body.getCentreX(), body.getY() + 110, body.getX(), body.getY() + 160);
            f2.addTriangle (body.getRight(), body.getY(), body.getCentreX(), body.getY() + 110, body.getRight(), body.getY() + 160);
            g.fillPath (f1); g.fillPath (f2);
        }
        // reflet qui balaie pendant le déroulé
        if (sheen >= 0.0f && sheen <= 1.0f)
        {
            float x = body.getRight() - (body.getWidth() + 200) * sheen;
            g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.0f), x - 80, 0, juce::Colours::white.withAlpha (0.0f), x + 80, 0, false));
            juce::ColourGradient cg (juce::Colours::white.withAlpha (0.0f), x - 80, 0, juce::Colours::white.withAlpha (0.0f), x + 80, 0, false);
            cg.addColour (0.5, juce::Colours::white.withAlpha (0.22f * (1.0f - sheen)));
            g.setGradientFill (cg); g.fillRect (body);
        }
    }

    // aluminium
    {
        const float fw = d.getWidth() + 16, fy = d.getBottom() - 116;
        juce::Graphics::ScopedSaveState s5 (g);
        juce::Path fc; fc.addRoundedRectangle (d.getX() - 8, fy - 40, fw, 156, 0, 40, false, false, true, true);
        g.reduceClipRegion (fc);
        g.setOpacity (1.0f);
        g.drawImage (foil, (int) (d.getX() - 8), (int) fy, (int) fw, 116, (int) ((900 - fw) * 0.5f), 0, (int) fw, 116);
        juce::ColourGradient sh (juce::Colours::black.withAlpha (0.35f), d.getX() - 8, 0, juce::Colours::black.withAlpha (0.45f), d.getRight() + 8, 0, false);
        sh.addColour (0.3, juce::Colours::white.withAlpha (0.15f)); sh.addColour (0.55, juce::Colours::black.withAlpha (0.0f));
        g.setGradientFill (sh); g.fillRect (d.getX() - 8, fy, fw, 116.0f);
    }

    // fumée (Synthé Proute)
    for (auto& p : puffs)
    {
        if (p.age < 0) continue;
        float k = p.age / 1.6f, rad = 15.0f * (0.5f + k * 2.5f);
        float x = p.x + p.dx * k, y = p.y - 120 * k;
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xffaabe78).withAlpha (0.55f * (1 - k)), x, y, juce::Colour (0x00aabe78), x + rad, y, true));
        g.fillEllipse (x - rad, y - rad, rad * 2, rad * 2);
    }
}
} // namespace durum
