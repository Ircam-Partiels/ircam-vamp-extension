# Ircam Vamp Extension
**An extension to the Vamp analysis plug-in format.**

The Ircam Vamp Extension (IVE) provides an interface for 
- receiving features before analysis, 
- defining additional features on output (with the names of their quantized values, e.g. the instrument of a General MIDI program),
- defining several voices for an output (e.g. the pitches of a polyphonic analysis), whose number is controlled by the host,
- defining alias parameters that define and represent other parameters without being saved (e.g. a window size in samples that is an alias of a window duration in milliseconds),
- receiving the window applied by the host before the FFT for the plugins that expect frequency-domain input (e.g. to normalize the amplitudes of a spectrum).

These features are implemented in the CopyMarker, RandomPoint, MultiVoices and AliasParameters example plug-ins respectively.

The C++ classes of the extension are compiled in a namespace that differs for the plug-ins and the hosts, and that depends on the version of the extension for the plug-ins (as the Vamp SDK does with the `_VampPlugin` and `_VampHost` namespaces). The code still uses the `Ive` namespace (e.g. `Ive::PluginExtension`), but the plug-ins and the hosts compiled with different versions never share the symbols of these classes, whose layout can change from one version to another. The `ive_prepare_plugin_target` CMake function also only exports the entry points of the plug-ins (`vampGetPluginDescriptor` and `iveGetPluginDescriptor`).

## Compilation

The compilation system is based on [CMake](https://cmake.org/). The Vamp Plugin SDK is required and a patch must be applied to the sources. By default, the Vamp Plugin SDK is fetched from the [official git repository](https://github.com/vamp-plugins/vamp-plugin-sdk) and the patch is apply automatically. You can manually specify the path to the Vamp Plugin SDK with the `VAMP_SDK_PATH` cmake variable and manually apply the git patch *Patches/Add-IVE-support.patch*. Example plugins can be generated using the cmake variable `IVE_PLUGIN_EXAMPLE`. 

```
add_subdirectory(ircam-vamp-extension)
...
add_library(MyPlugin SHARED ...)
ive_prepare_plugin_target(MyPlugin) 
```

## Credits

Ircam Vamp Extension is designed and developed by Pierre Guillot at [IRCAM IMR department](https://www.ircam.fr/).  
Vamp and the Vamp SDK were designed and made at the Centre for Digital Music at Queen Mary, University of London.  
The Vamp SDK was written by Chris Cannam, copyright (c) 2005-2024 Chris Cannam and QMUL.

