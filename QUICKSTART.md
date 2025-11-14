# Quick Start Guide

## First Time Setup

1. **Install Prerequisites**
   - Visual Studio 2022: <https://visualstudio.microsoft.com/downloads/>
   - CMake: <https://cmake.org/download/> (or via VS installer)
   - Git: <https://git-scm.com/download/win>

2. **Get JUCE Framework**

Open PowerShell in the FLPlugin directory:

```powershell
cd d:\Projects\Audio\FL-Studio\1\FLPlugin
git clone https://github.com/juce-framework/JUCE.git
```

3. **Build the Plugin**

```powershell
mkdir Build
cd Build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

4. **Install to FL Studio**

The plugin builds to: `Build\FLPlugin_artefacts\Release\VST3\FLPlugin.vst3`

Copy to: `C:\Program Files\Common Files\VST3\`

Or it copies automatically if `COPY_PLUGIN_AFTER_BUILD TRUE` works.

5. **Use in FL Studio**

- Open FL Studio
- Press **F10** (Manage Plugins)
- Click **Find Plugins**
- Your plugin appears in the effects list

## Next Steps

- Modify `PluginProcessor.cpp` for DSP code
- Customize `PluginEditor.cpp` for GUI
- Add more parameters in the constructor
- Build in Debug mode for development

Happy coding! 🎵
