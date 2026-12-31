/*
    RS Broken Media as module.wasm: the original's processor, wrapped by the kit's plugin.cpp. RSBROKENMEDIA_HEADLESS leaves
    out the editor, which is ui.wasm (editor.cpp).
*/

#include <wclap_juce/plugin.h>

#include <clap/plugin-features.h>

const wclap_juce::PluginInfo& wclap_juce::getPluginInfo()
{
    static const char* const features[] = { CLAP_PLUGIN_FEATURE_AUDIO_EFFECT, CLAP_PLUGIN_FEATURE_GLITCH, CLAP_PLUGIN_FEATURE_DISTORTION,
                                            CLAP_PLUGIN_FEATURE_STEREO, CLAP_PLUGIN_FEATURE_MONO, nullptr };

    static const PluginInfo info {
        "com.reillyspitzfaden.RSBrokenMedia",
        "RS Broken Media",
        JucePlugin_Manufacturer,
        "https://github.com/reillypascal/RSBrokenMedia",
        JucePlugin_VersionString,
        "Tape speed changes, CD skips, distortion and codecs that change with every pulse of a clock",
        features,
        "/ui/index.html",
        755,
        575
    };

    return info;
}
