#include "../src/Plugin.h"
#include <cstdio>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();

int main()
{
    juce::ScopedJuceInitialiser_GUI gui;
    std::unique_ptr<juce::AudioProcessor> base (createPluginFilter());
    auto& p = *dynamic_cast<BobBass*> (base.get());
    int bad = 0;
    for (int i = 0; i < bob::numPresets; ++i)
    {
        p.setCurrentProgram (i);
        p.prepareToPlay (48000, 512);
        juce::AudioBuffer<float> b (2, 512);
        float peak = 0; double sum = 0; int count = 0; float tail = 0;
        for (int block = 0; block < 400; ++block)
        {
            juce::MidiBuffer m;
            if (block == 0) m.addEvent (juce::MidiMessage::noteOn (1, 36, 0.9f), 0);
            if (block == 90) m.addEvent (juce::MidiMessage::noteOff (1, 36), 0);
            p.processBlock (b, m);
            for (int s = 0; s < 512; ++s)
            {
                const float v = b.getSample (0, s);
                if (! std::isfinite (v)) ++bad;
                peak = juce::jmax (peak, std::abs (v));
                if (block < 20) { sum += v * v; ++count; }
                if (block > 390) tail = juce::jmax (tail, std::abs (v));
            }
        }
        const double db = 10.0 * std::log10 (sum / count + 1e-12);
        std::printf ("%-24s pico %.2f  rms %.1f dB  cola %.5f\n", bob::presets[i].name, peak, db, tail);
        if (peak < 0.1f || peak > 1.0f || tail > 0.001f) ++bad;
    }
    // guardar y volver a cargar un preset propio
    auto* punch = p.apvts.getParameter ("punch");
    punch->setValueNotifyingHost (0.7f);
    if (! p.saveUserPreset ("Prueba temporal")) ++bad;
    p.loadFactory (2);
    if (punch->getValue() > 0.01f || p.userName.isNotEmpty()) ++bad;
    if (! p.loadUserPreset ("Prueba temporal") || std::abs (punch->getValue() - 0.7f) > 0.01f) ++bad;
    BobBass::userFolder().getChildFile ("Prueba temporal.xml").deleteFile();
    p.loadFactory (13);
    p.prepareToPlay (48000, 512);
    std::unique_ptr<juce::AudioProcessorEditor> e (p.createEditor());
    juce::AudioBuffer<float> b (2, 512);
    juce::MidiBuffer m; m.addEvent (juce::MidiMessage::noteOn (1, 36, 1.0f), 0);
    p.processBlock (b, m);
    for (int t = 0; t < 4; ++t)
    {
        p.theme = t;
        e.reset (p.createEditor());
        p.level = 0.6f;
        juce::MessageManager::getInstance()->runDispatchLoopUntil (80);
        const auto img = e->createComponentSnapshot (e->getLocalBounds());
        juce::File f ("/tmp/bob_theme" + juce::String (t) + ".png"); f.deleteFile();
        juce::FileOutputStream out (f);
        juce::PNGImageFormat().writeImageToStream (img, out);
    }
    for (int z = 50; z <= 100; z += 10)        // cada tamano de ventana
    {
        p.zoom = z;
        e.reset (p.createEditor());
        if (e->getWidth() != 8 * z || e->getHeight() != 5 * z) ++bad;
    }
    std::printf ("presets=%d fallos=%d\n", bob::numPresets, bad);
    return bad == 0 ? 0 : 1;
}
