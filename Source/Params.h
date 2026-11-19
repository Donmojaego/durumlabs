#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "JuceCompat.h"

// Identifiants FIGÉS : ne jamais renommer (les projets enregistrés en dépendent).
namespace pid
{
    inline constexpr const char* instrument = "instrument";
    inline constexpr const char* sauce1 = "sauce1";
    inline constexpr const char* sauce2 = "sauce2";
    inline constexpr const char* dose1  = "dose1";
    inline constexpr const char* dose2  = "dose2";
    inline constexpr const char* meat   = "meat";
    inline constexpr const char* grainX = "grainX";
    inline constexpr const char* grainY = "grainY";
    inline constexpr const char* cook   = "cook";
    inline constexpr const char* spice  = "spice";
    inline constexpr const char* reverb = "reverb";
    inline constexpr const char* chorus = "chorus";
    inline constexpr const char* flanger = "flanger";
    inline constexpr const char* master = "master";
}

// Noms affichés (UTF-8) — les choix de paramètres restent en ASCII pour les hôtes.
inline const juce::StringArray& sauceLabels()
{
    static const juce::StringArray s { juce::String::fromUTF8 ("Aucune"), "Mayonnaise", "Ketchup",
                                       juce::String::fromUTF8 ("Brésilienne"), juce::String::fromUTF8 ("Samouraï") };
    return s;
}
inline const juce::StringArray& sauceLabelsUpper()
{
    static const juce::StringArray s { "AUCUNE", "MAYONNAISE", "KETCHUP", juce::String::fromUTF8 ("BRÉSILIENNE"), juce::String::fromUTF8 ("SAMOURAÏ") };
    return s;
}
inline const juce::StringArray& sauceRoles()
{
    static const juce::StringArray s { "", "Pad", "Basse", "Pluck", juce::String::fromUTF8 ("Synthé") };
    return s;
}
inline const juce::StringArray& meatLabels()
{
    static const juce::StringArray s { "Kefta", "Adana", "Pita", juce::String::fromUTF8 ("Végan") };
    return s;
}
inline const juce::StringArray& meatTaste()
{
    static const juce::StringArray s { "croustillant", juce::String::fromUTF8 ("épicé"), "moelleux", "son clean" };
    return s;
}
inline juce::Colour sauceColour (int i)
{
    static const juce::uint32 c[] { 0x00000000, 0xffF3E9C6, 0xffC8231B, 0xffE9B02F, 0xffE8692A };
    return juce::Colour (c[juce::jlimit (0, 4, i)]);
}
