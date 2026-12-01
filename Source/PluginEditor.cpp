#include "PluginEditor.h"
#include "PluginProcessor.h"
#include "StyleSheet.h"

//==============================================================================
AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor(
    AudioPluginAudioProcessor &p)
    : AudioProcessorEditor(&p), processorRef(p),
      presetManagerRef(processorRef.getPresetManager()),
      presetManagerGui(presetManagerRef)
      /* 
      // Initialize attachments here:
      , m_gainAttachment(processorRef.getState(), "gain", gainSlider)
      */
{
  juce::ignoreUnused(processorRef);
  
  // Set editor size
  setSize(800, 400);

  // Template Guideline: Preset Manager UI Setup
  presetManagerClose.setColour(juce::TextButton::buttonColourId,
                               juce::Colours::black.withAlpha(0.1f));
  presetManagerClose.setColour(juce::ComboBox::ColourIds::outlineColourId,
                               juce::Colours::transparentBlack);
  presetManagerClose.setButtonText("X");

  presetManagerOpen.setLookAndFeel(&customLNF);
  presetManagerOpen.setColour(juce::TextButton::buttonColourId,
                              juce::Colours::black.withAlpha(0.1f));
  presetManagerOpen.setColour(juce::ComboBox::ColourIds::outlineColourId,
                              juce::Colours::transparentBlack);
  presetManagerOpen.setButtonText(presetManagerRef.getPresetNameForGUI());

  addAndMakeVisible(presetManagerOpen);
  addAndMakeVisible(presetManagerGui);
  addAndMakeVisible(presetManagerClose);

  presetManagerGui.setVisible(managerOpen);
  presetManagerClose.setVisible(managerOpen);

  presetManagerClose.onClick = [this] {
    managerOpen = false;
    presetManagerGui.setVisible(managerOpen);
    presetManagerClose.setVisible(managerOpen);
    presetManagerOpen.setButtonText(presetManagerRef.getPresetNameForGUI());
  };

  presetManagerOpen.onClick = [this] {
    managerOpen = true;
    presetManagerGui.setVisible(managerOpen);
    presetManagerClose.setVisible(managerOpen);
  };

  presetManagerGui.onPresetSaved = [this]() {
    presetManagerOpen.setButtonText(presetManagerRef.getPresetNameForGUI());
  };

  /*
  // Template Guideline: Add your components here
  addAndMakeVisible(gainSlider);
  gainSlider.setLookAndFeel(&customLNF);
  */
}

AudioPluginAudioProcessorEditor::~AudioPluginAudioProcessorEditor() {
  presetManagerOpen.setLookAndFeel(nullptr);
}

//==============================================================================
void AudioPluginAudioProcessorEditor::paint(juce::Graphics &g) {
  // Draw background if available, otherwise solid color
  if (bg.isValid())
    g.drawImage(bg, getLocalBounds().toFloat(),
                juce::RectanglePlacement::stretchToFit);
  else
    g.fillAll(juce::Colours::black);
}

void AudioPluginAudioProcessorEditor::resized() {
  // Template Guideline: Layout your components here
  
  // Preset Manager Layout
  presetManagerGui.setBounds(50, 50, presetManagerGui.getWidth(),
                             presetManagerGui.getHeight());
  presetManagerClose.setBounds(700, 75, 25, 25);
  presetManagerOpen.setBounds(300, 350, 200, 30);
  
  /*
  // Example component layout:
  gainSlider.setBounds(getLocalBounds().centred(100, 100));
  */
}
