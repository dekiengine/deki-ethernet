#include "EthernetPort.h"

namespace DekiEthernet
{

namespace
{
IEthernetPort* s_CurrentEthernet = nullptr;
}

void EthernetPort::SetCurrent(IEthernetPort* driver)
{
    s_CurrentEthernet = driver;
}

IEthernetPort* EthernetPort::GetCurrent()
{
    return s_CurrentEthernet;
}

}  // namespace DekiEthernet
