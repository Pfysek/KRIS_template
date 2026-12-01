# pragma once
#include "PresetManager.h"

class PresetListModel : public juce::ListBoxModel
{
public:
  PresetListModel(PresetManager& manager)
        : presetManager(manager) // Initializes the member variable
    {
    }

  void setPresets(const juce::StringArray& newPresets, juce::ListBox& listBoxToUpdate)
  {
    activePresets = newPresets;
    listBoxToUpdate.updateContent();
    listBoxToUpdate.repaint();
  }

  void reloadList(juce::ListBox& listBoxToUpdate)
  {
    listBoxToUpdate.updateContent();
    listBoxToUpdate.repaint();
  }

  int getNumRows() override
  {
    return activePresets.size();
  }

  void paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) override
  {
    if (rowNumber >= activePresets.size())
      return;

    if (rowIsSelected)
    {
      g.setColour(juce::Colours::white.withAlpha(0.1f));
      g.fillRect(0, 0, width, height);
    }

    g.setColour(juce::Colours::white);
    g.drawText(
        activePresets[rowNumber],
        10, 0, width - 20, height,
        juce::Justification::centredLeft
    );
  }

  void selectedRowsChanged(int lastRowSelected) override
  {
    if (lastRowSelected < 0 || lastRowSelected >= activePresets.size())
      return;

    juce::String presetName = activePresets[lastRowSelected];

    presetManager.loadPreset(presetName);
  }

private:
  juce::StringArray activePresets;
  PresetManager& presetManager;
};
