#pragma once
#include <juce_core/juce_core.h>
#include <vector>

// Presets d'usine. Sauces : 0 aucune,1 mayo,2 ketchup,3 brésilienne,4 samouraï. Viandes : 0 kefta,1 adana,2 pita,3 végan.
// Ordre figé : les 25 premiers presets (v0.1–v0.4) gardent leur place ; viennent ensuite 4 presets par instrument.
struct DurumPreset
{
    juce::String name, inst; int s1, s2; float d1, d2; int meat; float gx, gy, cook; float rev, cho, fla;
};

const std::vector<DurumPreset>& factoryPresets();
int firstPresetForInstrument (const juce::String& instId);
