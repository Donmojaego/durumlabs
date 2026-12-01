#pragma once
#include <juce_core/juce_core.h>
#include <vector>
#include <array>
#include <cmath>
#include "SampleBank.h"

namespace durum
{
enum class Wave { Sine, Saw, Square, Tri };
enum class Special { None, Arp, Riser, Proute, Perc };

struct OscDef { Wave w = Wave::Sine; float ratio = 1.0f, detune = 0.0f, gain = 0.0f; };
struct Partial { float ratio, gain, decay; };

// Recette de synthèse d'un instrument (identique au viewer web).
struct Recipe
{
    juce::String id, name, cat;
    std::vector<OscDef> osc;
    std::vector<Partial> partials;
    float a = 0.005f, d = 0.3f, s = 0.8f, r = 0.2f;
    bool filt = false; float fCut = 2000, fEnv = 0, fQ = 0.7f, fDec = 0.3f; bool fourPole = false;
    float noise = 0, noiseBp = 1, noiseQ = 1, chiff = 0;
    float vibRate = 0, vibDepth = 0, vibDelay = 0;
    float pitchAmt = 0, pitchTime = 0.05f;
    float drive = 0; bool crush = false, formant = false;
    float tremRate = 0, tremDepth = 0;
    float ksDecay = 0, ksBright = 0, thump = 0, hammer = 0;
    float wobRate = 0, wobDepth = 0;
    Special special = Special::None; int perc = 0;
    int sampleSet = -1;          // >= 0 : instrument joué par la banque de samples
};

const std::vector<Recipe>& recipes();
int recipeIndex (const juce::String& id);
juce::StringArray instrumentNamesAscii();

// Sauce -> couche ajoutée (index de recette + transposition)
struct SauceLayer { int recipe = -1; int semis = 0; };
SauceLayer sauceLayer (int sauce);

//==============================================================================
// Petit filtre TPT state-variable (LP / BP)
struct SVF
{
    float ic1 = 0, ic2 = 0, g = 0, k = 1, a1 = 0, a2 = 0, a3 = 0;
    void set (float fc, float q, float sr)
    {
        fc = juce::jlimit (20.0f, sr * 0.45f, fc);
        g = std::tan (juce::MathConstants<float>::pi * fc / sr); k = 1.0f / juce::jmax (0.3f, q);
        a1 = 1.0f / (1.0f + g * (g + k)); a2 = g * a1; a3 = g * a2;
    }
    void reset() { ic1 = ic2 = 0; }
    inline void tick (float x, float& lp, float& bp)
    {
        float v3 = x - ic2, v1 = a1 * ic1 + a2 * v3, v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2 * v1 - ic1; ic2 = 2 * v2 - ic2; lp = v2; bp = v1;
    }
};

//==============================================================================
// Générateur d'une couche sonore (une recette jouée à une note).
class LayerGen
{
public:
    void prepare (double sampleRate);
    void start (const Recipe& rc, int midiNote, float velocity, float gain, const SampleBank* bank = nullptr);
    void release();
    void kill() { active = false; }
    bool isActive() const { return active; }
    float tick();

private:
    float osc (Wave w, float& ph, float inc);
    float noiseSample() { return rng.nextFloat() * 2.0f - 1.0f; }
    void perc (float& out);

    const Recipe* rc = nullptr;
    double sr = 44100.0;
    bool active = false, released = false;
    float freq = 440, vel = 1, gain = 1, t = 0;
    // enveloppe
    float env = 0, envTarget = 0; int stage = 0; // 0 att,1 dec/sus,2 rel
    // oscillateurs
    std::array<float, 6> phase {}, pDecay {}, pCoef {}, detMul {};
    float lfoPh = 0, tremPh = 0, amPh = 0, wobPh = 0;
    SVF f1, f2, nf, fm[3];
    int ctr = 0; float cutNow = 0;
    // corde pincée
    const SampleBank::Zone* zone = nullptr; double spos = 0, srate = 1; float slp = 0, slpCoef = 1;
    std::vector<float> ks; int ksW = 0; float ksP = 0, ksDec = 0.99f, ksLp = 0; int ksExc = 0;
    // percussions : 2 tons + bruit
    float pf[2] {}, pfEnd[2] {}, pg[2] {}, pdec[2] {}, pph[2] {}, nG = 0, nDec = 0; SVF pn;
    juce::Random rng;
};
} // namespace durum
