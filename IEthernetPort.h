#pragma once

#include <array>
#include <cstdint>
#include <string>

namespace DekiEthernet
{

/// How a board's Ethernet chip (its PHY) is wired to the processor, over RMII.
/// The defaults are the pins Espressif's ESP32-P4 boards use. A processor
/// takes only a few pins for each of these.
struct EthernetSettings
{
    // The management bus: its clock and its data.
    int mdcPin = 31;
    int mdioPin = 52;
    // Resets the PHY, low to reset. -1 when it is not wired.
    int resetPin = -1;
    // The PHY's address on that bus, 0 to 31. -1 looks for it.
    int phyAddress = -1;
    // The 50 MHz clock, which comes from the PHY or an oscillator.
    int clockPin = 50;
    int txEnablePin = 49;
    int txData0Pin = 34;
    int txData1Pin = 35;
    int rxValidPin = 28;
    int rxData0Pin = 29;
    int rxData1Pin = 30;
    // What the router lists the device as.
    std::string hostName = "deki";
};

/// Where the wired network has got to.
enum class EthernetStatus : uint8_t
{
    // not started
    Off,
    // started, with no cable in it or nothing at the cable's other end
    NoCable,
    // a cable, and waiting for an address from the router
    GettingAddress,
    // on the network, with an address
    Connected,
    // it could not start; GetLastError says why
    Failed,
};

/// A board's Ethernet port.
///
/// EthernetComponent starts it at boot. From then on a cable can come and go,
/// and the port follows by itself. Its address comes from the network's DHCP server. Once connected, what uses
/// the network (deki-http) goes over it with no more to do.
///
/// The platform package implements it and sets it with EthernetPort::SetCurrent.
class IEthernetPort
{
public:
    virtual ~IEthernetPort() = default;

    /// Starts the port and returns at once; GetStatus follows it. False when
    /// it cannot start. True, with nothing done, when it already runs.
    virtual bool Start(const EthernetSettings& settings) = 0;

    /// Leaves the network and turns the port off.
    virtual void Stop() = 0;

    virtual EthernetStatus GetStatus() const = 0;

    /// True once it is on the network, with an address.
    bool IsConnected() const { return GetStatus() == EthernetStatus::Connected; }

    /// The device's address, such as "192.168.1.20". Empty when not connected.
    virtual std::string GetAddress() const = 0;

    /// The cable's speed in megabits a second, 10 or 100. 0 with no cable.
    virtual int GetSpeed() const = 0;

    /// The port's own hardware address. All zeros before it has started.
    virtual std::array<uint8_t, 6> GetMacAddress() const = 0;

    /// Keeps the device's clock (std::time, std::chrono::system_clock) set
    /// from a network time server, such as "pool.ntp.org", from the next
    /// connection on. Returns at once.
    virtual void StartTimeSync(const char* server) = 0;

    /// True once the clock has been set from the network time server.
    virtual bool IsTimeSynced() const = 0;

    /// Why the last Start failed, or an empty string.
    virtual const char* GetLastError() const = 0;
};

}  // namespace DekiEthernet
