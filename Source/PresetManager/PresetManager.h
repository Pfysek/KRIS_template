#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <functional>
#include <map>

class PresetManager
{
public:

  PresetManager(juce::AudioProcessorValueTreeState& connectedApvts, const juce::String& folderName);

  void savePresetXML(const juce::String& presetName);

  void loadPresetBinary(const juce::String& presetName);
  void loadPresetXML(const juce::String& presetName);
  void deletePreset(const juce::String& presetName);
  void getPresetListXML();
  void getPresetListBinary();

  ///General Load Preset Function
  void loadPreset(const juce::String& presetName);

  [[nodiscard]] const juce::StringArray& getAllArray() const { return allArray; }
  [[nodiscard]] const juce::StringArray& getShortArray() const { return shortArray; }
  [[nodiscard]] const juce::StringArray& getMediumArray() const { return mediumArray; }
  [[nodiscard]] const juce::StringArray& getLongArray() const { return longArray; }
  [[nodiscard]] const juce::StringArray& getUserArray() const { return userArray; }

  [[nodiscard]] bool getIsPresetLoading() const { return isPresetLoading; }

  [[nodiscard]] juce::String getPresetNameForGUI() const
  {
    if (editFlag) {
      if (m_presetName.endsWithChar('*'))
        return m_presetName;
      return m_presetName + "*";
    }
    return m_presetName;
  }

  void setPrestName(const juce::String &newName) {m_presetName=newName;}

  void markAsEdited()
  {
    editFlag = true;

  }

  std::function<void()> reloadOnPresetSave;

private:

  juce::String m_folderName;
  juce::AudioProcessorValueTreeState& apvts;
  juce::StringArray allArray;
  juce::StringArray shortArray;
  juce::StringArray mediumArray;
  juce::StringArray longArray;
  juce::StringArray userArray;
  std::map<juce::String, juce::String> presetToResourceMap;

  bool isPresetLoading{false};
  bool editFlag{false};

  juce::String m_presetName="Init Preset";
  };


