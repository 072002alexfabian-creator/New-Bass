#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <atomic>
#include "Presets.h"
#include "Fx.h"
#include "Genre.h"

class BobBass : public juce::AudioProcessor
{
public:
    BobBass();
    void prepareToPlay (double rate, int) override { engine.prepare (rate); fx.prepare (rate); master.prepare (rate); }
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& l) const override
    { return l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo(); }
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "New Bass"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.5; }
    int getNumPrograms() override { return bob::numPresets; }
    int getCurrentProgram() override { return program.load(); }
    void setCurrentProgram (int) override;
    const juce::String getProgramName (int i) override { return bob::presets[i].name; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    // presets guardados por el usuario
    static juce::File userFolder();
    bool saveUserPreset (const juce::String& name);
    bool loadUserPreset (const juce::String& name);
    void loadFactory (int index) { program = -1; setCurrentProgram (index); }
    // listas guardadas en disco: favoritos y presets de fabrica borrados
    static juce::StringArray readList (const juce::String& file);
    static void setInList (const juce::String& file, const juce::String& name, bool in);
    juce::String userName;                      // vacio si es un preset de fabrica

    juce::AudioProcessorValueTreeState apvts;
    juce::MidiKeyboardState keys;
    std::atomic<float> level { 0 };
    std::atomic<int> program { 0 }, lastNote { -1 }, theme { 0 }, zoom { 100 };

private:
    void resetFx();
    void applyPreset (int index);
    void setValue (const char* id, float value);
    void applyState (const juce::ValueTree& state);
    bob::Master master;
    std::vector<float> subBuffer;
    bob::Engine engine;
    bob::Fx fx;
    std::atomic<float>* gainDb = nullptr;
    float lastGain = 1.0f;
    std::array<std::atomic<float>*, bob::numFx> fxRaw {};
    std::array<std::atomic<float>*, 22> raw {};
};
