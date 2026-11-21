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
    bar.onBack = [this] { if (onBack) onBack(); };
    for (auto* b : { &iPrev, &iNext }) addAndMakeVisible (*b);
    for (auto* b : { &pPrev, &pNext }) addChildComponent (*b);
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
    for (auto* c : std::initializer_list<juce::Component*> { &preset, &pPrev, &pNext, &bar }) c->setVisible (o);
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
    setAlpha (a);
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
    const juce::Colour gold (0xffE7B04C), goldDim (0xffC98B3E);
    auto title = [&] (juce::Rectangle<float> r, const juce::String& t, float size, juce::Justification j)
    {
        g.setFont (juce::FontOptions (juce::Font::getDefaultSerifFontName(), size, juce::Font::bold));
        g.setColour (juce::Colour (0xff4a1408)); g.drawText (t, r.translated (0, 2), j);
        g.setColour (gold); g.drawText (t, r, j);
    };
    auto lr = logoArea.toFloat();
    if (openLayout)
    {
        const float tw = 240, x = lr.getCentreX() - tw * 0.5f;
        drawLogo (g, { x, lr.getY() + 3, 34, 30 }, Skin { k.id, {}, k.base, k.panel, gold, goldDim, k.ink, k.spot, k.bg1, k.bg2 });
        title ({ x + 42, lr.getY(), 210, lr.getHeight() }, "DURUM LABS", 28, juce::Justification::centredLeft);
    }
    else
    {
        drawLogo (g, { lr.getCentreX() - 23, lr.getY(), 46, 40 }, Skin { k.id, {}, k.base, k.panel, gold, goldDim, k.ink, k.spot, k.bg1, k.bg2 });
        title (lr.withTrimmedTop (42).withHeight (30), "DURUM", 30, juce::Justification::centred);
        title (lr.withTrimmedTop (70).withHeight (22), "L A B S", 19, juce::Justification::centred);
    }

    g.setColour (goldDim); g.setFont (uiFont (10, true));
    g.drawText ("INSTRUMENT", openLayout ? iPrev.getX() : instrument.getX(), instrument.getY() - 15, openLayout ? 120 : instrument.getWidth(), 13,
                openLayout ? juce::Justification::left : juce::Justification::centred);
    if (openLayout) g.drawText ("PRESET", pPrev.getX(), preset.getY() - 15, 120, 13, juce::Justification::left);

    if (! openLayout)
    {
        auto s = summaryArea.toFloat();
        g.setColour (juce::Colour (0x730f0202)); g.fillRoundedRectangle (s, 10);
        g.setColour (juce::Colour (0x40E7B04C)); g.drawRoundedRectangle (s, 10, 1);
        auto get = [&] (const char* id) { return proc.apvts.getRawParameterValue (id)->load(); };
        juce::StringArray sc;
        for (int i = 0; i < 2; ++i) if (proc.sauce (i) > 0) sc.add (sauceLabels()[proc.sauce (i)]);
        const juce::String rows[4][2] {
            { "Preset", juce::String::fromUTF8 (factoryPresets()[(size_t) proc.currentPreset()].name) },
            { "Section", tab == 0 ? juce::String ("Sauce") : tab == 1 ? juce::String ("Viande") : tab == 2 ? juce::String::fromUTF8 ("Fluidité") : juce::String ("Showroom") },
            { "Sauce", sc.isEmpty() ? juce::String ("aucune") : sc.joinIntoString (" + ") },
            { "Viande", meatLabels()[(int) get (pid::meat)] } };
        auto rr = s.reduced (10, 7);
        const float rh = rr.getHeight() / 4;
        for (int i = 0; i < 4; ++i)
        {
            auto line = rr.removeFromTop (rh);
            g.setColour (goldDim); g.setFont (uiFont (11));
            g.drawText (rows[i][0], line.removeFromLeft (50), juce::Justification::centredLeft);
            g.setColour (k.ink); g.setFont (uiFont (11, true));
            g.drawFittedText (rows[i][1], line.toNearestInt(), juce::Justification::centredLeft, 1, 0.8f);
        }
        auto v = vuArea.toFloat().withHeight (5);
        g.setColour (juce::Colours::black.withAlpha (0.45f)); g.fillRoundedRectangle (v, 2.5f);
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xffD99423), v.getX(), 0, juce::Colour (0xffffe2a0), v.getRight(), 0, false));
        g.fillRoundedRectangle (v.withWidth (v.getWidth() * juce::jmin (1.0f, vu * 1.6f)), 2.5f);
    }
    else
    {
        auto c = contentArea.toFloat();
        g.setGradientFill (juce::ColourGradient (juce::Colour (0x8c120303), 0, c.getY(), juce::Colour (0x8c1e0605), 0, c.getBottom(), false));
        g.fillRoundedRectangle (c, 14);
        g.setColour (juce::Colour (0x59E7B04C)); g.drawRoundedRectangle (c, 14, 1);
    }
}

void ControlPanel::resized()
{
    auto r = getLocalBounds();
    if (! openLayout)
    {
        logoArea = r.removeFromTop (92);
        r.removeFromTop (18);
        auto row = r.removeFromTop (32);
        iPrev.setBounds (row.removeFromLeft (24)); iNext.setBounds (row.removeFromRight (24));
        instrument.setBounds (row.reduced (2, 0));
        r.removeFromTop (10);
        for (auto& t : tabs) { t.setBounds (r.removeFromTop (42)); r.removeFromTop (6); }
        vuArea = r.removeFromBottom (8);
        r.removeFromBottom (6);
        summaryArea = r.withTrimmedTop (2);
        contentArea = {};
    }
    else
    {
        logoArea = r.removeFromTop (36);
        r.removeFromTop (20);
        auto row = r.removeFromTop (30).reduced (22, 0);
        auto left = row.removeFromLeft (row.getWidth() / 2).withTrimmedRight (7), right = row.withTrimmedLeft (7);
        iPrev.setBounds (left.removeFromLeft (26)); iNext.setBounds (left.removeFromRight (26)); instrument.setBounds (left.reduced (2, 0));
        pPrev.setBounds (right.removeFromLeft (26)); pNext.setBounds (right.removeFromRight (26)); preset.setBounds (right.reduced (2, 0));
        r.removeFromTop (9);
        auto tr = r.removeFromTop (42);
        const int tw = (tr.getWidth() - 16) / 3;
        for (int i = 0; i < 3; ++i) tabs[i].setBounds (tr.getX() + i * (tw + 8), tr.getY(), tw, 42);
        bar.setBounds (r.removeFromBottom (36));
        r.removeFromBottom (9); r.removeFromTop (9);
        contentArea = r;
        auto inner = r.reduced (12, 10);
        sauce.setBounds (inner); viande.setBounds (inner); fluid.setBounds (inner);
    }
    for (auto* b : { &iPrev, &iNext, &pPrev, &pNext }) b->setBounds (b->getBounds().withSizeKeepingCentre (14, 14));
}

//==============================================================================
static int liveEditors = 0;

DurumLabsEditor::DurumLabsEditor (DurumLabsProcessor& p)
    : AudioProcessorEditor (p), proc (p), panel (p), keyboard (p.keyboardState)
{
    ++liveEditors;
    setLookAndFeel (&laf);
    addAndMakeVisible (root);
    root.addAndMakeVisible (shell);
    root.addAndMakeVisible (panel);
    root.addAndMakeVisible (keyboard);
    root.addAndMakeVisible (kbdToggle);
    kbdToggle.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff4a1214));
    kbdToggle.setColour (juce::TextButton::textColourOffId, juce::Colour (0xffF8E6C4));
    kbdToggle.setColour (juce::ComboBox::outlineColourId, juce::Colour (0xffb98a4b));
    kbdToggle.onClick = [this]
    {
        const bool hidden = ! (bool) proc.apvts.state.getProperty ("kbdHidden", false);
        proc.apvts.state.setProperty ("kbdHidden", hidden, nullptr);
        kbdToggle.setButtonText (hidden ? juce::String::fromUTF8 ("Afficher le clavier ▲") : juce::String::fromUTF8 ("Clavier ▼"));
    };
    {
        const bool hidden = (bool) proc.apvts.state.getProperty ("kbdHidden", false);
        kbdPos = hidden ? 0.0f : 1.0f;
        kbdToggle.setButtonText (hidden ? juce::String::fromUTF8 ("Afficher le clavier ▲") : juce::String::fromUTF8 ("Clavier ▼"));
    }

    panel.onTab = [this] (int t) { openTab (tab == t ? -1 : t); };
    panel.onBack = [this] { openTab (-1); };
    panel.onSettings = [this] { showSettings(); };
    applySkin (proc.apvts.state.getProperty ("skin", "gold_spice").toString());
    panel.setOpenLayout (false);
    panel.setTab (-1);

    setResizable (true, true);
    setResizeLimits (DurumShell::rootW / 2, DurumShell::rootH / 2, DurumShell::rootW * 2, DurumShell::rootH * 2);
    if (auto* c = getConstrainer()) c->setFixedAspectRatio ((double) DurumShell::rootW / DurumShell::rootH);
    setSize ((int) (DurumShell::rootW * 0.85), (int) (DurumShell::rootH * 0.85));
}

DurumLabsEditor::~DurumLabsEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
    root.removeAllChildren();
    if (--liveEditors == 0) durum::Assets::clearCache();
}

void DurumLabsEditor::resized()
{
    root.setBounds (0, 0, DurumShell::rootW, DurumShell::rootH);
    root.setTransform (juce::AffineTransform::scale ((float) getWidth() / DurumShell::rootW, (float) getHeight() / DurumShell::rootH));
    shell.setBounds (0, 0, DurumShell::rootW, DurumShell::rootH);
    layoutKeyboard();
    panel.setBounds (tab >= 0 ? DurumShell::openUiRect() : DurumShell::closedUiRect());
}

void DurumLabsEditor::layoutKeyboard()
{
    const int h = 118, y = DurumShell::rootH - (int) std::round ((float) (h + 2) * kbdPos);
    keyboard.setBounds (24, y, DurumShell::rootW - 48, h);
    keyboard.setVisible (kbdPos > 0.001f);
    kbdToggle.setBounds (DurumShell::rootW - 40 - 170, y - 30, 170, 24);
}

void DurumLabsEditor::applySkin (const juce::String& id)
{
    const auto& k = skinById (id);
    laf.setSkin (k);
    shell.setSkin (k);
    proc.apvts.state.setProperty ("skin", k.id, nullptr);
    root.sendLookAndFeelChange();
    panel.resized();
    root.repaint();
}

void DurumLabsEditor::showSettings()
{
    auto picker = std::make_unique<SkinPicker> (proc.apvts.state.getProperty ("skin", "gold_spice").toString(),
                                                (bool) proc.apvts.state.getProperty ("hit", true), (bool) proc.apvts.state.getProperty ("smoke", true));
    picker->onSkin = [this] (const juce::String& id) { applySkin (id); };
    picker->onHit = [this] (bool b) { proc.apvts.state.setProperty ("hit", b, nullptr); };
    picker->onSmoke = [this] (bool b) { proc.apvts.state.setProperty ("smoke", b, nullptr); };
    auto target = getLocalArea (&panel.bar, panel.bar.getLocalBounds().removeFromRight (64));
    juce::CallOutBox::launchAsynchronously (std::move (picker), target, this);
}

void DurumLabsEditor::openTab (int t)
{
    const bool wasOpen = tab >= 0, willOpen = t >= 0;
    tab = t;
    if (wasOpen != willOpen)
    {
        PT = willOpen ? 4.0f : 0.0f;
        panel.setContentAlpha (0.0f);
        panel.setOpenLayout (willOpen);
        panel.setBounds (willOpen ? DurumShell::openUiRect() : DurumShell::closedUiRect());
    }
    panel.setTab (t);
}

void DurumLabsEditor::tick (float dt)
{
    if (P != PT)
    {
        const float sp = 4.0f / 1.0f * dt;
        P = PT > P ? juce::jmin (PT, P + sp) : juce::jmax (PT, P - sp);
    }
    // contenu visible seulement quand le durum est fermé ou totalement ouvert
    const float t4 = P / 4.0f, u = t4 < 0.5f ? 4 * t4 * t4 * t4 : 1 - std::pow (-2 * t4 + 2, 3.0f) / 2;
    panel.setContentAlpha (PT > 0 ? juce::jlimit (0.0f, 1.0f, (u - 0.86f) / 0.14f) : juce::jlimit (0.0f, 1.0f, 1.0f - u / 0.18f));
    panel.setVisible (PT > 0 ? u > 0.86f : u < 0.18f);
    {
        const float target = (bool) proc.apvts.state.getProperty ("kbdHidden", false) ? 0.0f : 1.0f;
        if (std::abs (kbdPos - target) > 0.001f)
        {
            kbdPos += (target - kbdPos) * juce::jmin (1.0f, dt * 13.0f);
            if (std::abs (kbdPos - target) < 0.002f) kbdPos = target;
            layoutKeyboard();
        }
    }

    breathPh += dt / 4.5f; if (breathPh > 1) breathPh -= 1;
    const int nc = proc.noteCounter.load();
    if (nc != lastNotes) { lastNotes = nc; if ((bool) proc.apvts.state.getProperty ("hit", true)) hit = 0.008f; }
    hit *= std::pow (0.85f, dt * 60.0f);
    const int pc = proc.proutCounter.load();
    if (pc != lastProut) { lastProut = pc; if ((bool) proc.apvts.state.getProperty ("smoke", true)) shell.addSmoke(); }
    shell.tickSmoke (dt);
    shell.setAnim (P, 0.0025f * (1 - std::cos (juce::MathConstants<float>::twoPi * breathPh)), hit);

    panel.bar.setMidiState (proc.midiLearn.load(), proc.lastLearned.load());
    panel.refresh();
    if (tab == 1) panel.tick();
}
