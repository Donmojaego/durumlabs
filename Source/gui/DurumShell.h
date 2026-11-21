#pragma once
#include "Skins.h"
#include "Assets.h"

namespace durum
{
// Dessine la scène à partir des calques PNG : fond, galette (5 images de dépliage),
// garniture, aluminium, écussons, fumée. Les contrôles sont des composants séparés posés par-dessus.
class DurumShell : public juce::Component
{
public:
    static constexpr int rootW = 820, rootH = 900;

    DurumShell();
    void setSkin (const Skin& k);
    // p : 0 = fermé … 4 = ouvert (position dans la suite d'images)
    void setAnim (float p, float breath, float hit);
    void addSmoke();
    void tickSmoke (float dt);

    static juce::Rectangle<int> closedUiRect() { return { 316, 170, 188, 384 }; }
    static juce::Rectangle<int> openUiRect()   { return { 110, 186, 600, 444 }; }

    void paint (juce::Graphics&) override;

private:
    const Assets* assets = nullptr;
    juce::String skinId { "gold_spice" };
    float P = 0, breath = 0, hit = 0;
    struct Puff { float x, y, dx, age; };
    std::vector<Puff> puffs;
    juce::Random rng;
};
} // namespace durum
