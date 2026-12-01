#pragma once

#include <cassert>
#include <limits>
#include <memory>
#include <optional>
#include <type_traits>
#include <vamp-hostsdk/Plugin.h>
#include <vamp-hostsdk/PluginHostAdapter.h>
#include <vamp-hostsdk/PluginLoader.h>
#include <vamp-hostsdk/PluginWrapper.h>

#include "ive.h"

#ifdef IVE_IN_PLUGIN
#error The plugin and the host headers of the Ircam Vamp Extension cannot be included in the same source file.
#endif
#define IVE_IN_HOST 1

// The classes of the hosts are in a dedicated namespace (see ive.h)
// clang-format off
#define IVE_FILE_BEGIN namespace Ive { inline namespace IVE_HOST_NAMESPACE {
#define IVE_FILE_END } }
// clang-format on

IVE_FILE_BEGIN

#include "IvePluginExtension.hpp"

class PluginWrapper
: public Vamp::HostExt::PluginWrapper
, public PluginExtension
{
public:
    PluginWrapper(Vamp::Plugin* plugin, std::string const& key);
    ~PluginWrapper() override;

    // PluginExtension
    InputList getInputDescriptors() const override;
    void setPreComputingFeatures(Vamp::Plugin::FeatureSet const& fs) override;

    OutputExtraList getOutputExtraDescriptors(size_t outputDescriptorIndex) const override;
    std::optional<VoiceDescriptor> getOutputVoiceDescriptor(size_t outputDescriptorIndex) const override;
    size_t getOutputVoiceCount(size_t outputDescriptorIndex) const override;
    void setOutputVoiceCount(std::string const& identifier, size_t count) override;
    bool isAliasParameter(std::string const& identifier) const override;
    void setFrequencyDomainWindow(std::vector<float> const& window) override;

private:
    bool isVersionSupported(int major, int minor, int patch) const;

    class FeatureContainer
    {
    public:
        FeatureContainer() = default;
        ~FeatureContainer() = default;

        void initialize(Vamp::Plugin::FeatureSet const& fs);
        unsigned int getSize() const;
        VampFeatureList const* getData() const;

    private:
        std::vector<VampFeatureList> mFeatureList;
        std::vector<std::vector<VampFeatureUnion>> mFeatures;
        std::vector<std::vector<std::tuple<std::string, std::vector<float>>>> mData;
    };

    VampPluginHandle mPluginHandle{nullptr};
    void* mLibraryHandle{nullptr};
    IvePluginDescriptor const* mDescriptor{nullptr};
    FeatureContainer mComputingFeatures;
};

IVE_FILE_END
