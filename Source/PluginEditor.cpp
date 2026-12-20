#include "PluginEditor.h"

PluginGuitareEditor::PluginGuitareEditor (PluginGuitareProcessor& p)
    : AudioProcessorEditor (&p), processeur (p)
{
    preparerPotard (gain, "gain", "GAIN");
    preparerPotard (tonalite, "tonalite", "TONALITE");
    preparerPotard (volume, "volume", "VOLUME");

    addAndMakeVisible (interrupteur);
    attacheInterrupteur = std::make_unique<AttacheBouton> (processeur.parametres, "actif", interrupteur);

    setSize (480, 300);
}

void PluginGuitareEditor::preparerPotard (Potard& potard, const juce::String& id, const juce::String& texte)
{
    potard.bouton.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    potard.bouton.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
    potard.bouton.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xffe8a33d));
    addAndMakeVisible (potard.bouton);

    potard.nom.setText (texte, juce::dontSendNotification);
    potard.nom.setJustificationType (juce::Justification::centred);
    potard.nom.setFont (juce::FontOptions (15.0f, juce::Font::bold));
    addAndMakeVisible (potard.nom);

    potard.attache = std::make_unique<Attache> (processeur.parametres, id, potard.bouton);
}

void PluginGuitareEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff2b2b30));
    g.setColour (juce::Colour (0xffe8a33d));
    g.setFont (juce::FontOptions (22.0f, juce::Font::bold));
    g.drawText ("PLUGIN GUITARE", getLocalBounds().removeFromTop (50), juce::Justification::centred);
    g.setColour (juce::Colours::grey);
    g.setFont (juce::FontOptions (12.0f));
    g.drawText ("Version de test 0.2 - Franck Guillaud", getLocalBounds().removeFromBottom (24),
                juce::Justification::centred);
}

void PluginGuitareEditor::resized()
{
    auto zone = getLocalBounds().reduced (20);
    zone.removeFromTop (40);
    zone.removeFromBottom (10);

    interrupteur.setBounds (zone.removeFromBottom (30).withSizeKeepingCentre (90, 30));

    const int largeur = zone.getWidth() / 3;
    for (auto* potard : { &gain, &tonalite, &volume })
    {
        auto colonne = zone.removeFromLeft (largeur);
        potard->nom.setBounds (colonne.removeFromTop (24));
        potard->bouton.setBounds (colonne.reduced (8));
    }
}
