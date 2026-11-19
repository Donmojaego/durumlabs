#pragma once
#include "Skins.h"

namespace durum
{
// Dessine la scène : fond, garniture, galette (fermée -> déroulée), rabats, aluminium, fumée.
class DurumShell : public juce::Component
{
public:
    static constexpr int rootW = 820, rootH = 870;
    static constexpr float closedW = 280, openW = 780, topY = 14, height = 720;

    DurumShell();
    void setSkin (const Skin& k) { skin = k; repaint(); }
    // open : 0 fermé -> 1 ouvert ; sheen : 0..1 passage du reflet pendant l'animation
    void setAnim (float openAmount, float sheenPos, float breath, float hit);
    void addSmoke();
    void tickSmoke (float dt);

    juce::Rectangle<float> durumRect() const;
    juce::Rectangle<int> panelRect() const;

    void paint (juce::Graphics&) override;

private:
    void buildFilling();
    void buildFoil();
    Skin skin = skins().front();
    float open = 0, sheen = -1, breath = 0, hit = 0;
    juce::Image filling, foil;
    struct Puff { float x, y, dx, age; };
    std::vector<Puff> puffs;
    juce::Random rng;
};
} // namespace durum
