/*
    Copyright (C) 2026 INDI Library contributors

    This library is free software; you can redistribute it and/or
    modify it under the terms of the GNU Lesser General Public
    License as published by the Free Software Foundation; either
    version 2.1 of the License, or (at your option) any later version.

    This library is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    Lesser General Public License for more details.

    You should have received a copy of the GNU Lesser General Public
    License along with this library; if not, write to the Free Software
    Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
*/

// Regression tests for CCD_COOLER requests in ToupBase. They drive the driver as a
// client does (ISNewSwitch) against the fake SDK and assert on what reached the camera.

#include "fake_toupcam.h"
#include "indi_toupbase.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <string>
#include <unistd.h>

namespace
{
ToupcamModelV2 coolerModel()
{
    ToupcamModelV2 model {};
    model.name = "Fake TEC camera";
    model.flag = TOUPCAM_FLAG_TEC_ONOFF;
    model.res[0] = {640, 480};
    model.preview = 1;
    model.xpixsz = model.ypixsz = 3.76f;
    return model;
}

const ToupcamModelV2 kModel = coolerModel();

ToupcamDeviceV2 coolerDevice()
{
    ToupcamDeviceV2 device {};
    std::snprintf(device.displayname, sizeof(device.displayname), "Fake");
    std::snprintf(device.id, sizeof(device.id), "fake-1");
    device.model = &kModel;
    return device;
}

const ToupcamDeviceV2 kDevice = coolerDevice();

int tecWrites(int value)
{
    const auto &writes = FakeToupcam::state().writes;
    return static_cast<int>(std::count(writes.begin(), writes.end(),
                                       std::make_pair(static_cast<unsigned>(TOUPCAM_OPTION_TEC), value)));
}

// What the driver last published for CCD_COOLER: its state and the switch that is On.
struct Published
{
    std::string state;
    std::string on;
};

class CoolerTest : public ::testing::Test
{
    protected:
        void SetUp() override
        {
            FakeToupcam::reset();
            driver.reset(new ToupBase(&kDevice, "Fake"));
            driver->initProperties();
            FakeToupcam::state().writes.clear();
        }

        // Sends CCD_COOLER exactly as a client does and returns what the driver
        // published in reply on stdout.
        Published request(bool on)
        {
            ISState states[] = { on ? ISS_ON : ISS_OFF, on ? ISS_OFF : ISS_ON };
            char coolerOn[] = "COOLER_ON", coolerOff[] = "COOLER_OFF";
            char *names[] = { coolerOn, coolerOff };

            fflush(stdout);
            FILE *capture = tmpfile();
            const int savedStdout = dup(STDOUT_FILENO);
            dup2(fileno(capture), STDOUT_FILENO);
            INDI::DefaultDevice *device = driver.get();
            const bool handled = device->ISNewSwitch(driver->getDeviceName(), "CCD_COOLER", states, names, 2);
            fflush(stdout);
            dup2(savedStdout, STDOUT_FILENO);
            close(savedStdout);

            std::string xml;
            rewind(capture);
            char buffer[4096];
            size_t n;
            while ((n = fread(buffer, 1, sizeof(buffer), capture)) > 0)
                xml.append(buffer, n);
            fclose(capture);

            EXPECT_TRUE(handled);
            return parse(xml);
        }

        static std::string attribute(const std::string &tag, const std::string &name)
        {
            const auto start = tag.find(name + "='");
            if (start == std::string::npos)
                return {};
            const auto begin = start + name.size() + 2;
            return tag.substr(begin, tag.find('\'', begin) - begin);
        }

        static Published parse(const std::string &xml)
        {
            Published result;
            const auto vector = xml.rfind("<setSwitchVector");
            if (vector == std::string::npos || attribute(xml.substr(vector, xml.find('>', vector) - vector), "name") != "CCD_COOLER")
                return result;
            const auto end = xml.find("</setSwitchVector>", vector);
            const std::string body = xml.substr(vector, end - vector);
            result.state = attribute(body.substr(0, body.find('>')), "state");
            static const char *const elements[] = { "COOLER_ON", "COOLER_OFF" };
            for (const char *element : elements)
            {
                const auto at = body.find(std::string("name='") + element + "'");
                const auto value = body.find('>', at) + 1;
                const std::string text = body.substr(value, body.find('<', value) - value);
                if (text.find("On") != std::string::npos)
                    result.on = element;
            }
            return result;
        }

        std::unique_ptr<ToupBase> driver;
};
}

// The cached switch says OFF but the camera's TEC is running, e.g. after
// SetTemperature() turned it on or after a reconnect. OFF must reach the camera.
TEST_F(CoolerTest, OffReachesCameraWhenCachedSwitchAlreadyOff)
{
    request(false);                   // cache OFF while the camera is off
    FakeToupcam::state().tec = 1;     // TEC turned on without a CCD_COOLER request
    FakeToupcam::state().writes.clear();

    const auto published = request(false);

    EXPECT_EQ(tecWrites(0), 1);
    EXPECT_EQ(FakeToupcam::state().tec, 0);
    EXPECT_EQ(published.state, "Idle");
    EXPECT_EQ(published.on, "COOLER_OFF");
}

// A failed TEC read must not suppress an OFF request. The write is read back.
TEST_F(CoolerTest, OffIsWrittenWhenTecReadFails)
{
    FakeToupcam::state().tec = 1;
    FakeToupcam::state().failTecReadNumber = 1;

    const auto published = request(false);

    EXPECT_EQ(tecWrites(0), 1);
    EXPECT_EQ(FakeToupcam::state().tec, 0);
    EXPECT_EQ(FakeToupcam::state().tecReads, 2);
    EXPECT_EQ(published.state, "Idle");
    EXPECT_EQ(published.on, "COOLER_OFF");
}

// The camera refuses the write: the TEC keeps running and the driver says so.
TEST_F(CoolerTest, RefusedOffIsReportedAsAlert)
{
    FakeToupcam::state().tec = 1;
    FakeToupcam::state().failTecWrite = true;

    const auto published = request(false);

    EXPECT_EQ(published.state, "Alert");
    EXPECT_EQ(published.on, "COOLER_ON");
}

// The SDK accepts the write but the TEC does not change: only a read-back can see it.
TEST_F(CoolerTest, IgnoredOffIsReportedAsAlert)
{
    FakeToupcam::state().tec = 1;
    FakeToupcam::state().ignoreTecWrite = true;

    const auto published = request(false);

    EXPECT_EQ(tecWrites(0), 1);
    EXPECT_EQ(published.state, "Alert");
    EXPECT_EQ(published.on, "COOLER_ON");
}

// The read-back after the write fails: the outcome is unknown, so it is not reported as done.
TEST_F(CoolerTest, UnreadableOutcomeIsReportedAsAlert)
{
    FakeToupcam::state().tec = 1;
    FakeToupcam::state().failTecReadNumber = 2;

    const auto published = request(false);

    EXPECT_EQ(tecWrites(0), 1);
    EXPECT_EQ(published.state, "Alert");
}

// When the camera already reports the requested state nothing is written, and
// the switch shows that state.
TEST_F(CoolerTest, NoWriteWhenCameraAlreadyOff)
{
    const auto published = request(false);

    EXPECT_TRUE(FakeToupcam::state().writes.empty());
    EXPECT_EQ(published.state, "Idle");
    EXPECT_EQ(published.on, "COOLER_OFF");
}

TEST_F(CoolerTest, OnTurnsCoolerOn)
{
    request(false);
    FakeToupcam::state().writes.clear();

    const auto published = request(true);

    EXPECT_EQ(tecWrites(1), 1);
    EXPECT_EQ(published.state, "Busy");
    EXPECT_EQ(published.on, "COOLER_ON");
}

int main(int argc, char **argv)
{
    // Keep the test away from the user's configuration.
    setenv("INDICONFIG", "/dev/null", 1);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
