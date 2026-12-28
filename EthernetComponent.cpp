#include "EthernetComponent.h"
#include "EthernetPort.h"

#include <deki/LogSystem.h>

namespace DekiEthernet
{

void EthernetComponent::Setup(SetupCallback onComplete)
{
    EthernetSettings settings;
    settings.mdcPin = mdcPin;
    settings.mdioPin = mdioPin;
    settings.resetPin = resetPin;
    settings.phyAddress = phyAddress;
    settings.clockPin = clockPin;
    settings.txEnablePin = txEnablePin;
    settings.txData0Pin = txData0Pin;
    settings.txData1Pin = txData1Pin;
    settings.rxValidPin = rxValidPin;
    settings.rxData0Pin = rxData0Pin;
    settings.rxData1Pin = rxData1Pin;
    settings.hostName = hostName;

    // A port that does not start is reported, and the boot carries on: a game
    // plays without a network.
    IEthernetPort* port = EthernetPort::GetCurrent();
    if (!port)
    {
        DEKI_LOG_WARNING("EthernetComponent: this platform has no Ethernet driver");
    }
    else if (!port->Start(settings))
    {
        DEKI_LOG_ERROR("EthernetComponent: Ethernet did not start: %s", port->GetLastError());
    }

    if (onComplete)
    {
        onComplete(true);
    }
}

}  // namespace DekiEthernet
