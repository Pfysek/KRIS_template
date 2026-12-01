#pragma once
#include "BinaryData.h"
#include "MyColors.h"
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_gui_basics/juce_gui_basics.h>

class CustomLNF : public juce::LookAndFeel_V4 {

  public:

  CustomLNF() {
    interLight = juce::Typeface::createSystemTypefaceFor(
        BinaryData::interLight_ttf, BinaryData::interLight_ttfSize);

    interBold = juce::Typeface::createSystemTypefaceFor(
        BinaryData::interBold_ttf, BinaryData::interBold_ttfSize);
  }

  void drawRotarySlider(juce::Graphics &g, int x, int y, int width, int height,
                        float sliderPosProportional, float rotaryStartAngle,
                        float rotaryEndAngle, juce::Slider &slider) override;

  void drawLinearSlider(juce::Graphics &g, int x, int y, int width, int height,
                        float sliderPosProportional, float minSliderPos,
                        float maxSliderPos, juce::Slider::SliderStyle,
                        juce::Slider &) override;

  // void drawToggleButton(juce::Graphics &g, juce::ToggleButton &button,
  //                       bool shouldDrawButtonAsHighlighted,
  //                       bool shouldDrawButtonAsDown) override;

  void drawButtonText(juce::Graphics &g, juce::TextButton &button,
                      bool shouldDrawButtonAsHighlighted,
                      bool shouldDrawButtonAsDown) override;

  // void drawButtonBackground(juce::Graphics &, juce::Button &,
  //                           const juce::Colour &, bool, bool) override;

  juce::Font getTextButtonFont(juce::TextButton&, int buttonHeight) override
  {
    return juce::FontOptions(getBasicFont())
        .withHeight(static_cast<float>(buttonHeight) * 0.45f);
  }
  juce::Label *createSliderTextBox(juce::Slider &slider) override;
  void drawLabel(juce::Graphics &g, juce::Label &label) override;

  [[nodiscard]] juce::Typeface::Ptr getBasicFont() const { return interLight; }
  [[nodiscard]] juce::Typeface::Ptr getBoldFont() const { return interBold; }

private:
  juce::Typeface::Ptr interLight;
  juce::Typeface::Ptr interBold;
};
