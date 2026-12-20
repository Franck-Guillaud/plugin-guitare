#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

// Premier plugin de test : une simple saturation (overdrive doux).
// Il sert à vérifier que toute la chaîne fonctionne : code -> GitHub -> fichier .vst3.
class PluginGuitareProcessor : public juce::AudioProcessor
{
public:
    PluginGuitareProcessor();
    ~PluginGuitareProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Plugin Guitare"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState parametres;

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout creerParametres();

    juce::dsp::StateVariableTPTFilter<float> filtreTonalite;
    juce::SmoothedValue<float> gainLisse, volumeLisse;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PluginGuitareProcessor)
};
