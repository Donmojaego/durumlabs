#pragma once
#include <juce_dsp/juce_dsp.h>
#include <vector>

namespace durum
{
// "Viande" : moteur granulaire temps réel sur la sortie des instruments.
class Granular
{
public:
    struct Params { float mix = 0, size = 0.1f, dens = 20, spread = 0.2f, jit = 0; };

    void prepare (double sampleRate)
    {
        sr = (float) sampleRate; N = (int) (sr * 2.0f);
        buf.assign ((size_t) N, 0.0f); w = 0; grains.clear(); grains.reserve (48); nx = 0;
        setSmoothing (sampleRate); mixS = p.mix;
    }
    void set (const Params& np) { p = np; }
    void setSmoothing (double sampleRate) { k = 1.0f - std::exp (-1.0f / (0.02f * (float) sampleRate)); }   // tau 20 ms

    // entrée mono (in), sortie stéréo
    void process (const float* in, float* outL, float* outR, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            const float x = in[i];
            buf[(size_t) w] = x;
            mixS += (p.mix - mixS) * k;   // transition douce (Cuisson, changement de viande)
            if (mixS > 0.0005f && p.dens > 0 && --nx <= 0 && grains.size() < 48)
            {
                float len = juce::jmax (64.0f, p.size * sr * (0.7f + rng.nextFloat() * 0.6f));
                float rate = std::pow (2.0f, (rng.nextFloat() * 2 - 1) * p.jit / 12.0f);
                float back = len * juce::jmax (1.0f, rate) + p.spread * sr * rng.nextFloat() + 64.0f;
                float pos = (float) w - back; if (pos < 0) pos += (float) N;
                grains.push_back ({ pos, rate, len, 0.0f, rng.nextFloat() });
                nx = (int) (sr / p.dens * (0.5f + rng.nextFloat()));
            }
            float l = 0, r = 0;
            for (int k = (int) grains.size() - 1; k >= 0; --k)
            {
                auto& g = grains[(size_t) k];
                float ph = g.age / g.len, win = 0.5f - 0.5f * std::cos (juce::MathConstants<float>::twoPi * ph);
                int i0 = (int) g.pos; float f = g.pos - (float) i0;
                float s = (buf[(size_t) (i0 % N)] * (1 - f) + buf[(size_t) ((i0 + 1) % N)] * f) * win;
                l += s * (1 - g.pan); r += s * g.pan;
                g.pos += g.rate; if (g.pos >= (float) N) g.pos -= (float) N;
                if ((g.age += 1.0f) >= g.len) { grains[(size_t) k] = grains.back(); grains.pop_back(); }
            }
            const float norm = 1.4f / std::sqrt (juce::jmax (1.0f, p.dens * p.size));
            outL[i] = x * (1 - mixS) + l * norm * mixS * 2.0f;
            outR[i] = x * (1 - mixS) + r * norm * mixS * 2.0f;
            if (++w >= N) w = 0;
        }
    }

private:
    struct Grain { float pos, rate, len, age, pan; };
    Params p; float mixS = 0, k = 0.001f; float sr = 44100; int N = 88200, w = 0, nx = 0;
    std::vector<float> buf; std::vector<Grain> grains; juce::Random rng;
};

// Flanger stéréo simple (délai court modulé + réinjection)
class Flanger
{
public:
    void prepare (double sampleRate) { sr = (float) sampleRate; for (auto& b : d) b.assign (4096, 0.0f); w = 0; ph = 0; mixS = 0; k = 1.0f - std::exp (-1.0f / (0.02f * sr)); }
    void process (float* L, float* R, int n, float mixTarget)
    {
        if (mixTarget <= 0.001f && mixS <= 0.0005f) { mixS = 0; quietFeed (L, R, n); return; }
        float* ch[2] { L, R };
        for (int i = 0; i < n; ++i)
        {
            mixS += (mixTarget - mixS) * k;   // transition douce (tau 20 ms)
            const float mix = mixS;
            for (int c = 0; c < 2; ++c)
            {
                float lfo = std::sin (juce::MathConstants<float>::twoPi * (ph + (float) c * 0.25f));
                float del = (0.004f + 0.0032f * lfo) * sr;
                float p = (float) w - del; if (p < 0) p += 4096;
                int i0 = (int) p; float f = p - (float) i0;
                float y = d[c][(size_t) (i0 & 4095)] * (1 - f) + d[c][(size_t) ((i0 + 1) & 4095)] * f;
                float x = ch[c][i];
                d[c][(size_t) w] = x + y * 0.65f;
                ch[c][i] = x * (1 - mix * 0.3f) + y * mix * 0.8f;
            }
            w = (w + 1) & 4095;
            ph += 0.22f / sr; if (ph >= 1) ph -= 1;
        }
    }
private:
    // effet coupé : la ligne de retard continue d'être remplie (pas de vieux son au rallumage)
    void quietFeed (const float* L, const float* R, int n)
    {
        for (int i = 0; i < n; ++i) { d[0][(size_t) w] = L[i]; d[1][(size_t) w] = R[i]; w = (w + 1) & 4095; ph += 0.22f / sr; if (ph >= 1) ph -= 1; }
    }
    std::vector<float> d[2]; int w = 0; float ph = 0, sr = 44100, mixS = 0, k = 0.001f;
};
} // namespace durum
