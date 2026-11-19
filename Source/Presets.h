#pragma once
#include <juce_core/juce_core.h>
#include <vector>

// Presets d'usine (identiques au viewer web). Sauces : 0 aucune,1 mayo,2 ketchup,3 brésilienne,4 samouraï.
// Viandes : 0 kefta,1 adana,2 pita,3 végan.
struct DurumPreset
{
    const char* name; const char* inst; int s1, s2; float d1, d2; int meat; float gx, gy, cook; float rev, cho, fla;
};

inline const std::vector<DurumPreset>& factoryPresets()
{
    static const std::vector<DurumPreset> p {
        { "Belgian Dream", "pad_analog", 1, 0, .5f, .5f, 3, .5f, .5f, .5f, .45f, .35f, 0 },
        { "Spicy Lead", "lead", 4, 0, .5f, .5f, 1, .3f, .35f, .35f, .25f, .1f, .15f },
        { "Cartoon Boing", "piano_cartoon", 0, 0, .5f, .5f, 3, .5f, .5f, .5f, .2f, 0, 0 },
        { "Casio R\xc3\xa9" "cr\xc3\xa9", "casio", 3, 0, .5f, .5f, 3, .5f, .5f, .5f, .15f, .45f, 0 },
        { "Grand Piano Bruxelles", "piano_classic", 1, 0, .25f, .5f, 3, .5f, .5f, .5f, .38f, 0, 0 },
        { "Oud du Souk", "oud", 0, 0, .5f, .5f, 0, .2f, .2f, .25f, .32f, .1f, 0 },
        { "Ney Nocturne", "ney", 1, 0, .35f, .5f, 2, .5f, .7f, .3f, .6f, .2f, 0 },
        { "Qanun Lumi\xc3\xa8re", "qanun", 0, 0, .5f, .5f, 3, .5f, .5f, .5f, .4f, .2f, 0 },
        { "Pan Flute Sunrise", "pan_flute", 1, 0, .3f, .5f, 3, .5f, .5f, .5f, .5f, .15f, 0 },
        { "Moog Grill", "moog", 2, 0, .5f, .5f, 3, .5f, .5f, .5f, .15f, 0, .2f },
        { "Sub Samoura\xc3\xaf", "sub", 4, 0, .35f, .5f, 3, .5f, .5f, .5f, .05f, 0, 0 },
        { "Basse aux doigts", "bass_real", 2, 0, .3f, .5f, 3, .5f, .5f, .5f, .1f, 0, 0 },
        { "Guitare Terrasse", "guitar_ac", 0, 0, .5f, .5f, 3, .5f, .5f, .5f, .3f, .25f, 0 },
        { "\xc3\x89lectrique Frites", "guitar_el", 2, 0, .35f, .5f, 3, .5f, .5f, .5f, .2f, 0, .35f },
        { "Pluck Pita", "pluck", 3, 1, .4f, .3f, 2, .6f, .5f, .35f, .35f, .2f, 0 },
        { "Tribal Grill", "tribal_pad", 2, 0, .5f, .5f, 0, .4f, .3f, .4f, .4f, 0, .2f },
        { "Cloches d'or", "bells", 1, 0, .3f, .5f, 3, .5f, .5f, .5f, .55f, .15f, 0 },
        { "Marimba March\xc3\xa9", "marimba", 0, 0, .5f, .5f, 3, .5f, .5f, .5f, .25f, 0, 0 },
        { "Kalimba Sauce Blanche", "kalimba", 1, 0, .2f, .5f, 2, .5f, .6f, .25f, .4f, .2f, 0 },
        { "Darbouka Night", "darbouka", 0, 0, .5f, .5f, 3, .5f, .5f, .5f, .2f, 0, 0 },
        { "Tabla Masala", "tabla", 0, 0, .5f, .5f, 3, .5f, .5f, .5f, .22f, 0, 0 },
        { "Djemb\xc3\xa9 Dakar", "djembe", 0, 0, .5f, .5f, 3, .5f, .5f, .5f, .18f, 0, 0 },
        { "Arp Kebab", "arp", 2, 0, .3f, .5f, 3, .5f, .5f, .5f, .3f, 0, .15f },
        { "Riser Four \xc3\xa0 pain", "riser", 0, 0, .5f, .5f, 1, .7f, .4f, .3f, .5f, 0, .3f },
        { "Synth\xc3\xa9 Proute", "proute", 0, 0, .5f, .5f, 3, .5f, .5f, .5f, .15f, 0, 0 },
    };
    return p;
}
