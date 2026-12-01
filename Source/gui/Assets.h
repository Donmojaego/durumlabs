#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <array>

namespace durum
{
// Calques PNG du skin (fournis pour "Or épicé" ; teintés pour les autres skins en attendant leurs PNG).
struct Assets
{
    juce::Image fond, garniture, alu, ecuClosed, ecuOpen, tabNormal, tabActive;
    std::array<juce::Image, 5> frames;   // fermée, dépliage 01-03, ouverte
    std::array<juce::Image, 5> sauces;   // index 1..4 utilisés
    std::array<juce::Image, 4> meats;
    std::array<juce::Image, 3> drops;    // reverb, chorus, flanger
    static constexpr int numShades = 10;
    std::array<juce::Image, numShades> shades;      // galette ouverte (dessus) 780x720, éclairée de sombre à clair (animation)
    std::array<juce::Image, numShades> shadesUnder; // dessous de la galette (face visible sur le rouleau)

    static const Assets& forSkin (const juce::String& skinId);
    static void clearCache();   // à appeler quand le dernier éditeur se ferme (évite de détruire des images après JUCE)
};

// Largeur visible de la galette dans chaque image (px écran, design 1x)
inline constexpr float galetteVisibleWidth[5] { 272, 284, 542, 668, 780 };
} // namespace durum
