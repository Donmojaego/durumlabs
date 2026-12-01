#include "SampleBank.h"
#include "DurumSamples.h"

namespace durum
{
SampleBank::SampleBank() : juce::Thread ("Durum Labs samples")
{
    for (auto& def : sampleSetDefs())
    {
        auto s = std::make_unique<Set>();
        s->releaseMs = def.releaseMs;
        sets.push_back (std::move (s));
    }
    startThread (juce::Thread::Priority::low);
}

SampleBank::~SampleBank() { stopThread (4000); }

void SampleBank::run()
{
    juce::OggVorbisAudioFormat ogg;
    const auto& defs = sampleSetDefs();
    for (size_t i = 0; i < defs.size() && ! threadShouldExit(); ++i)
    {
        auto& set = *sets[i];
        for (auto& z : defs[i].zones)
        {
            int size = 0;
            const char* data = DurumSamples::getNamedResource (z.resource, size);
            if (data == nullptr || size <= 0) continue;
            std::unique_ptr<juce::AudioFormatReader> reader (ogg.createReaderFor (new juce::MemoryInputStream (data, (size_t) size, false), true));
            if (reader == nullptr) continue;
            const int n = (int) juce::jmin<juce::int64> (reader->lengthInSamples, 44100 * 5);
            juce::AudioBuffer<float> buf ((int) reader->numChannels, n);
            reader->read (&buf, 0, n, 0, true, true);
            Zone zone; zone.root = z.root; zone.data.resize ((size_t) n + 4, 0.0f);
            for (int c = 0; c < buf.getNumChannels(); ++c)
                juce::FloatVectorOperations::addWithMultiply (zone.data.data(), buf.getReadPointer (c), 1.0f / (float) buf.getNumChannels(), n);
            set.zones.push_back (std::move (zone));
        }
        std::sort (set.zones.begin(), set.zones.end(), [] (const Zone& a, const Zone& b) { return a.root < b.root; });
        set.ready.store (! set.zones.empty(), std::memory_order_release);
    }
}

const SampleBank::Zone* SampleBank::pickZone (const Set& s, int& note)
{
    if (s.zones.empty()) return nullptr;
    const int lo = s.zones.front().root - 12, hi = s.zones.back().root + 12;
    while (note < lo) note += 12;
    while (note > hi) note -= 12;
    const Zone* best = &s.zones.front();
    for (auto& z : s.zones)
        if (std::abs (z.root - note) < std::abs (best->root - note)) best = &z;
    return best;
}

void SampleBank::waitUntilLoaded (int timeoutMs)
{
    const auto end = juce::Time::getMillisecondCounter() + (juce::uint32) timeoutMs;
    while (juce::Time::getMillisecondCounter() < end)
    {
        bool all = true;
        for (auto& s : sets) all = all && s->ready.load();
        if (all || ! isThreadRunning()) return;
        juce::Thread::sleep (20);
    }
}
} // namespace durum
