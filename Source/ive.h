#pragma once

// The version of the API advertised by the plugins in their descriptors (the host only uses the functions supported by
// this version). It must be incremented when functions are added to the descriptor, and it is the version of the
// project used by CMake.
#define IVE_VERSION_MAJOR 0
#define IVE_VERSION_MINOR 0
#define IVE_VERSION_PATCH 9

// The C++ classes of the extension are compiled in an inline namespace of the Ive namespace that differs for the
// plugins and the hosts, and that also depends on the version of the extension for the plugins (e.g.
// Ive::IvePlugin_0_0_9::PluginExtension). The names in the code are unchanged (e.g. Ive::PluginExtension) but the
// symbols of the plugins and of the host never match, as the classes of the Vamp SDK (_VampPlugin and _VampHost
// namespaces). Otherwise, the weak symbols of the inline functions of the classes (e.g. the destructor of a structure)
// can be bound at runtime to the definitions of the host or of another plugin compiled with another version, whose
// layout can differ. Hence, the layout of the C++ classes can change from one version to another (the C interface
// below must remain backward compatible).
#define IVE_PLUGIN_NAMESPACE_IMPL(major, minor, patch) IvePlugin_##major##_##minor##_##patch
#define IVE_PLUGIN_NAMESPACE_EXPAND(major, minor, patch) IVE_PLUGIN_NAMESPACE_IMPL(major, minor, patch)
#define IVE_PLUGIN_NAMESPACE IVE_PLUGIN_NAMESPACE_EXPAND(IVE_VERSION_MAJOR, IVE_VERSION_MINOR, IVE_VERSION_PATCH)
#define IVE_HOST_NAMESPACE IveHost

// clang-format off
#ifdef __cplusplus
#define IVE_EXTERN_CPP_BEGIN extern "C" {
#define IVE_EXTERN_CPP_END }
#else
#define IVE_EXTERN_CPP_BEGIN
#define IVE_EXTERN_CPP_END
#endif
// clang-format on

#ifdef _WIN32
#define IVE_EXTERN_STRUCT extern
#ifdef IVE_LIB_EXPORT
#define IVE_EXTERN __declspec(dllexport) extern
#elif IVE_LIB_IMPORT
#define IVE_EXTERN __declspec(dllimport) extern
#else
#define IVE_EXTERN
#endif
#else // _WIN32
#define IVE_EXTERN_STRUCT
#ifdef IVE_LIB_EXPORT
#define IVE_EXTERN extern
#elif IVE_LIB_IMPORT
#define IVE_EXTERN extern
#else
#define IVE_EXTERN
#endif
#endif

IVE_EXTERN_CPP_BEGIN

#include <stdint.h>
#include <vamp/vamp.h>

typedef VampOutputDescriptor VampInputDescriptor;
// The descriptor of an extra value of the features of an output. Since 0.0.9, the bin names define the names of the
// quantized values of the extra value (e.g. the instrument of a General MIDI program): the name at index i is the name of
// the value minValue + i * quantizeStep, the bin count is the number of names and the bin names are NULL if the values
// have no names (the bin count is then 1). The other fields that are specific to the outputs are not used.
typedef VampOutputDescriptor VampOutputExtraDescriptor;

typedef struct _IvePluginDescriptor
{
    int const api_version_major = IVE_VERSION_MAJOR;
    int const api_version_minor = IVE_VERSION_MINOR;
    int const api_version_patch = IVE_VERSION_PATCH;
    char const* identifier;

    // 0.0.1
    unsigned int (*getInputCount)(VampPluginHandle handle);
    VampInputDescriptor* (*getInputDescriptor)(VampPluginHandle handle, unsigned int index);
    void (*releaseInputDescriptor)(VampInputDescriptor* inputDescriptor);

    // Sets the features of the inputs (the index of a feature list is the index of its input descriptor). The host sets
    // them after the initialisation of the plugin and before the first call to process(). The output descriptors can
    // depend on them (e.g. the number of bins and their names), so the host must set them before retrieving the output
    // descriptors from the initialised instance of the plugin (because the Vamp plugin adapter caches them until the
    // next initialisation or until a parameter or a program changes).
    void (*setPreComputingFeatures)(VampPluginHandle handle, unsigned int numFeatures, VampFeatureList const* features);

    // 0.0.2
    unsigned int (*getOuputExtraCount)(VampPluginHandle handle, unsigned int index);
    VampOutputExtraDescriptor* (*getOuputExtraDescriptor)(VampPluginHandle handle, unsigned int index, unsigned int subindex);

    // 0.0.3 & 0.0.4 (color map support, removed in 0.0.5)
    // These slots preserve the descriptor layout for the hosts that still use them.
    // Plugins must set them to functions that disable the feature and hosts must not use them.
    unsigned char (*reserved0)(VampPluginHandle handle, int index);
    void* (*reserved1)(VampPluginHandle handle, int index, VampFeatureList const* features, float minThreshold, float maxThreshold);
    void (*reserved2)(void* data);

    // 0.0.6
    // The voices of an output are consecutive outputs, starting at the output index, that share the same nature (e.g.
    // the pitches of a polyphonic analysis). The features of the voices are the features lists of the outputs in the
    // feature set. The number of voices is controlled by the host (like a parameter but independently of the parameters,
    // the programs and the presets) and the output descriptors depend on it. The identifier of the first voice must not
    // depend on the number of voices.
    // Gets the current number of voices of the output (1 for a conventional output).
    unsigned int (*getOutputVoiceCount)(VampPluginHandle handle, unsigned int index);
    // Gets the descriptor of the number of voices of the output (name, range, default value...) or NULL if the output
    // has no voices. The value names of the descriptor are not used.
    VampParameterDescriptor* (*getOutputVoiceDescriptor)(VampPluginHandle handle, unsigned int index);
    void (*releaseOutputVoiceDescriptor)(VampParameterDescriptor* descriptor);
    // Sets the number of voices of the output whose first voice has the identifier. The number of voices must be set
    // before retrieving the output descriptors from the instance of the plugin (because the Vamp plugin adapter caches
    // them until a parameter or a program changes) and before the initialisation of the plugin.
    void (*setOutputVoiceCount)(VampPluginHandle handle, char const* identifier, unsigned int count);

    // 0.0.7
    // An alias parameter is a parameter that defines and represents other parameters, the real parameters (e.g. a
    // window size in samples that is an alias of a window duration in milliseconds). Its value only depends on the
    // values of the real parameters (and on the sample rate), so the host neither saves nor compares it: it sets the
    // real parameters to restore the state of the plugin, and it retrieves the values of the real parameters after
    // setting an alias parameter. An alias parameter must not be the alias of another alias parameter. Returns 1 if
    // the parameter is an alias parameter, otherwise 0.
    int (*isAliasParameter)(VampPluginHandle handle, char const* identifier);

    // 0.0.8
    // Sets the window applied by the host to each block of audio before the FFT, for the plugins that expect
    // frequency-domain input. The window contains one coefficient per sample of the block, so the plugin can know the
    // exact scaling of the spectrum (e.g. the sum of the coefficients is the gain of the window for a sinusoid). The
    // host sets the window after the initialisation of the plugin and before the first call to process(), and sets it
    // again if the window changes. If the host doesn't set the window, the plugin must assume a default window.
    void (*setFrequencyDomainWindow)(VampPluginHandle handle, unsigned int size, float const* window);

    // 0.0.9
    // No function is added: the bin names of the extra descriptors define the names of their quantized values (see
    // VampOutputExtraDescriptor), the host must ignore them for the previous versions.
} IvePluginDescriptor;

IVE_EXTERN IvePluginDescriptor const* iveGetPluginDescriptor(unsigned int hostApiVersion, unsigned int index);
typedef IvePluginDescriptor const* (*IvePluginDescriptorFunction)(unsigned int, unsigned int);

IVE_EXTERN_CPP_END
