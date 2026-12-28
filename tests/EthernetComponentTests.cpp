// EthernetComponent hands the board's wiring to the platform's driver at
// boot. A game plays without a network, so whatever goes wrong here, the boot
// carries on.

#include <gtest/gtest.h>

#include "EthernetComponent.h"
#include "EthernetPort.h"

using namespace DekiEthernet;

namespace
{

class FakePort : public IEthernetPort
{
public:
    bool refuse = false;
    int starts = 0;
    EthernetSettings settings;
    EthernetStatus status = EthernetStatus::Off;

    bool Start(const EthernetSettings& wanted) override
    {
        ++starts;
        settings = wanted;
        status = refuse ? EthernetStatus::Failed : EthernetStatus::NoCable;
        return !refuse;
    }
    void Stop() override { status = EthernetStatus::Off; }
    EthernetStatus GetStatus() const override { return status; }
    std::string GetAddress() const override { return IsConnected() ? "192.168.1.20" : ""; }
    int GetSpeed() const override { return 0; }
    std::array<uint8_t, 6> GetMacAddress() const override { return {}; }
    void StartTimeSync(const char*) override {}
    bool IsTimeSynced() const override { return false; }
    const char* GetLastError() const override { return refuse ? "no chip answered" : ""; }
};

class EthernetComponentTest : public ::testing::Test
{
protected:
    void SetUp() override { EthernetPort::SetCurrent(&port); }
    void TearDown() override { EthernetPort::SetCurrent(nullptr); }

    static bool Boots(EthernetComponent& step)
    {
        bool carriesOn = false;
        step.Setup([&](bool ok) { carriesOn = ok; });
        return carriesOn;
    }

    FakePort port;
};

}  // namespace

TEST_F(EthernetComponentTest, HandsTheBoardsWiringToTheDriver)
{
    EthernetComponent step;
    step.hostName = "kitchen-panel";
    step.resetPin = 51;
    step.phyAddress = 1;
    step.mdcPin = 2;
    step.mdioPin = 3;
    step.clockPin = 32;
    step.txEnablePin = 33;
    step.txData0Pin = 41;
    step.txData1Pin = 42;
    step.rxValidPin = 45;
    step.rxData0Pin = 46;
    step.rxData1Pin = 47;
    EXPECT_TRUE(Boots(step));
    ASSERT_EQ(port.starts, 1);
    EXPECT_EQ(port.settings.hostName, "kitchen-panel");
    EXPECT_EQ(port.settings.resetPin, 51);
    EXPECT_EQ(port.settings.phyAddress, 1);
    EXPECT_EQ(port.settings.mdcPin, 2);
    EXPECT_EQ(port.settings.mdioPin, 3);
    EXPECT_EQ(port.settings.clockPin, 32);
    EXPECT_EQ(port.settings.txEnablePin, 33);
    EXPECT_EQ(port.settings.txData0Pin, 41);
    EXPECT_EQ(port.settings.txData1Pin, 42);
    EXPECT_EQ(port.settings.rxValidPin, 45);
    EXPECT_EQ(port.settings.rxData0Pin, 46);
    EXPECT_EQ(port.settings.rxData1Pin, 47);
}

// The two lists of defaults say the same.
TEST_F(EthernetComponentTest, ItsDefaultsAreTheDriversDefaults)
{
    EthernetComponent step;
    EXPECT_TRUE(Boots(step));
    const EthernetSettings defaults;
    EXPECT_EQ(port.settings.hostName, defaults.hostName);
    EXPECT_EQ(port.settings.resetPin, defaults.resetPin);
    EXPECT_EQ(port.settings.phyAddress, defaults.phyAddress);
    EXPECT_EQ(port.settings.mdcPin, defaults.mdcPin);
    EXPECT_EQ(port.settings.mdioPin, defaults.mdioPin);
    EXPECT_EQ(port.settings.clockPin, defaults.clockPin);
    EXPECT_EQ(port.settings.txEnablePin, defaults.txEnablePin);
    EXPECT_EQ(port.settings.txData0Pin, defaults.txData0Pin);
    EXPECT_EQ(port.settings.txData1Pin, defaults.txData1Pin);
    EXPECT_EQ(port.settings.rxValidPin, defaults.rxValidPin);
    EXPECT_EQ(port.settings.rxData0Pin, defaults.rxData0Pin);
    EXPECT_EQ(port.settings.rxData1Pin, defaults.rxData1Pin);
}

TEST_F(EthernetComponentTest, TheBootDoesNotWaitForACable)
{
    EthernetComponent step;
    EXPECT_TRUE(Boots(step));
    EXPECT_EQ(port.GetStatus(), EthernetStatus::NoCable);
    EXPECT_FALSE(port.IsConnected());
}

TEST_F(EthernetComponentTest, APortThatDoesNotStartLeavesTheBootGoing)
{
    port.refuse = true;
    EthernetComponent step;
    EXPECT_TRUE(Boots(step));
}

TEST_F(EthernetComponentTest, APlatformWithoutADriverBootsOn)
{
    EthernetPort::SetCurrent(nullptr);
    EthernetComponent step;
    EXPECT_TRUE(Boots(step));
}

TEST_F(EthernetComponentTest, ConnectedIsTheOnlyStatusThatCounts)
{
    for (EthernetStatus s :
         { EthernetStatus::Off, EthernetStatus::NoCable, EthernetStatus::GettingAddress, EthernetStatus::Failed })
    {
        port.status = s;
        EXPECT_FALSE(port.IsConnected());
    }
    port.status = EthernetStatus::Connected;
    EXPECT_TRUE(port.IsConnected());
}
