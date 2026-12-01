#pragma once

#include "PluginProcessor.h"
#include "PresetManager/PresetManagerGUI.h"
#include "StyleSheet.h"

//==============================================================================
class AudioPluginAudioProcessorEditor final
    : public juce::AudioProcessorEditor {
public:
  explicit AudioPluginAudioProcessorEditor(AudioPluginAudioProcessor &);
  ~AudioPluginAudioProcessorEditor() override;

  //==============================================================================
  void paint(juce::Graphics &) override;
  void resized() override;

  static juce::Font getBoldFont() {
    const auto typeface = juce::Typeface::createSystemTypefaceFor(
        BinaryData::interBold_ttf, BinaryData::interBold_ttfSize);
    if (typeface != nullptr) {
      return juce::FontOptions(typeface);
    }
    return juce::FontOptions(juce::Font::getDefaultSansSerifFontName(), 14.0f,
                      juce::Font::bold);
  }

  static juce::Font getLightFont() {

    auto typeface = juce::Typeface::createSystemTypefaceFor(
        BinaryData::interLight_ttf, BinaryData::interLight_ttfSize);
    if (typeface != nullptr) {
      return juce::FontOptions(typeface);
    }
    return juce::FontOptions(juce::Font::getDefaultSansSerifFontName(), 14.0f,
                      juce::Font::bold);
  }

private:
  // This reference is provided as a quick way for your editor to
  // access the processor object that created it.
  AudioPluginAudioProcessor &processorRef;

  juce::Image bg = juce::ImageCache::getFromMemory(
      BinaryData::background_png, BinaryData::background_pngSize);
  CustomLNF customLNF;

  // GUI Components (Commented out as template guidelines)
  /*
  juce::Slider decayKnob;
  juce::Slider earlyReflectionsKnob;
  juce::Slider preDelayKnob;
  juce::Slider mixKnob;

  juce::Slider inputGainKnob;
  juce::Slider outputGainKnob;
  juce::Slider lowCutKnob;
  juce::Slider hiDampKnob;
  juce::Slider overdriveKnob;
  juce::Slider modulationKnob;
  juce::Slider modSpeedKnob;

  juce::Label centralDisplayLabel;
  juce::Label decayDisplayLabel;
  juce::Label preDelayDisplayLabel;

  juce::Slider *lastMovedKnob = nullptr;

  juce::Label centralNameLabel;
  juce::Label decayNameLabel;
  juce::Label preDelayNameLabel;
  */

  PresetManager &presetManagerRef;
  PresetManagerGUI presetManagerGui;
  juce::TextButton presetManagerClose;
  juce::TextButton presetManagerOpen;

  bool managerOpen{false};

  // Attachments (Commented out as template guidelines)
  /*
  juce::AudioProcessorValueTreeState::SliderAttachment m_decayAttachment;
  juce::AudioProcessorValueTreeState::SliderAttachment
      m_earlyReflectionsAttachment;
  juce::AudioProcessorValueTreeState::SliderAttachment m_preDelayAttachment;
  juce::AudioProcessorValueTreeState::SliderAttachment m_mixAttachment;

  juce::AudioProcessorValueTreeState::SliderAttachment m_inputGainAttachment;
  juce::AudioProcessorValueTreeState::SliderAttachment m_outputGainAttachment;

  juce::AudioProcessorValueTreeState::SliderAttachment m_lowCutAttachment;
  juce::AudioProcessorValueTreeState::SliderAttachment m_hiDampAttachment;

  juce::AudioProcessorValueTreeState::SliderAttachment m_overdriveAttachment;

  juce::AudioProcessorValueTreeState::SliderAttachment m_modulationAttachment;
  juce::AudioProcessorValueTreeState::SliderAttachment m_modSpeedAttachment;
  */

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AudioPluginAudioProcessorEditor)
};
