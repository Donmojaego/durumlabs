#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Presets.h"

using namespace durum;

//==============================================================================
void DurumVoice::setCurrentPlaybackSampleRate (double newRate)
{
    juce::SynthesiserVoice::setCurrentPlaybackSampleRate (newRate);
    if (newRate > 0) for (auto& l : layers) l.prepare (newRate);
}

void DurumVoice::startNote (int note, float velocity, juce::SynthesiserSound*, int)
{
    const auto& all = recipes();
    int idx = juce::jlimit (0, (int) all.size() - 1, proc.instrumentIndex());
    if (all[(size_t) idx].special == Special::Arp) idx = recipeIndex ("pluck");
    const auto& rc = all[(size_t) idx];

    layers[0].start (rc, note, velocity, 1.0f, &proc.sampleBank.get());
    if (rc.special == Special::Proute) ++proc.proutCounter;
    ++proc.noteCounter;

    for (int i = 0; i < 2; ++i)
    {
        auto sl = sauceLayer (proc.sauce (i));
        const float d = proc.dose (i);
        const int n = note + sl.semis;
        if (sl.recipe >= 0 && d > 0.01f && n > 20 && n < 110)
            layers[i + 1].start (all[(size_t) sl.recipe], n, velocity, d * 0.8f, &proc.sampleBank.get());
        else
            layers[i + 1].kill();
    }
}

void DurumVoice::stopNote (float, bool allowTailOff)
{
    if (allowTailOff) { for (auto& l : layers) l.release(); }
    else { for (auto& l : layers) l.kill(); clearCurrentNote(); }
}

void DurumVoice::renderNextBlock (juce::AudioBuffer<float>& out, int start, int num)
{
    if (! (layers[0].isActive() || layers[1].isActive() || layers[2].isActive())) return;
    auto* d = out.getWritePointer (0, start);
    for (int i = 0; i < num; ++i)
    {
        float s = 0;
        for (auto& l : layers) if (l.isActive()) s += l.tick();
        d[i] += s;
    }
    if (! (layers[0].isActive() || layers[1].isActive() || layers[2].isActive()))
        clearCurrentNote();
}

//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout DurumLabsProcessor::createLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> p;
    auto pct = AudioParameterFloatAttributes().withStringFromValueFunction ([] (float v, int) { return String (roundToInt (v * 100)) + " %"; });
    auto f = [&] (const char* id, const char* name, float def)
    { p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { id, 1 }, name, NormalisableRange<float> (0, 1), def, pct)); };

    p.push_back (std::make_unique<AudioParameterChoice> (ParameterID { pid::instrument, 1 }, "Instrument", instrumentNamesAscii(), recipeIndex ("pad_analog")));
    StringArray sauces { "Aucune", "Mayonnaise", "Ketchup", "Bresilienne", "Samourai" };
    p.push_back (std::make_unique<AudioParameterChoice> (ParameterID { pid::sauce1, 1 }, "Sauce 1", sauces, 1));
    p.push_back (std::make_unique<AudioParameterChoice> (ParameterID { pid::sauce2, 1 }, "Sauce 2", sauces, 0));
    f (pid::dose1, "Dose sauce 1", 0.5f);
    f (pid::dose2, "Dose sauce 2", 0.5f);
    p.push_back (std::make_unique<AudioParameterChoice> (ParameterID { pid::meat, 1 }, "Viande", StringArray { "Kefta", "Adana", "Pita", "Vegan" }, 3));
    f (pid::grainX, "Grain position", 0.5f);
    f (pid::grainY, "Grain taille", 0.5f);
    f (pid::cook, "Cuisson", 0.5f);
    f (pid::spice, "Epices", 0.3f);
    f (pid::reverb, "Reverb", 0.45f);
    f (pid::chorus, "Chorus", 0.35f);
    f (pid::flanger, "Flanger", 0.0f);
    // Volume : 0,75 = niveau nominal (0 dB après la baisse de 3 dB du master), 1,0 = +6 dB de marge
    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { pid::master, 1 }, "Volume", NormalisableRange<float> (0, 1), 0.75f,
        AudioParameterFloatAttributes().withStringFromValueFunction ([] (float v, int)
        { return v <= 0.0001f ? String ("-inf dB") : String (Decibels::gainToDecibels (std::pow (v / 0.75f, 2.4f)), 1) + " dB"; })));
    return { p.begin(), p.end() };
}

DurumLabsProcessor::DurumLabsProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "DURUM", createLayout())
{
    for (int i = 0; i < 12; ++i) synth.addVoice (new DurumVoice (*this));
    synth.addSound (new DurumSound());
    for (auto& c : ccTarget) c = -1;
    for (auto* prm : getParameters())
        if (auto* r = dynamic_cast<juce::RangedAudioParameter*> (prm)) paramList.add (r);
    apvts.state.setProperty ("skin", "gold_spice", nullptr);
    apvts.state.setProperty ("hit", true, nullptr);
    apvts.state.setProperty ("smoke", true, nullptr);
    addListener (this);
    license.start();
}

DurumLabsProcessor::~DurumLabsProcessor() { removeListener (this); }

bool DurumLabsProcessor::isBusesLayoutSupported (const BusesLayout& l) const
{
    return l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void DurumLabsProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    sr = sampleRate;
    synth.setCurrentPlaybackSampleRate (sampleRate);
    mono.setSize (1, juce::jmax (samplesPerBlock, 2048));
    granular.prepare (sampleRate);
    flanger.prepare (sampleRate);
    juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) juce::jmax (samplesPerBlock, 2048), 2 };
    chorus.prepare (spec); chorus.setRate (0.7f); chorus.setDepth (0.25f); chorus.setCentreDelay (9.0f); chorus.setFeedback (0.0f);
    reverb.setSampleRate (sampleRate); reverb.reset();
    masterGain.reset (sampleRate, 0.03); masterGain.setCurrentAndTargetValue (std::pow (apvts.getRawParameterValue (pid::master)->load() / 0.75f, 2.4f) * 0.9f * 0.7079f);
    held.clear(); arpNote = -1; arpPhase = 0;
}

void DurumLabsProcessor::audioProcessorParameterChangeGestureBegin (juce::AudioProcessor*, int index)
{
    learnTarget = index;
}

void DurumLabsProcessor::handleArp (juce::MidiBuffer& midi, int numSamples)
{
    const bool arpOn = recipes()[(size_t) juce::jlimit (0, (int) recipes().size() - 1, instrumentIndex())].special == Special::Arp;
    if (! arpOn && ! arpWasOn) return;

    juce::MidiBuffer out;
    if (! arpOn)
    {
        if (arpNote >= 0) out.addEvent (juce::MidiMessage::noteOff (1, arpNote), 0);
        arpNote = -1; held.clear(); arpWasOn = false;
        for (const auto m : midi) out.addEvent (m.getMessage(), m.samplePosition);
        midi.swapWith (out); return;
    }
    arpWasOn = true;

    double bpm = 124.0;
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
            if (auto b = pos->getBpm()) bpm = juce::jlimit (40.0, 240.0, *b);
    const double stepLen = sr * 60.0 / bpm / 4.0;

    auto it = midi.begin();
    for (int s = 0; s < numSamples; ++s)
    {
        while (it != midi.end() && (*it).samplePosition <= s)
        {
            auto m = (*it).getMessage();
            if (m.isNoteOn()) { if (held.empty()) { arpPhase = stepLen; arpStep = 0; } held.push_back (m.getNoteNumber()); std::sort (held.begin(), held.end()); }
            else if (m.isNoteOff()) held.erase (std::remove (held.begin(), held.end(), m.getNoteNumber()), held.end());
            else out.addEvent (m, s);
            ++it;
        }
        if (held.empty())
        {
            if (arpNote >= 0) { out.addEvent (juce::MidiMessage::noteOff (1, arpNote), s); arpNote = -1; }
            continue;
        }
        arpPhase += 1.0;
        if (arpPhase >= stepLen)
        {
            arpPhase -= stepLen;
            if (arpNote >= 0) out.addEvent (juce::MidiMessage::noteOff (1, arpNote), s);
            const int n = (int) held.size(), i = arpStep++ % (n * 2);
            arpNote = juce::jlimit (0, 127, held[(size_t) (i % n)] + (i >= n ? 12 : 0));
            out.addEvent (juce::MidiMessage::noteOn (1, arpNote, (juce::uint8) 100), s);
        }
    }
    midi.swapWith (out);
}

void DurumLabsProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const int n = buffer.getNumSamples();
    buffer.clear();
    if (n == 0) return;

    keyboardState.processNextMidiBuffer (midi, 0, n, true);

    // MIDI learn / CC
    for (const auto m : midi)
    {
        auto msg = m.getMessage();
        if (! msg.isController()) continue;
        const int cc = msg.getControllerNumber();
        if (midiLearn.load() && learnTarget.load() >= 0)
        {
            ccTarget[(size_t) cc] = learnTarget.load(); lastLearned = cc; midiLearn = false;
        }
        else if (const int t = ccTarget[(size_t) cc].load(); t >= 0 && t < paramList.size())
            paramList[t]->setValueNotifyingHost ((float) msg.getControllerValue() / 127.0f);
    }

    handleArp (midi, n);

    if (mono.getNumSamples() < n) mono.setSize (1, n, false, false, true);
    mono.clear (0, n);
    synth.renderNextBlock (mono, midi, 0, n);

    // Pointeurs de paramètres mis en cache (pas de recherche par nom dans le thread audio)
    if (rp_.master == nullptr)
    {
        rp_.meat = apvts.getRawParameterValue (pid::meat);     rp_.cook = apvts.getRawParameterValue (pid::cook);
        rp_.spice = apvts.getRawParameterValue (pid::spice);   rp_.gx = apvts.getRawParameterValue (pid::grainX);
        rp_.gy = apvts.getRawParameterValue (pid::grainY);     rp_.cho = apvts.getRawParameterValue (pid::chorus);
        rp_.fla = apvts.getRawParameterValue (pid::flanger);   rp_.rev = apvts.getRawParameterValue (pid::reverb);
        rp_.master = apvts.getRawParameterValue (pid::master);
    }
    auto get = [&] (std::atomic<float>* a) { return a->load(); };

    // Viande
    static const float sizeMin[] { .025f, .05f, .12f, .1f }, sizeMax[] { .12f, .24f, .45f, .1f }, dens[] { 45, 28, 14, 0 }, jit[] { .8f, 4, .15f, 0 };
    const int meat = (int) get (rp_.meat);
    const float cook = get (rp_.cook), spice = get (rp_.spice), gy = get (rp_.gy);
    Granular::Params gp;
    gp.mix = meat == 3 ? 0.0f : cook;
    gp.dens = dens[meat] * (0.5f + cook);
    gp.size = sizeMin[meat] + (sizeMax[meat] - sizeMin[meat]) * (1.0f - gy);
    gp.spread = get (rp_.gx) * 0.9f;
    gp.jit = jit[meat] * (0.3f + spice * 1.7f);
    granular.set (gp);

    auto* L = buffer.getWritePointer (0);
    auto* R = buffer.getWritePointer (1);
    granular.process (mono.getReadPointer (0), L, R, n);

    // Fluidité
    const float cho = get (rp_.cho), fla = get (rp_.fla), rev = get (rp_.rev);
    if (cho > 0.001f)
    {
        chorus.setMix (cho * 0.5f);
        juce::dsp::AudioBlock<float> block (buffer);
        auto sub = block.getSubBlock (0, (size_t) n);
        chorus.process (juce::dsp::ProcessContextReplacing<float> (sub));
    }
    flanger.process (L, R, n, fla);
    juce::Reverb::Parameters rp;
    rp.roomSize = 0.78f; rp.damping = 0.45f; rp.width = 1.0f;
    rp.wetLevel = rev * 0.55f; rp.dryLevel = 1.0f - rev * 0.4f;
    reverb.setParameters (rp);
    if (rev > 0.001f) reverb.processStereo (L, R, n);

    // Master + limiteur doux
    // Master : -3 dB fixes (demande Room Labs : niveau comparable aux instruments Korg & co),
    // Volume jusqu'à +6 dB, écrêtage doux seulement au-dessus de -1 dBFS (rien n'écrase en dessous).
    const float v = get (rp_.master);
    masterGain.setTargetValue (std::pow (v / 0.75f, 2.4f) * 0.9f * 0.7079f);   // 0.9 = ancien gain nominal (0,75 x 1,2)
    auto softClip = [] (float x)
    {
        const float a = std::abs (x), k = 0.891f;
        if (a <= k) return x;
        return std::copysign (k + (1.0f - k) * std::tanh ((a - k) / (1.0f - k)), x);
    };
    float peak = 0;
    int sw = scopeWrite.load();
    for (int i = 0; i < n; ++i)
    {
        const float g = masterGain.getNextValue();
        L[i] = softClip (L[i] * g); R[i] = softClip (R[i] * g);
        peak = juce::jmax (peak, std::abs (L[i]));
        if ((i & 3) == 0) { scope[sw] = L[i]; sw = (sw + 1) % scopeSize; }
    }
    scopeWrite = sw;
    level = juce::jmax (peak, level.load() * 0.9f);
    if (! license.allowed())
    {
        if (wasLicensed) buffer.applyGainRamp (0, n, 1.0f, 0.0f); else buffer.clear();
        wasLicensed = false;
    }
    else wasLicensed = true;
}

//==============================================================================
void DurumLabsProcessor::loadPreset (int index)
{
    const auto& ps = factoryPresets();
    index = (index % (int) ps.size() + (int) ps.size()) % (int) ps.size();
    presetIndex = index;
    const auto& p = ps[(size_t) index];
    auto set = [&] (const char* id, float plain)
    {
        if (auto* prm = apvts.getParameter (id)) prm->setValueNotifyingHost (prm->convertTo0to1 (plain));
    };
    set (pid::instrument, (float) recipeIndex (p.inst));
    set (pid::sauce1, (float) p.s1); set (pid::sauce2, (float) p.s2);
    set (pid::dose1, p.d1); set (pid::dose2, p.d2);
    set (pid::meat, (float) p.meat); set (pid::grainX, p.gx); set (pid::grainY, p.gy); set (pid::cook, p.cook);
    set (pid::reverb, p.rev); set (pid::chorus, p.cho); set (pid::flanger, p.fla);
    apvts.state.setProperty ("preset", index, nullptr);
}

void DurumLabsProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    auto state = apvts.copyState();
    juce::StringArray cc;
    for (int i = 0; i < 128; ++i) if (ccTarget[(size_t) i] >= 0) cc.add (juce::String (i) + ":" + juce::String (ccTarget[(size_t) i].load()));
    state.setProperty ("cc", cc.joinIntoString (","), nullptr);
    state.setProperty ("preset", presetIndex.load(), nullptr);
    if (auto xml = state.createXml()) copyXmlToBinary (*xml, dest);
}

void DurumLabsProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (apvts.state.getType()))
        {
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
            presetIndex = (int) apvts.state.getProperty ("preset", 0);
            for (auto& c : ccTarget) c = -1;
            for (auto& s : juce::StringArray::fromTokens (apvts.state.getProperty ("cc").toString(), ",", ""))
                if (s.contains (":"))
                {
                    const int c = s.upToFirstOccurrenceOf (":", false, false).getIntValue();
                    if (c >= 0 && c < 128) ccTarget[(size_t) c] = s.fromFirstOccurrenceOf (":", false, false).getIntValue();
                }
        }
}

juce::AudioProcessorEditor* DurumLabsProcessor::createEditor() { return new DurumLabsEditor (*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new DurumLabsProcessor(); }
