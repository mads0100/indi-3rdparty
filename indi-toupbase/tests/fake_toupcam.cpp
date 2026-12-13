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

// Minimal stand-in for libtoupcam, linked only into the unit tests. Behaviour of
// get_Option/put_Option for TOUPCAM_OPTION_TEC follows the SDK header: 0 = off,
// 1 = on. All other calls succeed without touching the outputs.

#include "fake_toupcam.h"

#define TOUPCAM_HRESULT_ERRORCODE_NEEDED // for S_OK and E_FAIL
#include <toupcam.h>

namespace FakeToupcam
{
State &state()
{
    static State s;
    return s;
}

void reset()
{
    state() = State();
}
}

static Toupcam_t fakeHandle;

TOUPCAM_API(HRESULT) Toupcam_get_Option(HToupcam /* h */, unsigned iOption, int* piValue)
{
    auto &s = FakeToupcam::state();
    if (iOption == TOUPCAM_OPTION_TEC)
    {
        ++s.tecReads;
        if (s.failTecRead || s.tecReads == s.failTecReadNumber)
            return E_FAIL;
        *piValue = s.tec;
        return S_OK;
    }
    *piValue = 0;
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_Option(HToupcam /* h */, unsigned iOption, int iValue)
{
    auto &s = FakeToupcam::state();
    s.writes.emplace_back(iOption, iValue);
    if (iOption == TOUPCAM_OPTION_TEC)
    {
        if (s.failTecWrite)
            return E_FAIL;
        if (!s.ignoreTecWrite)
            s.tec = iValue;
    }
    return S_OK;
}

TOUPCAM_API(const char*) Toupcam_Version()
{
    return "fake";
}

TOUPCAM_API(unsigned) Toupcam_EnumV2(ToupcamDeviceV2 /* arr */[TOUPCAM_MAX])
{
    return 0;
}

TOUPCAM_API(HToupcam) Toupcam_Open(const char* /* camId */)
{
    return &fakeHandle;
}

TOUPCAM_API(void) Toupcam_Close(HToupcam /* h */)
{
}

TOUPCAM_API(HRESULT) Toupcam_AbbOnce(HToupcam /* h */, PITOUPCAM_BLACKBALANCE_CALLBACK /* funBB */, void* /* ctxBB */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_AwbInit(HToupcam /* h */, PITOUPCAM_WHITEBALANCE_CALLBACK /* funWB */, void* /* ctxWB */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_PullImageWithRowPitchV2(HToupcam /* h */, void* /* pImageData */, int /* bits */,
        int /* rowPitch */, ToupcamFrameInfoV2* /* pInfo */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_ST4PlusGuide(HToupcam /* h */, unsigned /* nDirect */, unsigned /* nDuration */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_StartPullModeWithCallback(HToupcam /* h */, PTOUPCAM_EVENT_CALLBACK /* funEvent */,
        void* /* ctxEvent */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_Stop(HToupcam /* h */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_Trigger(HToupcam /* h */, unsigned short /* nNumber */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_BlackBalance(HToupcam /* h */, unsigned short /* aSub */[3])
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_Brightness(HToupcam /* h */, int* /* Brightness */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_Contrast(HToupcam /* h */, int* /* Contrast */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_ExpTimeRange(HToupcam /* h */, unsigned* /* nMin */, unsigned* /* nMax */,
        unsigned* /* nDef */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_ExpoAGain(HToupcam /* h */, unsigned short* /* Gain */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_ExpoAGainRange(HToupcam /* h */, unsigned short* /* nMin */, unsigned short* /* nMax */,
        unsigned short* /* nDef */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_FpgaVersion(HToupcam /* h */, char /* fpgaver */[16])
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_FwVersion(HToupcam /* h */, char /* fwver */[16])
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_Gamma(HToupcam /* h */, int* /* Gamma */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_Hue(HToupcam /* h */, int* /* Hue */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_HwVersion(HToupcam /* h */, char /* hwver */[16])
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_LevelRange(HToupcam /* h */, unsigned short /* aLow */[4], unsigned short /* aHigh */[4])
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_MaxBitDepth(HToupcam /* h */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_ProductionDate(HToupcam /* h */, char /* pdate */[10])
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_RawFormat(HToupcam /* h */, unsigned* /* pFourCC */, unsigned* /* pBitsPerPixel */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_Revision(HToupcam /* h */, unsigned short* /* pRevision */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_Saturation(HToupcam /* h */, int* /* Saturation */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_SerialNumber(HToupcam /* h */, char /* sn */[32])
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_Speed(HToupcam /* h */, unsigned short* /* pSpeed */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_Temperature(HToupcam /* h */, short* /* pTemperature */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_WhiteBalanceGain(HToupcam /* h */, int /* aGain */[3])
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_get_eSize(HToupcam /* h */, unsigned* /* pnResolutionIndex */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_AutoExpoEnable(HToupcam /* h */, int /* mode */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_BlackBalance(HToupcam /* h */, unsigned short /* aSub */[3])
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_Brightness(HToupcam /* h */, int /* Brightness */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_Contrast(HToupcam /* h */, int /* Contrast */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_ExpoAGain(HToupcam /* h */, unsigned short /* Gain */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_ExpoTime(HToupcam /* h */, unsigned /* Time */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_Gamma(HToupcam /* h */, int /* Gamma */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_HZ(HToupcam /* h */, int /* nHZ */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_Hue(HToupcam /* h */, int /* Hue */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_LevelRange(HToupcam /* h */, unsigned short /* aLow */[4], unsigned short /* aHigh */[4])
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_Mode(HToupcam /* h */, int /* bSkip */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_RealTime(HToupcam /* h */, int /* val */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_Roi(HToupcam /* h */, unsigned /* xOffset */, unsigned /* yOffset */,
                                     unsigned /* xWidth */, unsigned /* yHeight */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_Saturation(HToupcam /* h */, int /* Saturation */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_Speed(HToupcam /* h */, unsigned short /* nSpeed */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_Temperature(HToupcam /* h */, short /* nTemperature */)
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_WhiteBalanceGain(HToupcam /* h */, int /* aGain */[3])
{
    return S_OK;
}

TOUPCAM_API(HRESULT) Toupcam_put_eSize(HToupcam /* h */, unsigned /* nResolutionIndex */)
{
    return S_OK;
}
