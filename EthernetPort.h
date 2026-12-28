#pragma once

#include "DekiEthernetPackage.h"
#include "IEthernetPort.h"

namespace DekiEthernet
{

/// The board's Ethernet port. A platform package sets its driver at start-up,
/// and games reach it through GetCurrent(). Null on a platform without one,
/// such as the desktop, where the system's own network is used.
class DEKI_ETHERNET_API EthernetPort
{
public:
    static void SetCurrent(IEthernetPort* driver);
    static IEthernetPort* GetCurrent();
};

}  // namespace DekiEthernet
