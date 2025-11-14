# FL Studio Plugin Project

Professional VST3 plugin built with JUCE framework.

## Prerequisites

- **CMake** 3.15 or higher
- **Visual Studio 2022** (Community Edition or higher)
- **JUCE Framework** (will be set up below)

## Setup Instructions

### 1. Download JUCE

```powershell
cd d:\Projects\Audio\FL-Studio\1\FLPlugin
git clone https://github.com/juce-framework/JUCE.git
```

Or download from: <https://juce.com/get-juce/download>

### 2. Configure and Build

```powershell
# Create build directory
mkdir Build
cd Build

# Configure with CMake
cmake .. -G "Visual Studio 17 2022" -A x64

# Build the plugin
cmake --build . --config Release
```

### 3. Install to FL Studio

The plugin will be automatically copied after build. Manual installation:

**VST3 Location:**

- Copy from: `Build\FLPlugin_artefacts\Release\VST3\FLPlugin.vst3`
- To: `C:\Program Files\Common Files\VST3\`

### 4. Scan in FL Studio

1. Open **FL Studio**
2. Go to **Options** → **Manage Plugins** (F10)
3. Click **Find Plugins** or add the VST3 folder
4. FL Studio will scan and add your plugin

## Project Structure

```
FLPlugin/
├── CMakeLists.txt          # Build configuration
├── JUCE/                   # JUCE framework (after clone)
├── Source/                 # Plugin source code
│   ├── PluginProcessor.h   # Audio processing logic
│   ├── PluginProcessor.cpp
│   ├── PluginEditor.h      # GUI interface
│   └── PluginEditor.cpp
├── Resources/              # Assets (icons, etc.)
└── Build/                  # Build output (generated)
```

## Features

- **VST3 Format** - Compatible with FL Studio and other DAWs
- **Parameter Management** - Gain and Mix controls with automation
- **Professional DSP** - Built with JUCE DSP module
- **Modern GUI** - Customizable interface
- **Preset Support** - Save/load settings

## Development

### Build Configurations

- **Debug**: `cmake --build . --config Debug`
- **Release**: `cmake --build . --config Release`

### Rebuild

```powershell
cd Build
cmake --build . --config Release --clean-first
```

### Testing

Test your plugin in:

- FL Studio (primary target)
- REAPER (excellent for debugging)
- Standalone build (automatic)

## Customization

### Change Plugin Name

Edit `CMakeLists.txt`:

```cmake
PRODUCT_NAME "YourPluginName"
COMPANY_NAME "YourCompany"
```

### Add Parameters

Edit `PluginProcessor.cpp` constructor:

```cpp
std::make_unique<juce::AudioParameterFloat> ("param_id", "Name", 
    juce::NormalisableRange<float> (min, max), default)
```

### Modify GUI

Edit `PluginEditor.cpp` - add sliders, buttons, custom graphics

## Troubleshooting

**CMake can't find JUCE:**

- Ensure JUCE folder is in the plugin directory
- Check `CMakeLists.txt` path: `add_subdirectory(JUCE)`

**Plugin doesn't appear in FL Studio:**

- Check VST3 is in `C:\Program Files\Common Files\VST3\`
- Rescan plugins in FL Studio (F10 → Find Plugins)
- Check Windows Event Viewer for load errors

**Build errors:**

- Ensure Visual Studio 2022 is installed
- Run CMake from Visual Studio Developer Command Prompt
- Update JUCE to latest version

## Resources

- [JUCE Documentation](https://docs.juce.com)
- [JUCE Forum](https://forum.juce.com)
- [FL Studio Plugin Format](https://www.image-line.com/fl-studio-learning/fl-studio-online-manual/html/plugins_manage.htm)

## License

Specify your license here.
