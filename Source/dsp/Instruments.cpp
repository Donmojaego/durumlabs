#include "Instruments.h"

namespace durum
{
using W = Wave;

static std::vector<Recipe> build()
{
    std::vector<Recipe> v;
    auto add = [&] (const char* id, const char* name, const char* cat) -> Recipe&
    {
        v.push_back ({}); auto& r = v.back();
        r.id = id; r.name = juce::String::fromUTF8 (name); r.cat = juce::String::fromUTF8 (cat); return r;
    };
    auto adsr = [] (Recipe& r, float a, float d, float s, float rl) { r.a = a; r.d = d; r.s = s; r.r = rl; };
    auto lp = [] (Recipe& r, float f, float e, float q, float dec, bool four = false)
    { r.filt = true; r.fCut = f; r.fEnv = e; r.fQ = q; r.fDec = dec; r.fourPole = four; };

    { auto& r = add ("piano_cartoon", "Piano Cartoon", "Pianos");
      r.osc = { { W::Square, 1, 0, .18f }, { W::Tri, 2, 0, .22f } }; adsr (r, .002f, .4f, 0, .25f);
      lp (r, 2600, 3000, 3, .2f); r.pitchAmt = 7; r.pitchTime = .05f; r.vibRate = 7; r.vibDepth = 25; r.vibDelay = .15f; }
    { auto& r = add ("casio", "Piano Casio enfant", "Pianos");
      r.osc = { { W::Square, 1, 0, .2f }, { W::Square, 1, 9, .12f } }; adsr (r, .003f, .9f, .35f, .15f);
      lp (r, 3200, 0, .7f, .3f); r.crush = true; }
    { auto& r = add ("piano_classic", "Piano classique", "Pianos");
      r.partials = { { 1, .55f, 2.2f }, { 2, .25f, 1.6f }, { 3, .12f, 1.1f }, { 4, .08f, .8f }, { 5, .05f, .6f }, { 6, .03f, .4f } };
      adsr (r, .002f, 3, 0, .35f); r.hammer = .12f; }
    { auto& r = add ("oud", "Oud", "Orientaux");
      r.ksDecay = .996f; r.ksBright = .55f; adsr (r, .001f, 2.5f, 0, .25f); lp (r, 3800, 0, 1.2f, .3f); }
    { auto& r = add ("ney", "Ney (flûte orientale)", "Orientaux");
      r.osc = { { W::Sine, 1, 0, .35f }, { W::Sine, 2, 0, .05f } }; r.noise = .09f; r.noiseBp = 1.2f; r.noiseQ = 3;
      adsr (r, .09f, .3f, .85f, .3f); r.vibRate = 5.2f; r.vibDepth = 22; r.vibDelay = .25f; }
    { auto& r = add ("qanun", "Qanun", "Orientaux");
      r.ksDecay = .9975f; r.ksBright = .85f; adsr (r, .001f, 3, 0, .4f); lp (r, 6000, 0, .7f, .3f); }
    { auto& r = add ("pan_flute", "Flûte de pan", "Flûtes");
      r.osc = { { W::Sine, 1, 0, .4f }, { W::Tri, 1, 0, .06f } }; r.noise = .13f; r.noiseBp = 2; r.noiseQ = 2.5f; r.chiff = .12f;
      adsr (r, .06f, .2f, .8f, .25f); r.vibRate = 4.6f; r.vibDepth = 10; r.vibDelay = .3f; }
    { auto& r = add ("pad_analog", "Analog Pad", "Pads");
      r.osc = { { W::Saw, 1, -9, .12f }, { W::Saw, 1, 8, .12f }, { W::Saw, .5f, 0, .08f } }; adsr (r, .6f, 1, .85f, 1.4f);
      lp (r, 900, 900, .8f, 1.4f); }
    { auto& r = add ("tribal_pad", "Tribal Pad", "Pads");
      r.osc = { { W::Saw, 1, -6, .12f }, { W::Square, 1, 6, .08f }, { W::Tri, 2, 0, .06f } }; adsr (r, .4f, 1, .9f, 1.2f);
      r.formant = true; r.tremRate = 4; r.tremDepth = .35f; }
    { auto& r = add ("arp", "Arp Kebab", "Arpégiateurs"); r.special = Special::Arp; }
    { auto& r = add ("riser", "Riser Four à pain", "Risers"); r.special = Special::Riser; adsr (r, .01f, 1, 1, .3f); }
    { auto& r = add ("moog", "Moog Grill", "Synthés");
      r.osc = { { W::Saw, 1, -7, .16f }, { W::Saw, 1, 6, .16f }, { W::Square, .5f, 0, .12f } }; adsr (r, .005f, .5f, .6f, .2f);
      lp (r, 380, 3200, 9, .35f, true); }
    { auto& r = add ("proute", "Synthé Proute", "Synthés"); r.special = Special::Proute;
      r.osc = { { W::Saw, .5f, 0, .22f } }; adsr (r, .02f, .3f, .9f, .18f); lp (r, 420, 600, 6, .2f);
      r.wobRate = 11; r.wobDepth = 140; }
    { auto& r = add ("lead", "Lead Samouraï", "Pluck & Lead");
      r.osc = { { W::Saw, 1, -5, .16f }, { W::Square, 1, 5, .12f } }; adsr (r, .01f, .3f, .75f, .2f); lp (r, 2200, 2500, 2, .3f);
      r.drive = 2.5f; r.vibRate = 5.5f; r.vibDepth = 14; r.vibDelay = .35f; }
    { auto& r = add ("pluck", "Pluck Pita", "Pluck & Lead");
      r.osc = { { W::Saw, 1, 0, .18f }, { W::Square, 2, 0, .06f } }; adsr (r, .002f, .28f, 0, .2f); lp (r, 500, 5200, 3, .14f); }
    { auto& r = add ("sub", "Sub Bass", "Basses");
      r.osc = { { W::Sine, 1, 0, .6f }, { W::Tri, 1, 0, .08f } }; adsr (r, .005f, .3f, .95f, .12f); r.drive = 1.4f; }
    { auto& r = add ("bass_real", "Basse réelle (doigts)", "Basses");
      r.ksDecay = .9965f; r.ksBright = .3f; adsr (r, .001f, 2, 0, .12f); lp (r, 1400, 0, .8f, .3f); r.thump = .25f; }
    { auto& r = add ("guitar_ac", "Guitare sèche", "Guitares");
      r.ksDecay = .9968f; r.ksBright = .7f; adsr (r, .001f, 2.5f, 0, .3f); lp (r, 5200, 0, .7f, .3f); }
    { auto& r = add ("guitar_el", "Guitare électrique", "Guitares");
      r.ksDecay = .998f; r.ksBright = .6f; adsr (r, .001f, 3, .5f, .25f); lp (r, 3000, 0, 1, .3f); r.drive = 6; }
    { auto& r = add ("bells", "Cloches d'or", "Bells & Mallets");
      r.partials = { { 1, .4f, 3.5f }, { 2.76f, .22f, 2 }, { 5.4f, .12f, 1.1f }, { 8.93f, .07f, .6f } }; adsr (r, .001f, 4, 0, 1); }
    { auto& r = add ("marimba", "Marimba", "Bells & Mallets");
      r.partials = { { 1, .55f, .6f }, { 4, .18f, .15f }, { 9.9f, .05f, .05f } }; adsr (r, .001f, .8f, 0, .2f); }
    { auto& r = add ("kalimba", "Kalimba", "Bells & Mallets");
      r.partials = { { 1, .5f, 1.2f }, { 5.4f, .12f, .12f }, { 11, .04f, .05f } }; adsr (r, .001f, 1.4f, 0, .25f); }
    { auto& r = add ("darbouka", "Darbouka (arabe)", "Percussions"); r.special = Special::Perc; r.perc = 0; }
    { auto& r = add ("tabla", "Tabla (indienne)", "Percussions"); r.special = Special::Perc; r.perc = 1; }
    { auto& r = add ("djembe", "Djembé (africaine)", "Percussions"); r.special = Special::Perc; r.perc = 2; }

    // instruments joués par la banque de samples (ajoutés à la fin : les anciens index ne bougent pas)
    const auto& defs = sampleSetDefs();
    for (size_t i = 0; i < defs.size(); ++i)
    {
        v.push_back ({}); auto& r = v.back();
        r.id = defs[i].id; r.name = juce::String::fromUTF8 (defs[i].name); r.cat = juce::String::fromUTF8 (defs[i].family);
        r.sampleSet = (int) i; adsr (r, 0.002f, 10.0f, 1.0f, (float) defs[i].releaseMs / 1000.0f);
    }
    return v;
}

const std::vector<Recipe>& recipes() { static const auto v = build(); return v; }

int recipeIndex (const juce::String& id)
{
    auto& v = recipes();
    for (size_t i = 0; i < v.size(); ++i) if (v[i].id == id) return (int) i;
    return 0;
}

juce::StringArray instrumentNamesAscii()
{
    juce::StringArray s;
    for (auto& r : recipes()) s.add (r.id);
    return s;
}

SauceLayer sauceLayer (int sauce)
{
    switch (sauce)
    {
        case 1: return { recipeIndex ("pad_analog"), 0 };
        case 2: return { recipeIndex ("sub"), -12 };
        case 3: return { recipeIndex ("pluck"), 12 };
        case 4: return { recipeIndex ("lead"), 0 };
        default: return {};
    }
}

//==============================================================================
static inline float blep (float t, float dt)
{
    if (t < dt) { t /= dt; return t + t - t * t - 1.0f; }
    if (t > 1.0f - dt) { t = (t - 1.0f) / dt; return t * t + t + t + 1.0f; }
    return 0.0f;
}

void LayerGen::prepare (double sampleRate)
{
    sr = sampleRate;
    ks.assign ((size_t) juce::nextPowerOfTwo ((int) (sr / 20.0) + 16), 0.0f);
}

float LayerGen::osc (Wave w, float& ph, float inc)
{
    float v = 0;
    switch (w)
    {
        case Wave::Sine:   v = std::sin (juce::MathConstants<float>::twoPi * ph); break;
        case Wave::Saw:    v = 2.0f * ph - 1.0f - blep (ph, inc); break;
        case Wave::Square: { v = ph < 0.5f ? 1.0f : -1.0f; v += blep (ph, inc); float p2 = ph + 0.5f; if (p2 >= 1) p2 -= 1; v -= blep (p2, inc); } break;
        case Wave::Tri:    v = 4.0f * std::abs (ph - 0.5f) - 1.0f; break;
    }
    ph += inc; if (ph >= 1.0f) ph -= 1.0f;
    return v;
}

void LayerGen::start (const Recipe& recipe, int midiNote, float velocity, float g, const SampleBank* bank)
{
    rc = &recipe; active = true; released = false; t = 0; env = 0; stage = 0; ctr = 0;
    zone = nullptr;
    if (recipe.sampleSet >= 0)
    {
        const SampleBank::Set* set = bank != nullptr ? bank->get (recipe.sampleSet) : nullptr;
        int note = midiNote;
        zone = set != nullptr ? SampleBank::pickZone (*set, note) : nullptr;
        if (zone == nullptr) { active = false; return; }
        spos = 0; srate = std::pow (2.0, (note - zone->root) / 12.0) * 44100.0 / sr;
        vel = velocity; gain = g; slp = 0;
        const float cut = 1800.0f + velocity * velocity * 16000.0f;          // les notes douces sont plus feutrées
        slpCoef = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * juce::jmin (cut, (float) sr * 0.45f) / (float) sr);
        return;
    }
    freq = 440.0f * std::pow (2.0f, (float) (midiNote - 69) / 12.0f); vel = velocity; gain = g;
    phase.fill (0); for (auto& p : phase) p = rng.nextFloat() * (rc->osc.empty() ? 0.0f : 1.0f);
    lfoPh = tremPh = amPh = wobPh = 0;
    f1.reset(); f2.reset(); nf.reset(); for (auto& f : fm) f.reset(); pn.reset();
    nf.set (freq * (rc->hammer > 0 ? 3.0f : rc->noiseBp), rc->hammer > 0 ? 1.0f : rc->noiseQ, (float) sr);
    if (rc->special == Special::Proute) nf.set (freq * 1.5f, 4, (float) sr);
    if (rc->formant) { fm[0].set (700, 6, (float) sr); fm[1].set (1200, 8, (float) sr); fm[2].set (2600, 10, (float) sr); }

    for (size_t i = 0; i < rc->osc.size() && i < detMul.size(); ++i)
        detMul[i] = std::pow (2.0f, rc->osc[i].detune / 1200.0f);
    for (size_t i = 0; i < rc->partials.size() && i < pDecay.size(); ++i)
    {
        float dec = rc->partials[i].decay * (midiNote < 60 ? 1.3f : 0.8f) / 3.0f;
        pDecay[i] = 1.0f;
        pCoef[i] = std::exp (-1.0f / (dec * (float) sr));
    }

    if (rc->ksDecay > 0)
    {
        std::fill (ks.begin(), ks.end(), 0.0f); ksW = 0; ksLp = 0;
        ksP = (float) sr / freq - 0.5f;
        ksExc = (int) std::ceil (ksP) + 2;
        ksDec = std::pow (rc->ksDecay, 440.0f / juce::jmax (60.0f, freq) * 0.6f + 0.4f);
    }

    if (rc->special == Special::Perc)
    {
        const int stroke = ((midiNote % 12) + 12) % 12 % 3;
        const float tune = std::pow (2.0f, (float) (midiNote / 12 - 4) * 0.25f);
        auto tone = [&] (int i, float a, float b, float dec, float gg) { pf[i] = a * tune; pfEnd[i] = b * tune; pdec[i] = dec; pg[i] = gg; pph[i] = 0; };
        auto nz = [&] (float fr, float q, float dec, float gg) { pn.set (fr * tune, q, (float) sr); nDec = dec; nG = gg; };
        pg[0] = pg[1] = nG = 0;
        switch (rc->perc)
        {
            case 0: if (stroke == 0) tone (0, 150, 80, .45f, 1); else if (stroke == 1) { tone (0, 420, 380, .12f, .5f); nz (3500, 2, .08f, .6f); } else { nz (5000, 1.5f, .05f, .7f); tone (0, 700, 650, .05f, .3f); } break;
            case 1: if (stroke == 0) tone (0, 130, 90, .6f, 1); else if (stroke == 1) { tone (0, 520, 515, .5f, .5f); tone (1, 1040, 1030, .3f, .18f); nz (2500, 6, .03f, .3f); } else { tone (0, 700, 690, .15f, .4f); nz (4200, 3, .04f, .5f); } break;
            default: if (stroke == 0) tone (0, 90, 55, .5f, 1.1f); else if (stroke == 1) { tone (0, 330, 300, .18f, .6f); nz (1500, 1.5f, .05f, .4f); } else { nz (3000, 1, .08f, .9f); tone (0, 450, 420, .06f, .3f); } break;
        }
    }
}

void LayerGen::release()
{
    if (! active || released) return;
    released = true; stage = 2;
}

void LayerGen::perc (float& out)
{
    const float fsr = (float) sr;
    for (int i = 0; i < 2; ++i)
    {
        if (pg[i] <= 0) continue;
        float k = juce::jmin (1.0f, t / (pdec[i] * 0.5f));
        float f = pf[i] * std::pow (pfEnd[i] / pf[i], k);
        out += std::sin (juce::MathConstants<float>::twoPi * pph[i]) * pg[i] * std::exp (-t / (pdec[i] / 4.0f));
        pph[i] += f / fsr; if (pph[i] >= 1) pph[i] -= 1;
    }
    if (nG > 0) { float lpv, bpv; pn.tick (noiseSample(), lpv, bpv); out += bpv * 2.0f * nG * std::exp (-t / (nDec / 4.0f)); }
}

float LayerGen::tick()
{
    if (! active) return 0.0f;
    const auto& R = *rc;
    const float fsr = (float) sr, dt = 1.0f / fsr;
    float out = 0;

    if (zone != nullptr)
    {
        const auto& d = zone->data;
        const size_t i0 = (size_t) spos;
        if (i0 + 2 >= d.size()) { active = false; return 0.0f; }
        const float fr = (float) (spos - (double) i0);
        float x = d[i0] + (d[i0 + 1] - d[i0]) * fr;
        spos += srate;
        slp += slpCoef * (x - slp); x = slp;
        if (stage == 0) { env = juce::jmin (1.0f, env + dt / juce::jmax (0.0005f, R.a)); if (env >= 1.0f) stage = 1; }
        else if (stage == 2) { env *= std::exp (-dt / juce::jmax (0.005f, R.r / 4.0f)); if (env < 1e-4f) active = false; }
        t += dt;
        return x * env * vel * gain * 0.8f;
    }

    if (R.special == Special::Perc)
    {
        perc (out); t += dt;
        if (t > 1.6f) active = false;
        return out * vel * gain * 0.62f;
    }

    // modulations de hauteur (cents)
    float cents = 0;
    if (R.vibRate > 0)
    {
        float depth = R.vibDepth * juce::jlimit (0.0f, 1.0f, (t - R.vibDelay) / 0.3f);
        cents += depth * std::sin (juce::MathConstants<float>::twoPi * lfoPh);
        lfoPh += R.vibRate * dt; if (lfoPh >= 1) lfoPh -= 1;
    }
    if (R.wobRate > 0)
    {
        cents += R.wobDepth * std::sin (juce::MathConstants<float>::twoPi * wobPh);
        wobPh += R.wobRate * dt; if (wobPh >= 1) wobPh -= 1;
    }
    if (R.pitchAmt != 0) cents += R.pitchAmt * 100.0f * std::exp (-t / R.pitchTime);
    float fmul = std::pow (2.0f, cents / 1200.0f);
    if (R.special == Special::Proute) fmul *= 1.06f * std::pow (0.94f / 1.06f, juce::jmin (1.0f, t / 0.6f));

    // sources
    if (R.special == Special::Riser)
    {
        float k = juce::jmin (t, 4.0f) / 4.0f;
        float f = freq * std::pow (4.0f, k);
        out += osc (Wave::Saw, phase[0], f * dt) * 0.5f + osc (Wave::Saw, phase[1], f * 1.007f * dt) * 0.5f;
        if ((ctr & 15) == 0) { f1.set (400.0f * std::pow (30.0f, k), 0.7f, fsr); nf.set (300.0f * std::pow (30.0f, k), 2, fsr); }
        float lpv, bpv, nl, nb; f1.tick (out, lpv, bpv); nf.tick (noiseSample(), nl, nb);
        out = lpv + nb * 0.5f;
        out *= (0.08f + 0.92f * k) * 0.6f * vel * gain;
        // enveloppe de relâchement
        if (stage == 2) { env *= std::exp (-dt / 0.075f); if (env < 1e-4f) active = false; } else env = 1;
        ++ctr; t += dt;
        return out * env;
    }

    if (R.ksDecay > 0)
    {
        const int mask = (int) ks.size() - 1;
        float x = 0;
        if (ksExc > 0) { ksLp += R.ksBright * (noiseSample() - ksLp); x = ksLp * 0.9f; --ksExc; }
        auto rd = [&] (float back) { float p = (float) ksW - back; while (p < 0) p += (float) ks.size(); int i0 = (int) p; float fr = p - (float) i0; return ks[(size_t) (i0 & mask)] * (1 - fr) + ks[(size_t) ((i0 + 1) & mask)] * fr; };
        float y = x + ksDec * 0.5f * (rd (ksP) + rd (ksP + 1.0f));
        ks[(size_t) ksW] = y; ksW = (ksW + 1) & mask;
        out += y;
        if (R.thump > 0) { out += std::sin (juce::MathConstants<float>::twoPi * phase[5]) * R.thump * vel * std::exp (-t / 0.08f); phase[5] += freq * dt; if (phase[5] >= 1) phase[5] -= 1; }
        out *= 1.85f;
    }
    else if (! R.partials.empty())
    {
        for (size_t i = 0; i < R.partials.size() && i < 6; ++i)
        {
            auto& p = R.partials[i];
            out += std::sin (juce::MathConstants<float>::twoPi * phase[i]) * p.gain * pDecay[i];
            pDecay[i] *= pCoef[i];
            phase[i] += freq * p.ratio * dt; if (phase[i] >= 1) phase[i] -= 1;
        }
        if (R.hammer > 0) { float l, b; nf.tick (noiseSample(), l, b); out += b * 2.0f * R.hammer * vel * std::exp (-t / 0.012f); }
        out *= 1.4f;
    }
    else
    {
        for (size_t i = 0; i < R.osc.size() && i < 5; ++i)
        {
            auto& o = R.osc[i];
            float f = freq * o.ratio * fmul * detMul[i];
            out += osc (o.w, phase[i], juce::jmin (0.45f, f * dt)) * o.gain;
        }
        if (R.noise > 0)
        {
            float l, b; nf.tick (noiseSample(), l, b);
            float ng = R.noise + R.chiff * std::exp (-t / 0.04f);
            out += b * 2.0f * ng;
        }
        if (R.special == Special::Proute)
        {
            float l, b; nf.tick (noiseSample(), l, b);
            float gate = amPh < 0.5f ? 0.6f : 0.05f;
            amPh += 27.0f * dt; if (amPh >= 1) amPh -= 1;
            out += b * 2.0f * gate * 0.5f;
        }
    }

    if (R.tremRate > 0)
    {
        out *= (1.0f - R.tremDepth) + R.tremDepth * std::sin (juce::MathConstants<float>::twoPi * tremPh);
        tremPh += R.tremRate * dt; if (tremPh >= 1) tremPh -= 1;
    }

    if (R.filt)
    {
        if ((ctr & 15) == 0)
        {
            float base = juce::jmin (18000.0f, R.fCut * (0.6f + vel * 0.6f));
            cutNow = base + R.fEnv * vel * std::exp (-t / R.fDec);
            f1.set (cutNow, R.fQ, fsr);
            if (R.fourPole) f2.set (cutNow, R.fQ * 0.3f, fsr);
        }
        float l, b; f1.tick (out, l, b); out = l;
        if (R.fourPole) { f2.tick (out, l, b); out = l; }
    }

    if (R.formant)
    {
        if ((ctr & 31) == 0)
        {
            float m = std::sin (juce::MathConstants<float>::twoPi * t * 0.2f) * 0.25f;
            fm[0].set (700 * (1 + m), 6, fsr); fm[1].set (1200 * (1 - m), 8, fsr); fm[2].set (2600 * (1 + m * 0.5f), 10, fsr);
        }
        float acc = 0, l, b;
        for (auto& f : fm) { f.tick (out, l, b); acc += b; }
        out = acc * 1.4f + out * 0.35f;
    }

    if (R.crush) out = std::round (juce::jlimit (-1.0f, 1.0f, out) * 7.0f) / 7.0f;
    if (R.drive > 0) out = std::tanh (out * R.drive) / std::tanh (R.drive);

    // enveloppe d'amplitude
    if (stage == 0)
    {
        env += dt / juce::jmax (0.0005f, R.a);
        if (env >= 1) { env = 1; stage = 1; }
    }
    else if (stage == 1)
    {
        env = R.s + (env - R.s) * std::exp (-dt / juce::jmax (0.005f, R.d / 3.0f));
    }
    else
    {
        env *= std::exp (-dt / juce::jmax (0.005f, R.r / 4.0f));
        if (env < 1e-4f) active = false;
    }
    if (stage == 1 && R.s <= 0.0f && env < 1e-4f) active = false;

    ++ctr; t += dt;
    return out * env * 0.5f * vel * gain;
}
} // namespace durum
