#pragma once
#include <juce_audio_formats/juce_audio_formats.h>
#include <atomic>
#include <vector>
#include "SampleSets.h"

namespace durum
{
// Banque de samples (Ogg Vorbis intégrés au plugin), partagée par toutes les instances.
// Chargée une fois, sur un fil en arrière-plan : jamais de disque ni de décodage dans le fil audio.
class SampleBank : private juce::Thread
{
public:
    struct Zone { int root = 60; std::vector<float> data; };
    struct Set  { std::vector<Zone> zones; int releaseMs = 300; std::atomic<bool> ready { false }; };

    SampleBank();
    ~SampleBank() override;

    int numSets() const { return (int) sets.size(); }
    const Set* get (int index) const
    {
        if (index < 0 || index >= (int) sets.size()) return nullptr;
        auto* s = sets[(size_t) index].get();
        return s->ready.load (std::memory_order_acquire) ? s : nullptr;
    }
    // zone à jouer pour une note : on replie la note par octaves vers la tessiture enregistrée
    static const Zone* pickZone (const Set& s, int& note);
    void waitUntilLoaded (int timeoutMs);   // pour les tests

private:
    void run() override;
    std::vector<std::unique_ptr<Set>> sets;
};
} // namespace durum
