#pragma once
#include "PluginProcessor.h"
#include "gui/Skins.h"
#include "gui/DurumShell.h"
#include "gui/Panels.h"

namespace durum
{
// Le panneau central : vue showroom (fermée) ou vue ouverte avec un onglet.
class ControlPanel : public juce::Component
{
public:
    explicit ControlPanel (DurumLabsProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;
    void setOpenLayout (bool open);
    void setTab (int tab);           // -1 aucun, 0 sauce, 1 viande, 2 fluidité
    void setContentAlpha (float a);
    void refresh();                  // texte preset / résumé / VU
    void tick() { viande.tick(); }

    std::function<void (int)> onTab;
    std::function<void()> onBack, onSettings;
    BottomBar bar;

private:
    void fillInstrumentBox();
    DurumLabsProcessor& proc;
    bool openLayout = false; int tab = -1;
    juce::ComboBox instrument, preset;
    juce::TextButton iPrev { juce::String::fromUTF8 ("◀") }, iNext { juce::String::fromUTF8 ("▶") },
                     pPrev { juce::String::fromUTF8 ("◀") }, pNext { juce::String::fromUTF8 ("▶") },
                     back { juce::String::fromUTF8 ("Replier") };
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> instAtt;
    TabButton tabs[3] { { "SAUCE", 0 }, { "VIANDE", 1 }, { juce::String::fromUTF8 ("FLUIDITÉ"), 2 } };
    SaucePanel sauce; ViandePanel viande; FluiditePanel fluid;
    juce::Rectangle<int> logoArea, summaryArea, vuArea, contentArea;
    float vu = 0;
};
} // namespace durum

class DurumLabsEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit DurumLabsEditor (DurumLabsProcessor&);
    ~DurumLabsEditor() override;
    void paint (juce::Graphics&) override {}
    void resized() override;

    void openTab (int tab);          // public pour les tests
    void finishAnimation() { while (anim < 1.0f) timerCallback(); }

private:
    void timerCallback() override;
    void applySkin (const juce::String& id);
    void showSettings();

    DurumLabsProcessor& proc;
    durum::DurumLAF laf;
    juce::Component root;
    durum::DurumShell shell;
    durum::ControlPanel panel;
    juce::MidiKeyboardComponent keyboard;

    int tab = -1;
    float open = 0, openTarget = 0, anim = 1, breathPh = 0, hit = 0;
    int lastNotes = 0, lastProut = 0;
    juce::TooltipWindow tooltips { this };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DurumLabsEditor)
};
