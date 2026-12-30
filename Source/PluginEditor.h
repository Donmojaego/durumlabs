#pragma once
#include "PluginProcessor.h"
#include "gui/Skins.h"
#include "gui/DurumShell.h"
#include "gui/Panels.h"
#include "gui/Keyboard.h"
#include "gui/SkinPicker.h"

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
    void rebuildLists (bool force = false);
    void selectFamily (int familyIndex);
    void selectInstrument (int recipeIdx);
    juce::Array<int> instrumentsOf (const juce::String& fam) const;
    juce::Array<int> presetsOf (int recipeIdx) const;
    juce::StringArray families;
    int shownInstrument = -1, shownPreset = -1;
    DurumLabsProcessor& proc;
    bool openLayout = false; int tab = -1;
    juce::ComboBox family, instrument, preset;
    juce::ArrowButton fPrev { "fprev", 0.5f, juce::Colour (0xffE7B04C) }, fNext { "fnext", 0.0f, juce::Colour (0xffE7B04C) },
                      iPrev { "prev", 0.5f, juce::Colour (0xffE7B04C) }, iNext { "next", 0.0f, juce::Colour (0xffE7B04C) },
                      pPrev { "pprev", 0.5f, juce::Colour (0xffE7B04C) }, pNext { "pnext", 0.0f, juce::Colour (0xffE7B04C) };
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
    void setAnimForTest (float p, bool kbdHidden) { P = PT = p; proc.apvts.state.setProperty ("kbdHidden", kbdHidden, nullptr); kbdPos = kbdHidden ? 0.0f : 1.0f; layoutKeyboard(); timerCallback(); }
    void finishAnimation() { for (int i = 0; i < 200 && P != PT; ++i) timerCallback(); timerCallback(); }

private:
    void timerCallback() override { tick (1.0f / 60.0f); }
    void tick (float dt);
    double lastFrameMs = 0;
    float idleAcc = 0;
    bool isIdle() const { return P == PT && (kbdPos == 0.0f || kbdPos == 1.0f) && hit < 0.0005f; }
    void applySkin (const juce::String& id);
    void showSettings();

    DurumLabsProcessor& proc;
    durum::DurumLAF laf;
    juce::Component root;
    durum::DurumShell shell;
    durum::ControlPanel panel;
    durum::KeyboardDrawer keyboard;
    juce::TextButton kbdToggle;
    juce::Label signature;
    float kbdPos = 0.0f;          // 1 = clavier visible, 0 = caché
    void layoutKeyboard();

    int tab = -1;
    float P = 0, PT = 0, breathPh = 0, hit = 0;
    int lastNotes = 0, lastProut = 0;
    juce::TooltipWindow tooltips { this };
    juce::VBlankAttachment vblank { this, [this]
    {
        const double now = juce::Time::getMillisecondCounterHiRes();
        const float dt = lastFrameMs > 0 ? (float) juce::jlimit (0.0, 0.05, (now - lastFrameMs) / 1000.0) : 1.0f / 60.0f;
        lastFrameMs = now;
        // Économie CPU/GPU : rien quand la fenêtre est cachée ; au repos (pas de déroulé,
        // clavier immobile), l'animation de respiration tourne à 30 images/s au lieu de 60-144.
        if (! isShowing()) return;
        idleAcc += dt;
        if (isIdle() && idleAcc < 1.0f / 30.0f) return;
        tick (idleAcc); idleAcc = 0;
    } };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DurumLabsEditor)
};
