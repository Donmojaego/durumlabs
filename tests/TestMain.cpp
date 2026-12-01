// Test hors-ligne : joue chaque preset, vérifie le son (pas de silence, pas de NaN, pas de saturation),
// mesure le CPU, puis exporte des captures du GUI (fermé / sauce / viande / fluidité) pour chaque skin.
#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Presets.h"
#include "gui/SkinPicker.h"

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI gui;
    const juce::File outDir = argc > 1 ? juce::File (juce::String (argv[1])) : juce::File::getCurrentWorkingDirectory().getChildFile ("test-out");
    outDir.createDirectory();

    DurumLabsProcessor p;
    const double sr = 48000; const int block = 512;
    p.setPlayConfigDetails (0, 2, sr, block);
    p.prepareToPlay (sr, block);
    p.sampleBank->waitUntilLoaded (30000);

    int failures = 0; float maxPeak = 0; std::vector<float> peaks;
    juce::AudioBuffer<float> buf (2, block);
    juce::String report;
    const auto& presets = factoryPresets();
    for (int i = 0; i < (int) presets.size(); ++i)
    {
        p.loadPreset (i);
        float peak = 0; double rms = 0; bool nan = false; long count = 0;
        const auto t0 = juce::Time::getMillisecondCounterHiRes();
        const int blocks = (int) (sr * 2.0 / block);
        for (int b = 0; b < blocks; ++b)
        {
            juce::MidiBuffer m;
            if (b == 0) m.addEvent (juce::MidiMessage::noteOn (1, 60, (juce::uint8) 100), 0);
            if (b == blocks / 2) m.addEvent (juce::MidiMessage::noteOff (1, 60), 0);
            p.processBlock (buf, m);
            for (int c = 0; c < 2; ++c)
                for (int s = 0; s < block; ++s)
                {
                    const float v = buf.getSample (c, s);
                    if (! std::isfinite (v)) nan = true;
                    peak = juce::jmax (peak, std::abs (v)); rms += v * v; ++count;
                }
        }
        const double ms = juce::Time::getMillisecondCounterHiRes() - t0;
        rms = std::sqrt (rms / (double) count);
        const bool ok = ! nan && peak > 0.005f && peak <= 1.0f;
        maxPeak = juce::jmax (maxPeak, peak); peaks.push_back (peak);
        if (! ok) ++failures;
        report << (ok ? "OK   " : "FAIL ") << presets[(size_t) i].name.paddedRight (' ', 1) << " | pic " << juce::String (peak, 3)
               << " | rms " << juce::String (rms, 4) << " | CPU " << juce::String (ms / 2000.0 * 100.0, 1) << " % du temps reel\n";
        // silence entre presets
        for (int b = 0; b < 200; ++b) { juce::MidiBuffer m; if (b == 0) m.addEvent (juce::MidiMessage::allNotesOff (1), 0); p.processBlock (buf, m); }
    }
    std::sort (peaks.begin(), peaks.end());
    report << "\nNiveau (une note C4, vélocité 100) : crête max " << juce::String (juce::Decibels::gainToDecibels (maxPeak), 1)
           << " dBFS, médiane " << juce::String (juce::Decibels::gainToDecibels (peaks[peaks.size() / 2]), 1) << " dBFS sur " << (int) peaks.size() << " presets\n";
    std::cout << report << std::endl;
    juce::File (outDir.getChildFile ("rapport-presets.txt")).replaceWithText (report);

    // Captures du GUI
    std::unique_ptr<DurumLabsEditor> ed (dynamic_cast<DurumLabsEditor*> (p.createEditor()));
    ed->setSize (820, 900);
    const char* tabs[] { "ferme", "sauce", "viande", "fluidite" };
    for (auto& sk : durum::skins())
    {
        p.apvts.state.setProperty ("skin", sk.id, nullptr);
        ed.reset (dynamic_cast<DurumLabsEditor*> (p.createEditor()));
        ed->setSize (820, 900);
        for (int t = -1; t < 3; ++t)
        {
            ed->openTab (t); ed->finishAnimation();
            if (t == 1) { auto mid = ed->createComponentSnapshot (ed->getLocalBounds(), true, 1.0f); juce::ignoreUnused (mid); }
            auto img = ed->createComponentSnapshot (ed->getLocalBounds(), true, 1.0f);
            juce::File f = outDir.getChildFile (sk.id + "_" + tabs[t + 1] + ".png");
            f.deleteFile();
            juce::FileOutputStream os (f);
            juce::PNGImageFormat().writeImageToStream (img, os);
        }
    }
    {   // étapes du déroulé + clavier caché (skin Or épicé)
        p.apvts.state.setProperty ("skin", "gold_spice", nullptr);
        ed.reset (dynamic_cast<DurumLabsEditor*> (p.createEditor()));
        ed->setSize (820, 900);
        ed->openTab (0);
        const float steps[] { 0.6f, 1.4f, 2.0f, 2.6f, 3.3f };
        for (int k = 0; k < 5; ++k)
        {
            ed->setAnimForTest (steps[k], k == 4);
            auto img = ed->createComponentSnapshot (ed->getLocalBounds(), true, 1.0f);
            juce::File f = outDir.getChildFile ("deroule_" + juce::String (k) + ".png"); f.deleteFile();
            juce::FileOutputStream os (f); juce::PNGImageFormat().writeImageToStream (img, os);
        }
        p.apvts.state.setProperty ("kbdHidden", false, nullptr);
    }
    {   // sélecteur de skin
        durum::DurumLAF laf; durum::SkinPicker sp ("electronic_night", true, true); sp.setLookAndFeel (&laf);
        juce::Image img (juce::Image::ARGB, sp.getWidth(), sp.getHeight(), true);
        { juce::Graphics g (img); g.fillAll (juce::Colour (0xff2a0a0b)); sp.paintEntireComponent (g, true); }
        juce::File f = outDir.getChildFile ("skin_picker.png"); f.deleteFile();
        juce::FileOutputStream os (f); juce::PNGImageFormat().writeImageToStream (img, os);
        sp.setLookAndFeel (nullptr);
    }
    ed.reset();
    std::cout << (failures ? "ECHEC: " + juce::String (failures) + " preset(s)" : juce::String ("Tous les presets sonnent.")) << std::endl;
    return failures ? 1 : 0;
}
