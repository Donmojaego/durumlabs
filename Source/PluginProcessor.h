#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include "Params.h"
#include "dsp/Instruments.h"
#include "dsp/Fx.h"
#include "dsp/SampleBank.h"
#include "RLLicense.h"
#include <atomic>
#include <map>

class DurumLabsProcessor;

// Une voix = l'instrument + jusqu'à 2 couches "sauce"
class DurumVoice : public juce::SynthesiserVoice
{
public:
    explicit DurumVoice (DurumLabsProcessor& p) : proc (p) {}
    bool canPlaySound (juce::SynthesiserSound*) override { return true; }
    void startNote (int midiNote, float velocity, juce::SynthesiserSound*, int) override;
    void stopNote (float, bool allowTailOff) override;
    void pitchWheelMoved (int) override {}
    void controllerMoved (int, int) override {}
    using juce::SynthesiserVoice::renderNextBlock;
    void renderNextBlock (juce::AudioBuffer<float>&, int startSample, int numSamples) override;
    void setCurrentPlaybackSampleRate (double sr) override;
private:
    DurumLabsProcessor& proc;
    durum::LayerGen layers[3];
};

struct DurumSound : public juce::SynthesiserSound
{
    bool appliesToNote (int) override { return true; }
    bool appliesToChannel (int) override { return true; }
};

class DurumLabsProcessor : public juce::AudioProcessor,
                           private juce::AudioProcessorListener
{
public:
    DurumLabsProcessor();
    ~DurumLabsProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    using juce::AudioProcessor::processBlock;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Durum Labs"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 3.0; }

    // Pas de liste de programmes côté hôte (stabilité FL Studio) : presets gérés dans le GUI.
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    void loadPreset (int index);
    int currentPreset() const { return presetIndex.load(); }

    juce::AudioProcessorValueTreeState apvts;
    juce::SharedResourcePointer<durum::SampleBank> sampleBank;   // samples partagés par toutes les instances
    rl::License license;                                          // Moonbase (réglages : licensing.json)
    juce::MidiKeyboardState keyboardState;

    // pour le GUI
    std::atomic<float> level { 0.0f };
    std::atomic<int> noteCounter { 0 }, proutCounter { 0 };
    std::atomic<bool> midiLearn { false };
    std::atomic<int> lastLearned { -1 }; // n° de CC appris (pour l'affichage)

    // pour les voix
    int instrumentIndex() const { return (int) apvts.getRawParameterValue (pid::instrument)->load(); }
    int sauce (int i) const { return (int) apvts.getRawParameterValue (i ? pid::sauce2 : pid::sauce1)->load(); }
    float dose (int i) const { return apvts.getRawParameterValue (i ? pid::dose2 : pid::dose1)->load(); }

    // waveform pour la grille granulaire
    static constexpr int scopeSize = 512;
    float scope[scopeSize] {};
    std::atomic<int> scopeWrite { 0 };

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    void audioProcessorParameterChanged (juce::AudioProcessor*, int, float) override {}
    void audioProcessorChanged (juce::AudioProcessor*, const juce::AudioProcessorListener::ChangeDetails&) override {}
    void audioProcessorParameterChangeGestureBegin (juce::AudioProcessor*, int index) override;
    void handleArp (juce::MidiBuffer& midi, int numSamples);

    juce::Synthesiser synth;
    struct { std::atomic<float> *meat = nullptr, *cook = nullptr, *spice = nullptr, *gx = nullptr, *gy = nullptr,
             *cho = nullptr, *fla = nullptr, *rev = nullptr, *master = nullptr; } rp_;
    durum::Granular granular;
    durum::Flanger flanger;
    juce::dsp::Chorus<float> chorus;
    juce::Reverb reverb;
    juce::AudioBuffer<float> mono;
    juce::SmoothedValue<float> masterGain;
    double sr = 44100.0;
    bool wasLicensed = true;
    std::atomic<int> presetIndex { 0 };

    // arpégiateur
    std::vector<int> held; int arpStep = 0; double arpPhase = 0; int arpNote = -1; bool arpWasOn = false;

    // MIDI learn : CC -> paramètre
    std::array<std::atomic<int>, 128> ccTarget;
    std::atomic<int> learnTarget { -1 };
    juce::Array<juce::RangedAudioParameter*> paramList;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DurumLabsProcessor)
};
