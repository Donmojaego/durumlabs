#include "Assets.h"
#include "BinaryData.h"
#include <map>
#include <cmath>

namespace durum
{
namespace
{
juce::Image load (const char* data, int size) { return juce::ImageCache::getFromMemory (data, size); }

// Filtre façon CSS : luminosité, saturation, rotation de teinte, contraste.
struct Filter { float bright = 1, sat = 1, hue = 0, contrast = 1; bool none() const { return bright == 1 && sat == 1 && hue == 0 && contrast == 1; } };

juce::Image applyFilter (const juce::Image& src, Filter f)
{
    if (f.none() || ! src.isValid()) return src;
    juce::Image img = src.createCopy().convertedToFormat (juce::Image::ARGB);

    // matrice saturation (CSS filter spec)
    const float s = f.sat;
    float m[9] { 0.213f + 0.787f * s, 0.715f - 0.715f * s, 0.072f - 0.072f * s,
                 0.213f - 0.213f * s, 0.715f + 0.285f * s, 0.072f - 0.072f * s,
                 0.213f - 0.213f * s, 0.715f - 0.715f * s, 0.072f + 0.928f * s };
    if (f.hue != 0)
    {
        const float a = juce::degreesToRadians (f.hue), c = std::cos (a), sn = std::sin (a);
        float h[9] { 0.213f + c * 0.787f - sn * 0.213f, 0.715f - c * 0.715f - sn * 0.715f, 0.072f - c * 0.072f + sn * 0.928f,
                     0.213f - c * 0.213f + sn * 0.143f, 0.715f + c * 0.285f + sn * 0.140f, 0.072f - c * 0.072f - sn * 0.283f,
                     0.213f - c * 0.213f - sn * 0.787f, 0.715f - c * 0.715f + sn * 0.715f, 0.072f + c * 0.928f + sn * 0.072f };
        float r[9];
        for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j)
            r[i * 3 + j] = h[i * 3] * m[j] + h[i * 3 + 1] * m[3 + j] + h[i * 3 + 2] * m[6 + j];
        std::copy (r, r + 9, m);
    }
    for (auto& v : m) v *= f.bright;

    juce::Image::BitmapData bd (img, juce::Image::BitmapData::readWrite);
    for (int y = 0; y < bd.height; ++y)
        for (int x = 0; x < bd.width; ++x)
        {
            auto* p = (juce::PixelARGB*) bd.getPixelPointer (x, y);
            const float a = p->getAlpha();
            if (a <= 0) continue;
            const float R = p->getRed(), G = p->getGreen(), B = p->getBlue();
            float o[3] { m[0] * R + m[1] * G + m[2] * B, m[3] * R + m[4] * G + m[5] * B, m[6] * R + m[7] * G + m[8] * B };
            for (auto& v : o) v = juce::jlimit (0.0f, a, (v - 0.5f * a) * f.contrast + 0.5f * a);
            p->setARGB ((juce::uint8) a, (juce::uint8) o[0], (juce::uint8) o[1], (juce::uint8) o[2]);
        }
    return img;
}

struct SkinFilters { Filter gal, ecu, tab, bg; };
SkinFilters filtersFor (const juce::String& id)
{
    if (id == "gourmet_cream")    return { { 1.14f, 0.70f, 0, 0.95f }, { 0.95f, 0.80f, -12, 1 }, { 1.05f, 0.8f, 0, 1 }, { 1.25f, 0.7f, 0, 1 } };
    if (id == "pepper_sesame")    return { { 0.60f, 0.55f, 0, 1.15f }, { 0.50f, 0.10f, 0, 1.2f }, { 0.85f, 0.45f, 0, 1 }, { 0.55f, 0.4f, 0, 1 } };
    if (id == "electronic_night") return { { 0.62f, 0.70f, 235, 1 }, { 0.62f, 0.75f, 200, 1 }, { 1.0f, 1.1f, 160, 1 }, { 0.5f, 1.0f, 220, 1 } };
    return {};
}
} // namespace

static std::map<juce::String, std::unique_ptr<Assets>>& assetCache()
{
    static auto* c = new std::map<juce::String, std::unique_ptr<Assets>>(); // jamais détruit statiquement
    return *c;
}

void Assets::clearCache() { assetCache().clear(); juce::ImageCache::releaseUnusedImages(); }

const Assets& Assets::forSkin (const juce::String& skinId)
{
    auto& cache = assetCache();
    if (auto it = cache.find (skinId); it != cache.end()) return *it->second;

    using namespace BinaryData;
    auto a = std::make_unique<Assets>();
    const auto f = filtersFor (skinId);
    a->fond      = applyFilter (load (fond_png, fond_pngSize), f.bg);
    a->garniture = load (garniture_png, garniture_pngSize);
    a->alu       = load (alu_png, alu_pngSize);
    a->ecuClosed = applyFilter (load (ecusson_ferme_png, ecusson_ferme_pngSize), f.ecu);
    a->ecuOpen   = applyFilter (load (ecusson_ouvert_png, ecusson_ouvert_pngSize), f.ecu);
    a->tabNormal = applyFilter (load (onglet_normal_png, onglet_normal_pngSize), f.tab);
    a->tabActive = applyFilter (load (onglet_actif_png, onglet_actif_pngSize), f.tab);
    a->frames = { applyFilter (load (galette_fermee_png, galette_fermee_pngSize), f.gal),
                  applyFilter (load (galette_depliage_01_png, galette_depliage_01_pngSize), f.gal),
                  applyFilter (load (galette_depliage_02_png, galette_depliage_02_pngSize), f.gal),
                  applyFilter (load (galette_depliage_03_png, galette_depliage_03_pngSize), f.gal),
                  applyFilter (load (galette_ouverte_png, galette_ouverte_pngSize), f.gal) };
    a->sauces = { juce::Image(), load (sauce_mayo_png, sauce_mayo_pngSize), load (sauce_ketchup_png, sauce_ketchup_pngSize),
                  load (sauce_bresilienne_png, sauce_bresilienne_pngSize), load (sauce_samourai_png, sauce_samourai_pngSize) };
    a->meats = { load (viande_kefta_png, viande_kefta_pngSize), load (viande_adana_png, viande_adana_pngSize),
                 load (viande_pita_png, viande_pita_pngSize), load (viande_vegan_png, viande_vegan_pngSize) };
    a->drops = { load (goutte_reverb_png, goutte_reverb_pngSize), load (goutte_chorus_png, goutte_chorus_pngSize),
                 load (goutte_flanger_png, goutte_flanger_pngSize) };
    {
        auto small = a->frames[4].rescaled (780, 720, juce::Graphics::highResamplingQuality);
        for (int k = 0; k < numShades; ++k)
            a->shades[(size_t) k] = applyFilter (small, { 0.32f + 0.68f * (float) k / (float) (numShades - 1), k < numShades / 2 ? 0.85f : 1.0f, 0, 1 });
        a->shades[(size_t) numShades - 1] = small;
        auto under = applyFilter (load (galette_dessous_png, galette_dessous_pngSize), f.gal).rescaled (780, 720, juce::Graphics::highResamplingQuality);
        for (int k = 0; k < numShades; ++k)
            a->shadesUnder[(size_t) k] = applyFilter (under, { 0.40f + 0.60f * (float) k / (float) (numShades - 1), 1.0f, 0, 1 });
    }
    auto& ref = *a;
    cache[skinId] = std::move (a);
    return ref;
}
} // namespace durum
