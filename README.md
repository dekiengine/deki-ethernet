# Deki Ethernet

A wired network for the Deki Engine: a boot step that starts a board's Ethernet port, and the port's cable, address and speed for the game.

This package is the interface. The platform package supplies the driver: `deki-esp32-integration` for the ESP32-P4. On the desktop there is none, `EthernetPort::GetCurrent()` is null, and games use the computer's own network.

Part of [Deki Engine](https://github.com/dekiengine/deki-engine).

## Set up

Add an **Ethernet** component to the platform's boot scene and list it in `setupComponents`. Its pins are those between the processor and the board's Ethernet chip, over RMII, from the board's schematic. The defaults are the pins of Espressif's ESP32-P4 boards. A build carries the driver only when a scene has this component.

The boot does not wait for a cable or an address. A cable can come and go while the game runs, and the port follows by itself. The address comes from the network's DHCP server.

## Use

```cpp
#include "EthernetPort.h"  // from deki-ethernet

if (auto* port = DekiEthernet::EthernetPort::GetCurrent())
{
    if (port->IsConnected())
    {
        // such as "192.168.1.20", and 10 or 100 megabits a second
        std::string address = port->GetAddress();
        int speed = port->GetSpeed();
    }
    // Off, NoCable, GettingAddress, Connected or Failed
    DekiEthernet::EthernetStatus status = port->GetStatus();
}
```

Once it is connected, `deki-http` goes over it with nothing more to do.

`StartTimeSync("pool.ntp.org")` keeps the device's clock set from the network, and `IsTimeSynced()` says when it has been.

## Which boards

ESP32-P4 boards with an Ethernet chip on RMII that sends the 50 MHz clock to the processor. The driver uses the registers every such chip has. It has been run with the IP101GRR of the Olimex ESP32-P4-PC.

Not there yet: a fixed address instead of DHCP, the classic ESP32, chips on SPI such as the W5500, and gigabit (RGMII).

## Install

Package Manager in the Deki Editor, or `DekiEditor --packages-add deki-ethernet <project>`.

## Dependencies

None.

## Community

Questions, ideas and what you made with Deki: [the Deki Discord](https://dekiengine.com/discord/).

## License

Apache 2.0. See [LICENSE](LICENSE).
