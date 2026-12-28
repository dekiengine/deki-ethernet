# Changelog

Notable changes to `deki-ethernet`. Engine and editor changes are in the
[engine changelog](https://github.com/dekiengine/deki-engine/blob/master/CHANGELOG.md).

A package's `minEngine` names the engine version it needs. Before 1.0 a
breaking change bumps the minor across the editor, the engine and every
package together, so a package with no changes of its own is still released
alongside one that has them.

## Unreleased

### Added
- **A wired network.** The Ethernet component starts a board's Ethernet port at
  boot, and `EthernetPort::GetCurrent()` tells a game whether there is a cable,
  the address, and the speed. It can also keep the clock set from a network
  time server. The driver is in deki-esp32-integration, for the ESP32-P4.
- Japanese, Simplified Chinese and Korean for the component in the Inspector.
