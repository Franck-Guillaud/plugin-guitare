#pragma once

#include "PluginProcessor.h"

// Interface à l'écran : trois potards et un interrupteur, façon pédale d'effet.
class PluginGuitareEditor : public juce::AudioProcessorEditor
{
public:
    explicit PluginGuitareEditor (PluginGuitareProcessor&);
    ~PluginGuitareEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    using Attache = juce::AudioProcessorValueTreeState::SliderAttachment;
    using AttacheBouton = juce::AudioProcessorValueTreeState::ButtonAttachment;

    struct Potard
    {
        juce::Slider bouton;
        juce::Label nom;
        std::unique_ptr<Attache> attache;
    };

    void preparerPotard (Potard&, const juce::String& id, const juce::String& texte);

    PluginGuitareProcessor& processeur;
    Potard gain, tonalite, volume;
    juce::ToggleButton interrupteur { "Actif" };
    std::unique_ptr<AttacheBouton> attacheInterrupteur;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PluginGuitareEditor)
};
