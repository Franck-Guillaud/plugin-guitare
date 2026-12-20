#include "PluginProcessor.h"
#include "PluginEditor.h"

PluginGuitareProcessor::PluginGuitareProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Entree", juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Sortie", juce::AudioChannelSet::stereo(), true)),
      parametres (*this, nullptr, "PARAMETRES", creerParametres())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout PluginGuitareProcessor::creerParametres()
{
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add (std::make_unique<AudioParameterFloat> (ParameterID { "gain", 1 }, "Gain",
                                                       NormalisableRange<float> (0.0f, 10.0f, 0.01f), 3.0f));
    layout.add (std::make_unique<AudioParameterFloat> (ParameterID { "tonalite", 1 }, "Tonalite",
                                                       NormalisableRange<float> (0.0f, 10.0f, 0.01f), 5.0f));
    layout.add (std::make_unique<AudioParameterFloat> (ParameterID { "volume", 1 }, "Volume",
                                                       NormalisableRange<float> (0.0f, 10.0f, 0.01f), 5.0f));
    layout.add (std::make_unique<AudioParameterBool> (ParameterID { "actif", 1 }, "Actif", true));
    return layout;
}

bool PluginGuitareProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto sortie = layouts.getMainOutputChannelSet();
    if (sortie != juce::AudioChannelSet::mono() && sortie != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainInputChannelSet() == sortie;
}

void PluginGuitareProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) samplesPerBlock,
                                  (juce::uint32) getTotalNumOutputChannels() };
    filtreTonalite.prepare (spec);
    filtreTonalite.setType (juce::dsp::StateVariableTPTFilterType::lowpass);

    gainLisse.reset (sampleRate, 0.05);
    volumeLisse.reset (sampleRate, 0.05);
}

void PluginGuitareProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals pasDeDenormaux;

    for (auto i = getTotalNumInputChannels(); i < getTotalNumOutputChannels(); ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    if (parametres.getRawParameterValue ("actif")->load() < 0.5f)
        return; // pédale coupée : le son passe tel quel

    const float gain     = parametres.getRawParameterValue ("gain")->load();
    const float tonalite = parametres.getRawParameterValue ("tonalite")->load();
    const float volume   = parametres.getRawParameterValue ("volume")->load();

    // Gain : de x1 à x100 environ (0 à +40 dB)
    gainLisse.setTargetValue (juce::Decibels::decibelsToGain (gain * 4.0f));
    // Volume : de -30 dB à +6 dB
    volumeLisse.setTargetValue (juce::Decibels::decibelsToGain (-30.0f + volume * 3.6f));
    // Tonalité : filtre passe-bas de 800 Hz à 12 kHz
    filtreTonalite.setCutoffFrequency (800.0f * std::pow (15.0f, tonalite / 10.0f));

    const int nbCanaux = buffer.getNumChannels();
    const int nbEchantillons = buffer.getNumSamples();

    for (int n = 0; n < nbEchantillons; ++n)
    {
        const float g = gainLisse.getNextValue();
        const float v = volumeLisse.getNextValue();

        for (int c = 0; c < nbCanaux; ++c)
        {
            auto* donnees = buffer.getWritePointer (c);
            // Saturation douce, proche d'un overdrive à lampes
            float x = std::tanh (donnees[n] * g);
            x = filtreTonalite.processSample (c, x);
            donnees[n] = x * v;
        }
    }
}

juce::AudioProcessorEditor* PluginGuitareProcessor::createEditor()
{
    return new PluginGuitareEditor (*this);
}

void PluginGuitareProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = parametres.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void PluginGuitareProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (parametres.state.getType()))
            parametres.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PluginGuitareProcessor();
}
