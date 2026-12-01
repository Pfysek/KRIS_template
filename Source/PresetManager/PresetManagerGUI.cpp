#include "PresetManagerGUI.h"

PresetManagerGUI::PresetManagerGUI(PresetManager& manager)
    : presetManager(manager),
        presetModel(presetManager)

{
    setSize (700, 300);

    addAndMakeVisible(presetList);
    presetList.setModel(&presetModel);
    presetList.setColour(juce::ListBox::backgroundColourId,juce::Colours::transparentBlack);

    auto& scrollbar = presetList.getVerticalScrollBar();
    scrollbar.setColour(juce::ScrollBar::thumbColourId, myColours::accent);

    saveButton.setColour(juce::TextButton::buttonColourId, juce::Colours::black.withAlpha(0.1f));
    deleteButton.setColour(juce::TextButton::buttonColourId, juce::Colours::black.withAlpha(0.1f));

    saveButton.setColour(juce::ComboBox::ColourIds::outlineColourId, juce::Colours::black.withAlpha(0.6f));
    deleteButton.setColour(juce::ComboBox::ColourIds::outlineColourId, juce::Colours::black.withAlpha(0.6f));

    saveButton.onClick = [this] {
        promptForPresetName();
    };

    deleteButton.onClick = [this]{promptToDeletePreset(userArray);};

    addAndMakeVisible(saveButton);
    addAndMakeVisible(deleteButton);

    juce::ToggleButton* toggleButtons[] = {
       &longButton, &shortButton, &mediumButton, &userButton, &allButton
    };

    longButton.setButtonText("LONG");
    shortButton.setButtonText("SHORT");
    mediumButton.setButtonText("MEDIUM");
    userButton.setButtonText("USER");
    allButton.setButtonText("ALL");

    for (auto* button : toggleButtons) {
        addAndMakeVisible(*button);
        button -> setRadioGroupId(1);
        button -> setColour(juce::TextButton::buttonColourId, juce::Colours::black.withAlpha(0.1f));
    }

    allButton.setToggleState(true, juce::dontSendNotification);
    presetModel.setPresets(allArray, presetList);
    allButton.onClick = [this]() { presetModel.setPresets(allArray, presetList); };
    longButton.onClick = [this]() { presetModel.setPresets(longArray, presetList); };
    mediumButton.onClick = [this]() { presetModel.setPresets(mediumArray, presetList); };
    shortButton.onClick = [this]() { presetModel.setPresets(shortArray, presetList); };
    userButton.onClick = [this]() { presetModel.setPresets(userArray, presetList); };

    presetManager.reloadOnPresetSave = [this]()
    {

        userArray = presetManager.getUserArray();
        shortArray = presetManager.getShortArray();
        mediumArray = presetManager.getMediumArray();
        longArray = presetManager.getLongArray();
        allArray = presetManager.getAllArray();

        for (auto* button : {&longButton, &shortButton, &mediumButton, &userButton, &allButton}) {
            if (button -> getToggleState())
                button -> onClick();
        }

        //presetModel.reloadList(presetList);
    };
}

PresetManagerGUI::~PresetManagerGUI() {
    presetManager.reloadOnPresetSave = nullptr;
    presetList.setModel(nullptr);
}

void PresetManagerGUI::paint(juce::Graphics &g) {

    g.setColour(juce::Colours::black.withAlpha(0.45f));
    g.fillRoundedRectangle(8.0f, 8.0f, 684.0f, 284.0f, 16.0f);

    g.setColour(juce::Colour(28, 27, 34));
    g.fillRoundedRectangle(15.0f, 15.0f, 670.0f, 270.0f, 14.0f);

    g.setColour(juce::Colour(150, 80, 130).withAlpha(0.08f));
    g.fillRoundedRectangle(15.0f, 15.0f, 670.0f, 270.0f, 14.0f);

    g.setColour(juce::Colour(180, 175, 190).withAlpha(0.35f));
    g.drawRoundedRectangle(
        15.5f,
        15.5f,
        669.0f,
        269.0f,
        14.0f,
        1.0f
    );

    g.setColour(juce::Colours::white.withAlpha(0.06f));
    g.drawRoundedRectangle(
        17.0f,
        17.0f,
        666.0f,
        266.0f,
        12.0f,
        1.0f
    );

    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(20.0f, juce::Font::bold));
    g.drawText("PRESETS", 30, 30, (getWidth() / 3) - 30, 30, juce::Justification::centredLeft);

    g.setColour (juce::Colours::white);

    // vertical split, e.g. between the list and a side section
    g.drawVerticalLine (presetList.getRight() - presetList.getWidth() - 1 , (float) presetList.getY(), (float) presetList.getBottom());
}

void PresetManagerGUI::resized() {

    const int margin = 30;
    const int gap = 10;

    // Divide the screen so the left panel is exactly 1/3 of the total width
    const int leftSectionWidth = getWidth() / 3;
    const int leftPanelWidth = leftSectionWidth - margin;
    const int rightPanelX = leftSectionWidth + gap;
    const int rightPanelWidth = getWidth() - rightPanelX - margin;

    const int listOffset {22};

    // --- RIGHT SIDE: PRESET LIST ---
    presetList.setBounds(
        rightPanelX,
        margin+listOffset,
        rightPanelWidth,
        getHeight() - (margin * 2) - listOffset*2
    );

    // --- LEFT SIDE: TOGGLES AND SAVE/DELETE ---

    // Save/Delete Buttons (At the very bottom of the left side)
    const int buttonHeight = 25;
    const int buttonY = getHeight() - margin - buttonHeight;
    const int buttonWidth = (leftPanelWidth - gap) / 2;

    saveButton.setBounds(
        margin,
        buttonY,
        buttonWidth,
        buttonHeight
    );

    deleteButton.setBounds(
        margin + buttonWidth + gap,
        buttonY,
        buttonWidth,
        buttonHeight
    );

    // Toggle Buttons (Positioned above the Save/Delete buttons in rows of two)
    const int toggleHeight = 25;
    const int row3Y = buttonY - gap - toggleHeight - 35;
    const int row2Y = row3Y - gap - toggleHeight;
    const int row1Y = row2Y - gap - toggleHeight;

    const int toggleColWidth = (leftPanelWidth - gap) / 2;

    // Top Row
    allButton.setBounds(
        margin,
        row1Y,
        toggleColWidth,
        toggleHeight
    );

    longButton.setBounds(
        margin + toggleColWidth + gap,
        row1Y,
        toggleColWidth,
        toggleHeight
    );

    // Middle Row
    mediumButton.setBounds(
        margin,
        row2Y,
        toggleColWidth,
        toggleHeight
    );

    shortButton.setBounds(
        margin + toggleColWidth + gap,
        row2Y,
        toggleColWidth,
        toggleHeight
    );

    // Bottom Row (Since there are 5 buttons, the 5th spans the full width for a clean look)
    userButton.setBounds(
        margin,
        row3Y,
        leftPanelWidth,
        toggleHeight
    );
}