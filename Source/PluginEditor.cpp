#include "PluginEditor.h"
#include "Presets.h"

using namespace durum;

static juce::Font uiFont (float size, bool bold = false) { return juce::FontOptions (size, bold ? juce::Font::bold : juce::Font::plain); }

//==============================================================================
ControlPanel::ControlPanel (DurumLabsProcessor& p)
    : bar (p), proc (p), sauce (p), viande (p), fluid (p)
{
    // ordre des ingrédients (familles) affiché
    static const char* order[] { "Pianos", "Pianos \xc3\xa9lectriques & Orgue", "Orientaux", "Fl\xc3\xbbtes", "Cordes", "Cuivres & Sax", "Pads",
                                 "Arp\xc3\xa9giateurs", "Risers", "Synth\xc3\xa9s", "Pluck & Lead", "Basses", "Guitares", "Bells & Mallets", "Percussions" };
    for (auto* f : order) families.addIfNotAlreadyThere (juce::String::fromUTF8 (f));
    for (auto& r : recipes()) families.addIfNotAlreadyThere (r.cat);
    for (int i = 0; i < families.size(); ++i)
        if (instrumentsOf (families[i]).isEmpty()) families.remove (i--);
    for (int i = 0; i < families.size(); ++i) family.addItem (families[i], i + 1);

    family.onChange = [this] { if (family.getSelectedItemIndex() >= 0) selectFamily (family.getSelectedItemIndex()); };
    instrument.onChange = [this] { if (instrument.getSelectedId() > 0) selectInstrument (instrument.getSelectedId() - 1); };
    preset.onChange = [this]
    {
        const int id = preset.getSelectedId() - 1;
        if (id >= 0 && id != proc.currentPreset()) { proc.loadPreset (id); refresh(); }
    };
    for (auto* c : { &family, &instrument }) addAndMakeVisible (*c);
    addChildComponent (preset);

    auto stepFamily = [this] (int d) { const int n = families.size(), cur = juce::jmax (0, family.getSelectedItemIndex()); selectFamily ((cur + d + n) % n); };
    auto stepInst = [this] (int d)
    {
        auto list = instrumentsOf (recipes()[(size_t) proc.instrumentIndex()].cat);
        const int n = list.size(), cur = juce::jmax (0, list.indexOf (proc.instrumentIndex()));
        if (n > 0) selectInstrument (list[(cur + d + n) % n]);
    };
    auto stepPreset = [this] (int d)
    {
        auto list = presetsOf (proc.instrumentIndex());
        const int n = list.size(), cur = list.indexOf (proc.currentPreset());
        if (n > 0) { proc.loadPreset (list[((cur < 0 ? 0 : cur + d) + n) % n]); refresh(); }
    };
    fPrev.onClick = [stepFamily] { stepFamily (-1); };  fNext.onClick = [stepFamily] { stepFamily (1); };
    iPrev.onClick = [stepInst] { stepInst (-1); };      iNext.onClick = [stepInst] { stepInst (1); };
    pPrev.onClick = [stepPreset] { stepPreset (-1); };  pNext.onClick = [stepPreset] { stepPreset (1); };
    bar.onPresetStep = [this] (int d) { proc.loadPreset (proc.currentPreset() + d); refresh(); };
    bar.onSettings = [this] { if (onSettings) onSettings(); };
    bar.onBack = [this] { if (onBack) onBack(); };
    for (auto* b : { &fPrev, &fNext, &iPrev, &iNext }) addAndMakeVisible (*b);
    for (auto* b : { &pPrev, &pNext }) addChildComponent (*b);
    for (int i = 0; i < 3; ++i) { addAndMakeVisible (tabs[i]); tabs[i].onClick = [this, i] { if (onTab) onTab (i); }; }
    addChildComponent (sauce); addChildComponent (viande); addChildComponent (fluid); addChildComponent (bar);
    rebuildLists (true);
    refresh();
}

juce::Array<int> ControlPanel::instrumentsOf (const juce::String& fam) const
{
    juce::Array<int> out;
    const auto& rs = recipes();
    for (int i = 0; i < (int) rs.size(); ++i) if (rs[(size_t) i].cat == fam) out.add (i);
    return out;
}

juce::Array<int> ControlPanel::presetsOf (int recipeIdx) const
{
    juce::Array<int> out;
    const auto& id = recipes()[(size_t) juce::jlimit (0, (int) recipes().size() - 1, recipeIdx)].id;
    const auto& ps = factoryPresets();
    for (int i = 0; i < (int) ps.size(); ++i) if (ps[(size_t) i].inst == id) out.add (i);
    return out;
}

void ControlPanel::selectFamily (int familyIndex)
{
    auto list = instrumentsOf (families[familyIndex]);
    if (! list.isEmpty()) selectInstrument (list[0]);
}

void ControlPanel::selectInstrument (int recipeIdx)
{
    if (recipeIdx == proc.instrumentIndex() && presetsOf (recipeIdx).contains (proc.currentPreset())) return;
    proc.loadPreset (firstPresetForInstrument (recipes()[(size_t) recipeIdx].id));   // l'instrument et ses presets vont ensemble
    refresh();
}

void ControlPanel::rebuildLists (bool force)
{
    const int inst = proc.instrumentIndex(), pr = proc.currentPreset();
    if (! force && inst == shownInstrument && pr == shownPreset) return;
    const auto& cat = recipes()[(size_t) inst].cat;
    family.setSelectedItemIndex (families.indexOf (cat), juce::dontSendNotification);
    if (force || inst != shownInstrument || instrument.getNumItems() == 0)
    {
        instrument.clear (juce::dontSendNotification);
        for (int i : instrumentsOf (cat)) instrument.addItem (recipes()[(size_t) i].name, i + 1);
        preset.clear (juce::dontSendNotification);
        for (int i : presetsOf (inst)) preset.addItem (factoryPresets()[(size_t) i].name, i + 1);
    }
    instrument.setSelectedId (inst + 1, juce::dontSendNotification);
    if (presetsOf (inst).contains (pr)) preset.setSelectedId (pr + 1, juce::dontSendNotification);
    else preset.setText (juce::String::fromUTF8 ("\xe2\x80\x94 r\xc3\xa9glage libre \xe2\x80\x94"), juce::dontSendNotification);
    shownInstrument = inst; shownPreset = pr;
    repaint();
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
    rebuildLists();
    bar.setPresetName (factoryPresets()[(size_t) juce::jlimit (0, (int) factoryPresets().size() - 1, proc.currentPreset())].name);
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
        drawLogo (g, { lr.getCentreX() - 19, lr.getY(), 38, 33 }, Skin { k.id, {}, k.base, k.panel, gold, goldDim, k.ink, k.spot, k.bg1, k.bg2 });
        title (lr.withTrimmedTop (34).withHeight (26), "DURUM", 27, juce::Justification::centred);
        title (lr.withTrimmedTop (58).withHeight (20), "L A B S", 17, juce::Justification::centred);
    }

    // libellés : « INGRÉDIENT » bien visible, puis instrument et preset
    auto label = [&] (juce::Component& c, const juce::String& t, bool main, juce::Justification j)
    {
        auto r = juce::Rectangle<int> (c.getX(), c.getY() - (main ? 19 : 15), c.getWidth(), main ? 17 : 13);
        g.setFont (uiFont (main ? 13.5f : 10.0f, true));
        if (main) { g.setColour (juce::Colour (0xff3a0a08)); g.drawText (t, r.translated (0, 1), j); }
        g.setColour (main ? juce::Colour (0xffF3C462) : goldDim);
        g.drawText (t, r, j);
    };
    const auto just = openLayout ? juce::Justification::left : juce::Justification::centred;
    label (family, juce::String::fromUTF8 ("INGR\xc3\x89" "DIENT"), true, just);
    label (instrument, "INSTRUMENT", ! openLayout ? false : true, just);
    if (openLayout) label (preset, "PRESET", true, just);

    if (! openLayout)
    {
        auto s = summaryArea.toFloat();
        g.setColour (juce::Colour (0x730f0202)); g.fillRoundedRectangle (s, 10);
        g.setColour (juce::Colour (0x40E7B04C)); g.drawRoundedRectangle (s, 10, 1);
        auto get = [&] (const char* id) { return proc.apvts.getRawParameterValue (id)->load(); };
        juce::StringArray sc;
        for (int i = 0; i < 2; ++i) if (proc.sauce (i) > 0) sc.add (sauceLabels()[proc.sauce (i)]);
        const juce::String rows[3][2] {
            { "Preset", factoryPresets()[(size_t) proc.currentPreset()].name },
            { "Sauce", sc.isEmpty() ? juce::String ("aucune") : sc.joinIntoString (" + ") },
            { "Viande", meatLabels()[(int) get (pid::meat)] } };
        auto rr = s.reduced (10, 6);
        const float rh = rr.getHeight() / 3;
        for (int i = 0; i < 3; ++i)
        {
            auto line = rr.removeFromTop (rh);
            g.setColour (goldDim); g.setFont (uiFont (12));
            g.drawText (rows[i][0], line.removeFromLeft (50), juce::Justification::centredLeft);
            g.setColour (k.ink); g.setFont (uiFont (12, true));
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
    auto row3 = [] (juce::Rectangle<int> row, juce::ArrowButton& a, juce::ArrowButton& b, juce::ComboBox& c)
    {
        a.setBounds (row.removeFromLeft (22)); b.setBounds (row.removeFromRight (22)); c.setBounds (row.reduced (2, 0));
        a.setBounds (a.getBounds().withSizeKeepingCentre (13, 13)); b.setBounds (b.getBounds().withSizeKeepingCentre (13, 13));
    };
    if (! openLayout)
    {
        logoArea = r.removeFromTop (78);
        r.removeFromTop (20);
        row3 (r.removeFromTop (30), fPrev, fNext, family);
        r.removeFromTop (17);
        row3 (r.removeFromTop (28), iPrev, iNext, instrument);
        r.removeFromTop (9);
        for (auto& t : tabs) { t.setBounds (r.removeFromTop (37)); r.removeFromTop (5); }
        vuArea = r.removeFromBottom (7);
        r.removeFromBottom (5);
        summaryArea = r.withTrimmedTop (1);
        contentArea = {};
    }
    else
    {
        logoArea = r.removeFromTop (34);
        r.removeFromTop (21);
        auto row = r.removeFromTop (30).reduced (22, 0);
        const int w = (row.getWidth() - 20) / 3;
        row3 (row.removeFromLeft (w), fPrev, fNext, family); row.removeFromLeft (10);
        row3 (row.removeFromLeft (w), iPrev, iNext, instrument); row.removeFromLeft (10);
        row3 (row, pPrev, pNext, preset);
        r.removeFromTop (9);
        auto tr = r.removeFromTop (40);
        const int tw = (tr.getWidth() - 16) / 3;
        for (int i = 0; i < 3; ++i) tabs[i].setBounds (tr.getX() + i * (tw + 8), tr.getY(), tw, 40);
        bar.setBounds (r.removeFromBottom (36));
        r.removeFromBottom (8); r.removeFromTop (8);
        contentArea = r;
        auto inner = r.reduced (12, 9);
        sauce.setBounds (inner); viande.setBounds (inner); fluid.setBounds (inner);
    }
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
    root.addAndMakeVisible (signature);
    signature.setText ("Room Labs Audio", juce::dontSendNotification);
    signature.setJustificationType (juce::Justification::centredRight);
    signature.setFont (juce::FontOptions (juce::Font::getDefaultSerifFontName(), 15.0f, juce::Font::bold | juce::Font::italic));
    signature.setColour (juce::Label::textColourId, juce::Colour (0xccE7B04C));
    signature.setInterceptsMouseClicks (false, false);
    kbdToggle.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff4a1214));
    kbdToggle.setColour (juce::TextButton::textColourOffId, juce::Colour (0xffF8E6C4));
    kbdToggle.setColour (juce::ComboBox::outlineColourId, juce::Colour (0xffb98a4b));
    kbdToggle.onClick = [this]
    {
        const bool hidden = ! (bool) proc.apvts.state.getProperty ("kbdHidden", true);
        proc.apvts.state.setProperty ("kbdHidden", hidden, nullptr);
        kbdToggle.setButtonText (hidden ? juce::String::fromUTF8 ("Afficher le clavier ▲") : juce::String::fromUTF8 ("Clavier ▼"));
    };
    {
        // Le clavier est toujours replié à l'ouverture de la fenêtre (demande du 30/12).
        proc.apvts.state.setProperty ("kbdHidden", true, nullptr);
        const bool hidden = true;
        kbdPos = 0.0f;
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
    // Taille d'ouverture : 15 % plus petite que la 0.5.1 (0,85 x 0,85 = 72 % de la taille de base),
    // et jamais plus de 45 % de la surface de l'écran.
    double sc = 0.85 * 0.85;
    if (auto* d = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay())
    {
        const auto a = d->userArea;
        const double maxSc = std::sqrt (0.45 * a.getWidth() * a.getHeight() / ((double) DurumShell::rootW * DurumShell::rootH));
        sc = juce::jlimit (0.5, sc, juce::jmin (maxSc, 0.92 * a.getHeight() / DurumShell::rootH));
    }
    setSize ((int) (DurumShell::rootW * sc), (int) (DurumShell::rootH * sc));
}

DurumLabsEditor::~DurumLabsEditor()
{
    proc.license.closePanel();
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
    kbdToggle.setBounds (40, y - 30, 170, 24);
    signature.setBounds (DurumShell::rootW - 40 - 220, y - 32, 220, 26);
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
    const auto st = proc.license.status();
    auto picker = std::make_unique<SkinPicker> (proc.apvts.state.getProperty ("skin", "gold_spice").toString(),
                                                (bool) proc.apvts.state.getProperty ("hit", true), (bool) proc.apvts.state.getProperty ("smoke", true),
                                                (bool) st["configured"], (bool) st["licensed"], rl::License::copyright());
    picker->onSkin = [this] (const juce::String& id) { applySkin (id); };
    picker->onHit = [this] (bool b) { proc.apvts.state.setProperty ("hit", b, nullptr); };
    picker->onSmoke = [this] (bool b) { proc.apvts.state.setProperty ("smoke", b, nullptr); };
    picker->onLicence = [this] { proc.license.showPanel (*this); };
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
        const float target = (bool) proc.apvts.state.getProperty ("kbdHidden", true) ? 0.0f : 1.0f;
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
