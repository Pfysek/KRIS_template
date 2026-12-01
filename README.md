# JUCE Audio Plugin Template

This is a version 1.1 of my template !!! KEEP IN MIND EVERYTHING MIND NOT BE PERFECT YET !!!
This repository is a reusable boilerplate for C++ / JUCE audio plugins. It provides a pre-configured architecture including a preset manager, basic GUI structure with guidelines, and integrated unit testing/benchmarking infrastructure.

## Folder Structure

- `Source/`: Plugin source code.
    - `PluginProcessor.*`: Core audio processing logic (stripped to pass-through).
    - `PluginEditor.*`: UI layout and components (commented-out guidelines).
    - `PresetManager/`: Reusable system for loading/saving XML and Binary presets.
    - `StyleSheet.*` / `MyColors.h`: Custom LookAndFeel and color definitions.
    - `assets/`: UI assets (images, fonts).
- `Tests/`: Directory for unit tests (using Catch2).
- `Benchmarks/`: Directory for performance benchmarks (using Google Benchmark).
- `CMakeLists.txt`: Clean, modular build configuration.

## Key Features

### Preset Manager
The `PresetManager` class handles XML and binary presets.
- **Initialization**: It is initialized in `PluginProcessor` with a folder name (used for user presets in `Documents`).
- **Logic**: It wires into `AudioProcessorValueTreeState` (APVTS) to automatically handle parameter state.
- **GUI**: A ready-to-use `PresetManagerGUI` component is included and wired into the `PluginEditor`.

### GUI Guidelines
The `PluginEditor` comes with the previous project's UI components commented out. This acts as a structural reference for:
- Rotary and Linear sliders.
- Parameter attachments to APVTS.
- Dynamic labels and value displays.
- Custom LookAndFeel application.

## Getting Started: New Plugin Setup

To start a new plugin from this template:

1.  **Configure CMake**:
    - Open `CMakeLists.txt`.
    - Update `project(YourPluginName)`.
    - Update `AAX_IDENTIFIER`, `COMPANY_NAME`, `PLUGIN_MANUFACTURER_CODE`, and `PLUGIN_CODE`.
2.  **Define Parameters**:
    - In `PluginProcessor.cpp`, update `createParameter()` with your desired APVTS parameters.
3.  **Implement DSP**:
    - Add your DSP classes to `Source/`.
    - Instantiate and call them in `PluginProcessor::prepareToPlay` and `processBlock`.
4.  **Build the GUI**:
    - In `PluginEditor.h`, uncomment and rename the slider/attachment members as needed.
    - In `PluginEditor.cpp`, uncomment and adapt the setup logic in the constructor and `resized()` method.
5.  **Configure Preset Folder**:
    - In `PluginProcessor.cpp` constructor, change the `presetManager` initialization string to your plugin's name.
6.  **Add Tests/Benchmarks**:
    - Add `.cpp` files to `Tests/` or `Benchmarks/`.
    - Register them in `CMakeLists.txt` under the `PluginTests` or `PluginBenchmark` targets.

## Dependencies
- **JUCE**: Brought in via CPM (CMake Package Manager).
- **Catch2**: Integrated for unit testing.
- **Google Benchmark**: Integrated for performance analysis.
