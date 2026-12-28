#pragma once

#include <cstdint>
#include <string>

#include <deki/SetupComponent.h>
#include <deki/reflection/Property.h>
#include "DekiEthernetPackage.h"

namespace DekiEthernet
{

/// Boot-scene component that starts a board's Ethernet port.
///
/// The boot does not wait for a cable or an address: a game asks
/// EthernetPort::GetCurrent()->IsConnected(). A platform without a driver, the
/// desktop included, logs and boots on.
///
/// The pins are those between the processor and the board's Ethernet chip,
/// over RMII. The defaults are the ones Espressif's ESP32-P4 boards use.
DEKI_CATEGORY("Network")
DEKI_DISPLAY_NAME("Ethernet")
DEKI_DESCRIPTION("Starts the board's Ethernet port, for a wired network.")
class DEKI_ETHERNET_API EthernetComponent : public Deki::SetupComponent
{
public:
    DEKI_EXPORT
    DEKI_TOOLTIP("What the router lists the device as. Letters, digits and dashes")
    std::string hostName = "deki";

    DEKI_EXPORT
    DEKI_TOOLTIP("The GPIO that resets the Ethernet chip, low to reset. -1 when it is not wired")
    DEKI_RANGE(-1, 54)
    int32_t resetPin = -1;

    DEKI_EXPORT
    DEKI_TOOLTIP("The Ethernet chip's address on its management bus. -1 looks for it")
    DEKI_RANGE(-1, 31)
    int32_t phyAddress = -1;

    DEKI_EXPORT
    DEKI_TOOLTIP("The management bus's clock, MDC")
    DEKI_RANGE(0, 54)
    int32_t mdcPin = 31;

    DEKI_EXPORT
    DEKI_TOOLTIP("The management bus's data, MDIO")
    DEKI_RANGE(0, 54)
    int32_t mdioPin = 52;

    DEKI_EXPORT
    DEKI_TOOLTIP(
        "The 50 MHz clock that comes in from the Ethernet chip, REF_CLK. The ESP32-P4 takes it on 32, 44 or 50")
    DEKI_RANGE(0, 54)
    int32_t clockPin = 50;

    DEKI_EXPORT
    DEKI_TOOLTIP("Transmit enable, TX_EN. The ESP32-P4 takes it on 33, 40 or 49")
    DEKI_RANGE(0, 54)
    int32_t txEnablePin = 49;

    DEKI_EXPORT
    DEKI_TOOLTIP("Transmit data 0, TXD0. The ESP32-P4 takes it on 34 or 41")
    DEKI_RANGE(0, 54)
    int32_t txData0Pin = 34;

    DEKI_EXPORT
    DEKI_TOOLTIP("Transmit data 1, TXD1. The ESP32-P4 takes it on 35 or 42")
    DEKI_RANGE(0, 54)
    int32_t txData1Pin = 35;

    DEKI_EXPORT
    DEKI_TOOLTIP("Receive valid, CRS_DV. The ESP32-P4 takes it on 28, 45 or 51")
    DEKI_RANGE(0, 54)
    int32_t rxValidPin = 28;

    DEKI_EXPORT
    DEKI_TOOLTIP("Receive data 0, RXD0. The ESP32-P4 takes it on 29, 46 or 52")
    DEKI_RANGE(0, 54)
    int32_t rxData0Pin = 29;

    DEKI_EXPORT
    DEKI_TOOLTIP("Receive data 1, RXD1. The ESP32-P4 takes it on 30, 47 or 53")
    DEKI_RANGE(0, 54)
    int32_t rxData1Pin = 30;

    void Setup(SetupCallback onComplete) override;
    const char* GetSetupName() const override { return "Ethernet"; }
};

}  // namespace DekiEthernet
