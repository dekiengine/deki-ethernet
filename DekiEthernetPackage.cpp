// Package entry point for deki-ethernet.
#include "DekiEthernetPackage.h"
#include <deki/interop/Plugin.h>
#include <deki/LogSystem.h>

extern void DekiEthernetRegisterComponents();
extern int DekiEthernetGetAutoComponentCount();
extern const Deki::ComponentMeta* DekiEthernetGetAutoComponentMeta(int index);

namespace DekiEthernet
{

#ifdef DEKI_EDITOR
#endif

static bool s_EthernetRegistered = false;

}  // namespace DekiEthernet
// The exports below are C symbols at global scope; the package's own
// registration helpers and statics live in its namespace.
using namespace DekiEthernet;

extern "C"
{
    DEKI_ETHERNET_API int DekiEthernetEnsureRegistered()
    {
#ifdef DEKI_EDITOR
        if (s_EthernetRegistered)
        {
            return ::DekiEthernetGetAutoComponentCount();
        }
        s_EthernetRegistered = true;
        ::DekiEthernetRegisterComponents();
        return ::DekiEthernetGetAutoComponentCount();
#else
        return 0;
#endif
    }

    DEKI_PLUGIN_API const char* DekiPluginGetName()
    {
        return "Deki Ethernet Package";
    }
    DEKI_PLUGIN_API const char* DekiPluginGetVersion()
    {
#ifdef DEKI_PACKAGE_VERSION
        return DEKI_PACKAGE_VERSION;
#else
        return "0.0.0-dev";
#endif
    }
    DEKI_PLUGIN_API int DekiPluginInit()
    {
        return 0;
    }
    DEKI_PLUGIN_API void DekiPluginShutdown()
    {
        s_EthernetRegistered = false;
    }

#ifdef DEKI_EDITOR
    DEKI_PLUGIN_API int DekiPluginGetComponentCount()
    {
        return ::DekiEthernetGetAutoComponentCount();
    }
    DEKI_PLUGIN_API const Deki::ComponentMeta* DekiPluginGetComponentMeta(int index)
    {
        return ::DekiEthernetGetAutoComponentMeta(index);
    }
#else
    DEKI_PLUGIN_API int DekiPluginGetComponentCount()
    {
        return 0;
    }
    DEKI_PLUGIN_API const Deki::ComponentMeta* DekiPluginGetComponentMeta(int)
    {
        return nullptr;
    }
#endif

    DEKI_PLUGIN_API void DekiPluginRegisterComponents()
    {
#ifdef DEKI_EDITOR
        DekiEthernetEnsureRegistered();
#endif
    }

}  // extern "C"
