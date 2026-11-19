#include "PluginEditor.h"
#include "Presets.h"

using namespace durum;

static juce::Font uiFont (float size, bool bold = false) { return juce::FontOptions (size, bold ? juce::Font::bold : juce::Font::plain); }

//==============================================================================
ControlPanel::ControlPanel (DurumLabsProcessor& p)
    : bar (p), proc (p), sauce (p), viande (p), fluid (p)
{
    fillInstrumentBox();
    addAndMakeVisible (instrument);
    instAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, pid::instrument, instrument);

    for (int i = 0; i < (int) factoryPresets().size(); ++i) preset.addItem (juce::String::fromUTF8 (factoryPresets()[(size_t) i].name), i + 1);
    preset.onChange = [this] { if (preset.getSelectedItemIndex() >= 0 && preset.getSelectedItemIndex() != proc.currentPreset()) proc.loadPreset (preset.getSelectedItemIndex()); refresh(); };
    addChildComponent (preset);

    auto stepInst = [this] (int d)
    {
        auto* prm = proc.apvts.getParameter (pid::instrument);
        const int n = (int) recipes().size(), cur = proc.instrumentIndex();
        prm->setValueNotifyingHost (prm->convertTo0to1 ((float) ((cur + d + n) % n)));
    };
    iPrev.onClick = [stepInst] { stepInst (-1); };
    iNext.onClick = [stepInst] { stepInst (1); };
    pPrev.onClick = [this] { proc.loadPreset (proc.currentPreset() - 1); refresh(); };
    pNext.onClick = [this] { proc.loadPreset (proc.currentPreset() + 1); refresh(); };
    bar.onPresetStep = [this] (int d) { proc.loadPreset (proc.currentPreset() + d); refresh(); };
    bar.onSettings = [this] { if (onSettings) onSettings(); };
    back.onClick = [this] { if (onBack) onBack(); };
    for (auto* b : { &iPrev, &iNext }) addAndMakeVisible (*b);
    for (auto* b : { &pPrev, &pNext, &back }) addChildComponent (*b);
    for (int i = 0; i < 3; ++i) { addAndMakeVisible (tabs[i]); tabs[i].onClick = [this, i] { if (onTab) onTab (i); }; }
    addChildComponent (sauce); addChildComponent (viande); addChildComponent (fluid); addChildComponent (bar);
    refresh();
}

void ControlPanel::fillInstrumentBox()
{
    juce::String cat;
    int id = 1;
    for (auto& r : recipes())
    {
        if (r.cat != cat) { instrument.addSectionHeading (r.cat); cat = r.cat; }
        instrument.addItem (r.name, id++);
    }
}

void ControlPanel::setOpenLayout (bool o)
{
    openLayout = o;
    for (auto* c : std::initializer_list<juce::Component*> { &preset, &pPrev, &pNext, &back, &bar }) c->setVisible (o);
    resized(); repaint();
}

void ControlPanel::setTab (int t)
{
    tab = t;
    for (int i = 0; i < 3; ++i) tabs[i].setToggleState (i == t, juce::dontSendNotification);
    sauce.setVisible (openLayout && t == 0);
    viande.setVisible (openLayout && t == 1);
    fluid.setVisible (openLayout && t == 2);
}

void ControlPanel::setContentAlpha (float a)
{
    for (auto* c : getChildren()) c->setAlpha (a);
}

void ControlPanel::refresh()
{
    preset.setSelectedItemIndex (proc.currentPreset(), juce::dontSendNotification);
    bar.setPresetName (preset.getText());
    vu = proc.level.load();
    repaint (summaryArea.getUnion (vuArea));
}

void ControlPanel::paint (juce::Graphics& g)
{
    const auto& k = currentSkin (*this);
    auto r = getLocalBounds().toFloat().reduced (2);
    g.setColour (k.panel.withAlpha (0.4f)); g.fillRoundedRectangle (r.expanded (2), 26);
    g.setGradientFill (juce::ColourGradient (k.panel.interpolatedWith (juce::Colours::white, 0.08f), 0, r.getY(), k.panel, 0, r.getBottom(), false));
    g.fillRoundedRectangle (r, 24);
    g.setColour (k.metal.withAlpha (0.85f)); g.drawRoundedRectangle (r, 24, 2);

    // logo
    g.setFont (juce::FontOptions (juce::Font::getDefaultSerifFontName(), openLayout ? 24.0f : 30.0f, juce::Font::bold));
    if (openLayout)
    {
        const float tw = 230;
        auto lr = logoArea.toFloat();
        float x = lr.getCentreX() - tw * 0.5f;
        drawLogo (g, { x, lr.getY() + 2, 40, 36 }, k);
        g.setColour (k.accent); g.drawText ("DURUM", juce::Rectangle<float> (x + 50, lr.getY(), 120, lr.getHeight()), juce::Justification::centredLeft);
        g.setColour (k.metal); g.setFont (uiFont (12, true));
        g.drawText ("L A B S", juce::Rectangle<float> (x + 170, lr.getY() + 4, 70, lr.getHeight()), juce::Justification::centredLeft);
    }
    else
    {
        auto lr = logoArea.toFloat();
        drawLogo (g, { lr.getCentreX() - 27, lr.getY(), 54, 46 }, k);
        g.setColour (k.accent); g.drawText ("DURUM", lr.withTrimmedTop (48).withHeight (32), juce::Justification::centred);
        g.setColour (k.metal); g.setFont (uiFont (12, true));
        g.drawText ("L  A  B  S", lr.withTrimmedTop (80).withHeight (14), juce::Justification::centred);
    }

    g.setColour (k.ink.withAlpha (0.7f)); g.setFont (uiFont (10, true));
    g.drawText ("INSTRUMENT", instrument.getX(), instrument.getY() - 16, 120, 14, juce::Justification::left);
    if (openLayout) g.drawText ("PRESET", preset.getX(), preset.getY() - 16, 120, 14, juce::Justification::left);

    if (! openLayout)
    {
        auto s = summaryArea.toFloat();
        g.setColour (juce::Colours::black.withAlpha (0.28f)); g.fillRoundedRectangle (s, 12);
        auto get = [&] (const char* id) { return proc.apvts.getRawParameterValue (id)->load(); };
        juce::StringArray sc;
        for (int i = 0; i < 2; ++i) if (proc.sauce (i) > 0) sc.add (sauceLabels()[proc.sauce (i)]);
        const juce::String rows[4][2] {
            { "Preset", preset.getText().isNotEmpty() ? preset.getText() : juce::String::fromUTF8 (factoryPresets()[(size_t) proc.currentPreset()].name) },
            { "Sauce", sc.isEmpty() ? juce::String ("aucune") : sc.joinIntoString (" + ") },
            { "Viande", meatLabels()[(int) get (pid::meat)] },
            { juce::String::fromUTF8 ("Fluidité"), "Rev " + juce::String (juce::roundToInt (get (pid::reverb) * 100)) + " - Cho " + juce::String (juce::roundToInt (get (pid::chorus) * 100)) + " - Fla " + juce::String (juce::roundToInt (get (pid::flanger) * 100)) } };
        auto rr = s.reduced (10, 8);
        const float rh = rr.getHeight() / 4;
        for (int i = 0; i < 4; ++i)
        {
            auto line = rr.removeFromTop (rh);
            g.setColour (k.ink.withAlpha (0.7f)); g.setFont (uiFont (11.5f));
            g.drawText (rows[i][0], line.removeFromLeft (56), juce::Justification::centredLeft);
            g.setColour (k.accent); g.setFont (uiFont (11.5f, true));
            g.drawFittedText (rows[i][1], line.toNearestInt(), juce::Justification::centredLeft, 1, 0.8f);
        }
        auto v = vuArea.toFloat();
        g.setColour (k.ink.withAlpha (0.6f)); g.setFont (uiFont (10, true));
        g.drawText ("NIVEAU", v.removeFromTop (14), juce::Justification::left);
        g.setColour (juce::Colours::black.withAlpha (0.35f)); g.fillRoundedRectangle (v.withHeight (6), 3);
        g.setColour (k.accent); g.fillRoundedRectangle (v.withHeight (6).withWidth (v.getWidth() * juce::jmin (1.0f, vu * 1.6f)), 3);
    }
    else
    {
        g.setColour (juce::Colours::black.withAlpha (0.28f)); g.fillRoundedRectangle (contentArea.toFloat(), 16);
        g.setColour (k.metal.withAlpha (0.35f)); g.drawRoundedRectangle (contentArea.toFloat(), 16, 1);
    }
}

void ControlPanel::resized()
{
    auto r = getLocalBounds().reduced (18, 16);
    if (! openLayout)
    {
        logoArea = r.removeFromTop (96);
        r.removeFromTop (22);
        auto row = r.removeFromTop (34);
        iPrev.setBounds (row.removeFromLeft (28)); iNext.setBounds (row.removeFromRight (28));
        instrument.setBounds (row.reduced (3, 0));
        r.removeFromTop (14);
        for (auto& t : tabs) { t.setBounds (r.removeFromTop (40)); r.removeFromTop (8); }
        vuArea = r.removeFromBottom (22);
        r.removeFromBottom (8);
        summaryArea = r.withTrimmedTop (4);
        contentArea = {};
    }
    else
    {
        back.setBounds (r.getX(), r.getY() + 4, 76, 26);
        logoArea = r.removeFromTop (40);
        r.removeFromTop (22);
        auto row = r.removeFromTop (32);
        auto left = row.removeFromLeft (row.getWidth() / 2).withTrimmedRight (8), right = row.withTrimmedLeft (8);
        iPrev.setBounds (left.removeFromLeft (28)); iNext.setBounds (left.removeFromRight (28)); instrument.setBounds (left.reduced (3, 0));
        pPrev.setBounds (right.removeFromLeft (28)); pNext.setBounds (right.removeFromRight (28)); preset.setBounds (right.reduced (3, 0));
        r.removeFromTop (12);
        auto tr = r.removeFromTop (40);
        const int tw = (tr.getWidth() - 16) / 3;
        for (int i = 0; i < 3; ++i) tabs[i].setBounds (tr.getX() + i * (tw + 8), tr.getY(), tw, 40);
        bar.setBounds (r.removeFromBottom (34));
        r.removeFromBottom (10); r.removeFromTop (10);
        contentArea = r;
        auto inner = r.reduced (12);
        sauce.setBounds (inner); viande.setBounds (inner); fluid.setBounds (inner);
    }
}

//==============================================================================
DurumLabsEditor::DurumLabsEditor (DurumLabsProcessor& p)
    : AudioProcessorEditor (p), proc (p), panel (p), keyboard (p.keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard)
{
    setLookAndFeel (&laf);
    addAndMakeVisible (root);
    root.addAndMakeVisible (shell);
    root.addAndMakeVisible (panel);
    root.addAndMakeVisible (keyboard);
    keyboard.setAvailableRange (36, 96);
    keyboard.setLowestVisibleKey (48);
    keyboard.setKeyWidth (28);

    panel.onTab = [this] (int t) { openTab (tab == t ? -1 : t); };
    panel.onBack = [this] { openTab (-1); };
    panel.onSettings = [this] { showSettings(); };
    applySkin (proc.apvts.state.getProperty ("skin", "gold_spice").toString());
    panel.setOpenLayout (false);
    panel.setTab (-1);

    setResizable (true, true);
    setResizeLimits (DurumShell::rootW / 2, DurumShell::rootH / 2, DurumShell::rootW * 2, DurumShell::rootH * 2);
    if (auto* c = getConstrainer()) c->setFixedAspectRatio ((double) DurumShell::rootW / DurumShell::rootH);
    setSize ((int) (DurumShell::rootW * 0.9), (int) (DurumShell::rootH * 0.9));
    startTimerHz (60);
}

DurumLabsEditor::~DurumLabsEditor() { setLookAndFeel (nullptr); }

void DurumLabsEditor::resized()
{
    root.setBounds (0, 0, DurumShell::rootW, DurumShell::rootH);
    root.setTransform (juce::AffineTransform::scale ((float) getWidth() / DurumShell::rootW, (float) getHeight() / DurumShell::rootH));
    shell.setBounds (0, 0, DurumShell::rootW, DurumShell::rootH);
    keyboard.setBounds (30, DurumShell::rootH - 104, DurumShell::rootW - 60, 96);
    panel.setBounds (shell.panelRect());
}

void DurumLabsEditor::applySkin (const juce::String& id)
{
    const auto& k = skinById (id);
    laf.setSkin (k);
    shell.setSkin (k);
    proc.apvts.state.setProperty ("skin", k.id, nullptr);
    keyboard.setColour (juce::MidiKeyboardComponent::keyDownOverlayColourId, k.accent.withAlpha (0.8f));
    keyboard.setColour (juce::MidiKeyboardComponent::mouseOverKeyOverlayColourId, k.accent.withAlpha (0.25f));
    root.sendLookAndFeelChange();
    panel.resized();
    root.repaint();
}

void DurumLabsEditor::showSettings()
{
    juce::PopupMenu m;
    m.addSectionHeader ("Skin");
    const auto cur = proc.apvts.state.getProperty ("skin").toString();
    for (int i = 0; i < (int) skins().size(); ++i) m.addItem (i + 1, skins()[(size_t) i].label, true, skins()[(size_t) i].id == cur);
    m.addSeparator();
    m.addItem (100, "Le durum vibre quand on joue", true, (bool) proc.apvts.state.getProperty ("hit", true));
    m.addItem (101, juce::String::fromUTF8 ("Fumée sur le Synthé Proute"), true, (bool) proc.apvts.state.getProperty ("smoke", true));
    m.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&panel.bar), [this] (int r)
    {
        if (r >= 1 && r <= (int) skins().size()) applySkin (skins()[(size_t) r - 1].id);
        if (r == 100) proc.apvts.state.setProperty ("hit", ! (bool) proc.apvts.state.getProperty ("hit", true), nullptr);
        if (r == 101) proc.apvts.state.setProperty ("smoke", ! (bool) proc.apvts.state.getProperty ("smoke", true), nullptr);
    });
}

void DurumLabsEditor::openTab (int t)
{
    const bool wasOpen = tab >= 0, willOpen = t >= 0;
    tab = t;
    if (wasOpen != willOpen)
    {
        openTarget = willOpen ? 1.0f : 0.0f;
        anim = 0;
        panel.setContentAlpha (0.0f);
        panel.setOpenLayout (willOpen);
    }
    panel.setTab (t);
}

void DurumLabsEditor::timerCallback()
{
    const float dt = 1.0f / 60.0f;
    // animation de déroulé (0,75 s, ease in-out)
    if (anim < 1.0f)
    {
        anim = juce::jmin (1.0f, anim + dt / 0.75f);
        const float e = anim < 0.5f ? 4 * anim * anim * anim : 1 - std::pow (-2 * anim + 2, 3.0f) / 2;
        open = openTarget > 0.5f ? e : 1.0f - e;
        panel.setBounds (shell.panelRect());
        panel.setContentAlpha (juce::jlimit (0.0f, 1.0f, (anim - 0.55f) / 0.45f));
    }

    // respiration + réaction aux notes
    breathPh += dt / 4.5f; if (breathPh > 1) breathPh -= 1;
    const int nc = proc.noteCounter.load();
    if (nc != lastNotes) { lastNotes = nc; if ((bool) proc.apvts.state.getProperty ("hit", true)) hit = 0.012f; }
    hit *= 0.85f;
    const int pc = proc.proutCounter.load();
    if (pc != lastProut) { lastProut = pc; if ((bool) proc.apvts.state.getProperty ("smoke", true)) shell.addSmoke(); }
    shell.tickSmoke (dt);
    shell.setAnim (open, anim < 1.0f ? anim : -1.0f, 0.003f * (1 - std::cos (juce::MathConstants<float>::twoPi * breathPh)), hit);

    panel.bar.setMidiState (proc.midiLearn.load(), proc.lastLearned.load());
    panel.refresh();
    if (tab == 1) panel.tick();
}
