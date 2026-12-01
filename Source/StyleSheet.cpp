#include "StyleSheet.h"

void CustomLNF::drawRotarySlider(juce::Graphics &g, const int x, const int y,
                                 const int width,
                                 const int height,
                                 const float sliderPosProportional,
                                 const float rotaryStartAngle, float rotaryEndAngle,
                                 juce::Slider &slider) {

  auto XY = static_cast<float>(slider.getX() + slider.getY());
  auto dialImage = juce::ImageCache::getFromMemory(BinaryData::dial_png,
                                                   BinaryData::dial_pngSize);

    auto bgKnob = juce::ImageCache::getFromMemory(BinaryData::knobBg_png,
                                              BinaryData::knobBg_pngSize);

  if (bgKnob.isValid() || dialImage.isValid()) {
    auto angle = rotaryStartAngle +
                 (rotaryEndAngle - rotaryStartAngle) * sliderPosProportional;

    float centerX = static_cast<float>(x) + static_cast<float>(width) / 2.0f,
          centerY = static_cast<float>(y) + static_cast<float>(height) / 2.0f;

    auto drawSize = static_cast<float>(juce::jmin(width, height));

    juce::Rectangle<float> knobBounds(centerX - drawSize / 2.0f,
                                      centerY - drawSize / 2.0f, drawSize,
                                      drawSize);

    {
      juce::Graphics::ScopedSaveState saved(g);
      auto bgAngle = juce::jmap(-angle, 0.0f, 0.02f);
      g.addTransform(
          juce::AffineTransform::rotation(bgAngle, centerX, centerY));

      g.drawImage(bgKnob, knobBounds);
    }
    {
      juce::Graphics::ScopedSaveState saved(g);
      g.addTransform(juce::AffineTransform::rotation(angle, centerX, centerY));

      g.drawImage(dialImage, knobBounds);
    }

    {
      float darknessLevel = juce::jmap(XY, 0.0f, 1200.0f, 0.0f, 0.5f);
      g.setColour(juce::Colours::black.withAlpha(darknessLevel));
      g.fillEllipse(knobBounds);
    }

    auto screenPos = slider.localPointToGlobal(juce::Point<int>(0, 0));

    auto getHashNorm = [&](int seed1, int seed2) {
      int hash = std::abs((screenPos.x * seed1 + screenPos.y * seed2)) % 1000;
      return static_cast<float>(hash) / 1000.0f;
    };

    // Extract unique random normalized values per knob
    float lightAngleHash = getHashNorm(37, 19);  // Reflection angle
    float tintHueHash    = getHashNorm(53, 29);  // Accent glow hue

    // 2. Add dynamic metallic reflection highlight (rotates a light source per knob)
    float reflectionAngle = lightAngleHash * juce::MathConstants<float>::twoPi;
    float rx = std::cos(reflectionAngle) * (drawSize / 2.0f);
    float ry = std::sin(reflectionAngle) * (drawSize / 2.0f);

    juce::ColourGradient sheenGrad(
        juce::Colours::white.withAlpha(0.05f), centerX - rx, centerY - ry,
        juce::Colours::transparentBlack,       centerX + rx, centerY + ry,
        false
    );

    g.setGradientFill(sheenGrad);
    g.fillEllipse(knobBounds);

    // 4. Add subtle hue variation to the outer rim
    juce::Colour subtleTint = juce::Colour::fromHSV(tintHueHash, 0.4f, 1.0f, 0.12f);
    g.setColour(subtleTint);
    g.drawEllipse(knobBounds.reduced(1.0f), 1.5f);
  }
}

void CustomLNF::drawLinearSlider(juce::Graphics &g, int x, int y, int width,
                                 const int height, float sliderPosProportional,
                                 float minSliderPos, float maxSliderPos,
                                 juce::Slider::SliderStyle,
                                 juce::Slider &slider) {
  juce::ignoreUnused(sliderPosProportional, minSliderPos, maxSliderPos);
  g.setColour(myColours::accent);
  g.setFont(juce::FontOptions(getBasicFont()).withHeight(18.0f));
  g.drawText(slider.getTextFromValue(slider.getValue()), x, y, width, height,
             juce::Justification::centred);
}

// void CustomLNF::drawToggleButton(juce::Graphics &g, juce::ToggleButton &button,
//                                  bool shouldDrawButtonAsHighlighted,
//                                  bool shouldDrawButtonAsDown) {
//
//   juce::ignoreUnused(shouldDrawButtonAsHighlighted, shouldDrawButtonAsDown);
//
//   auto bounds = button.getLocalBounds().toFloat();
//
//   if (button.getToggleState()) {
//     g.setColour(myColours::pink);
//   } else {
//     g.setColour(myColours::pink.withAlpha(0.3f));
//   }
//
//   g.fillRoundedRectangle(bounds, 4.0f);
//
//   g.setColour(myColours::almostBlack);
//   g.setFont(juce::Font(getBasicFont()).withHeight(15.0f));
//
//   g.drawText(button.getButtonText(), bounds, juce::Justification::centred);
// }

void CustomLNF::drawButtonText(juce::Graphics &g, juce::TextButton &button,
                               bool shouldDrawButtonAsHighlighted,
                               bool shouldDrawButtonAsDown) {

  juce::ignoreUnused(shouldDrawButtonAsHighlighted, shouldDrawButtonAsDown);

  auto bounds = button.getLocalBounds().toFloat();

  if (button.getToggleState()) {
    g.setColour(myColours::accent);
  } else {
    g.setColour(myColours::background);
  }

  g.setFont(juce::FontOptions(getBasicFont()).withHeight(24.0f));
  g.drawText(button.getButtonText(), bounds, juce::Justification::centred);
}
//
// void CustomLNF::drawButtonBackground(juce::Graphics &g, juce::Button &button,
//                                      const juce::Colour &colour,
//                                      bool shouldDrawButtonAsHighlighted,
//                                      bool shouldDrawButtonAsDown) {
//   juce::ignoreUnused(colour, shouldDrawButtonAsHighlighted,
//                      shouldDrawButtonAsDown);
// }

juce::Label *CustomLNF::createSliderTextBox(juce::Slider &slider) {

  juce::Label *label = juce::LookAndFeel_V4::createSliderTextBox(slider);

  label->setFont(juce::FontOptions(getBasicFont()).withHeight(17.0f));

  label->setColour(juce::Label::backgroundColourId,
                   juce::Colours::transparentBlack);
  label->setColour(juce::Label::outlineColourId,
                   juce::Colours::transparentBlack);
  label->setColour(juce::Label::textColourId, myColours::background);
  label->setJustificationType(juce::Justification::centred);

  return label;
}

void CustomLNF::drawLabel (juce::Graphics& g, juce::Label& label)
{

  // 2. Only draw the text if the user isn't currently typing into it
  if (! label.isBeingEdited())
  {
    // Set the opacity based on whether the label is enabled or disabled
    const auto alpha = label.isEnabled() ? 1.0f : 0.5f;
    g.setColour (label.findColour (juce::Label::textColourId).withMultipliedAlpha (alpha));
    g.setFont (getLabelFont (label));

    // 3. Draw the text inside the bounds of the label
    auto textArea = getLabelBorderSize (label).subtractedFrom (label.getLocalBounds());

    g.drawFittedText (label.getText(),
                      textArea,
                      label.getJustificationType(),
                      juce::jmax (1, static_cast<int>(static_cast<float>(textArea.getHeight()) /
                                    getLabelFont(label).getHeight())),
                      label.getMinimumHorizontalScale());
  }
}
