#pragma once
#include "../StyleSheet.h"
#include "PresetListModel.h"
#include "PresetManager.h"
#include <juce_gui_basics/juce_gui_basics.h>


class PresetManagerGUI : public juce::Component {

public:
  PresetManagerGUI(PresetManager &manager);
  ~PresetManagerGUI() override;

  void paint(juce::Graphics &g) override;
  void resized() override;

  std::function<void()> onPresetSaved;

private:
  juce::ListBox presetList;

  PresetManager &presetManager;
  PresetListModel presetModel;

  juce::TextButton saveButton{"SAVE"};
  juce::TextButton deleteButton{"DELETE"};

  juce::ToggleButton longButton;
  juce::ToggleButton mediumButton;
  juce::ToggleButton shortButton;
  juce::ToggleButton userButton;
  juce::ToggleButton allButton;

  juce::StringArray userArray{presetManager.getUserArray()};
  juce::StringArray shortArray{presetManager.getShortArray()};
  juce::StringArray mediumArray{presetManager.getMediumArray()};
  juce::StringArray longArray{presetManager.getLongArray()};
  juce::StringArray allArray{presetManager.getAllArray()};

  //I made the variable member because it needs to be called inside the labda
  //and when captured, it became a const bool and needs to be edited
  bool xmlSaveSuccess{false};

  void promptForPresetName() {

    xmlSaveSuccess = false;
    auto *alertWindow = new juce::AlertWindow(
        "Save Preset",
        "Enter a name for your preset:", juce::MessageBoxIconType::NoIcon);

    alertWindow->addTextEditor("presetName", "Init Preset", "Name:");
    alertWindow->addButton("Save", 1,
                           juce::KeyPress(juce::KeyPress::returnKey));
    alertWindow->addButton("Cancel", 0,
                           juce::KeyPress(juce::KeyPress::escapeKey));

    SafePointer<PresetManagerGUI> safeThis (this);

    alertWindow->enterModalState(
        true,
        juce::ModalCallbackFunction::create([alertWindow, safeThis](int result) {

          if (safeThis==nullptr)
            return;
          if (result == 1) // "Save" was clicked
          {
            juce::String newName =
                alertWindow->getTextEditorContents("presetName");

            if (newName.isNotEmpty()) {
              // 1. Check if the name already exists in your manager
              if (safeThis -> presetManager.getAllArray().contains(newName,true) || safeThis -> presetManager.getUserArray().contains(newName,true)) {
                // 2. Warn the user and abort the save
                juce::NativeMessageBox::showMessageBoxAsync(
                    juce::MessageBoxIconType::WarningIcon,
                    "Name Already Exists",
                    "A preset named '" + newName +
                        "' already exists. Please choose a different name.");
              } else {
                // 3. Name is unique, proceed with saving
                safeThis -> presetManager.savePresetXML(newName);
                safeThis -> xmlSaveSuccess = true;
              }
            }
            if (safeThis->onPresetSaved)
              safeThis->onPresetSaved();
          }
        }),
        true);

    if (onPresetSaved != nullptr && xmlSaveSuccess == true)
    {
      onPresetSaved();
    }
  }

  void promptToDeletePreset(const juce::StringArray &availablePresets) {
    auto *alertWindow = new juce::AlertWindow(
        "Delete Preset",
        "Select a preset to delete:", juce::MessageBoxIconType::WarningIcon);

    alertWindow->addComboBox("presetList", availablePresets, "Preset:");

    // We still want this so the user can't type random text into the delete
    // dropdown
    if (auto *comboBox = alertWindow->getComboBoxComponent("presetList")) {
      comboBox->setEditableText(false);
    }

    alertWindow->addButton("Delete", 1,
                           juce::KeyPress(juce::KeyPress::returnKey));
    alertWindow->addButton("Cancel", 0,
                           juce::KeyPress(juce::KeyPress::escapeKey));

    SafePointer<PresetManagerGUI> safeThis (this);
    // Standalone Fix: 3rd argument 'true' ensures deletion
    alertWindow->enterModalState(
        true,
        juce::ModalCallbackFunction::create([alertWindow, safeThis](int result) {
          if (safeThis == nullptr)
            return;
          if (result == 1) // "Delete" was clicked
          {
            if (auto *comboBox =
                    alertWindow->getComboBoxComponent("presetList")) {
              int selectedRow = comboBox->getSelectedItemIndex();
              juce::String selectedName = comboBox->getText();

              if (selectedRow >= 0) {
                safeThis -> presetManager.deletePreset(selectedName);
                juce::Logger::writeToLog("Deleting preset at row " +
                                         juce::String(selectedRow) +
                                         " named: " + selectedName);
              }
            }
          }
        }),
        true); // <-- Deletes the window after click
  }

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PresetManagerGUI);
};