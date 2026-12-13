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

#pragma once

#include <utility>
#include <vector>

// Test double for the ToupTek SDK. It keeps the TEC on/off option and records
// every put_Option call, so tests can assert on what reached the camera.
namespace FakeToupcam
{
struct State
{
    int tec { 0 };                       // TOUPCAM_OPTION_TEC as the camera holds it
    bool failTecRead { false };          // every get_Option(TOUPCAM_OPTION_TEC) returns E_FAIL
    int failTecReadNumber { 0 };         // only the Nth get_Option(TOUPCAM_OPTION_TEC) fails (1-based)
    int tecReads { 0 };                  // number of get_Option(TOUPCAM_OPTION_TEC) calls
    bool failTecWrite { false };         // put_Option(TOUPCAM_OPTION_TEC) returns E_FAIL
    bool ignoreTecWrite { false };       // put_Option(TOUPCAM_OPTION_TEC) succeeds but the TEC does not change
    std::vector<std::pair<unsigned, int>> writes; // every put_Option(option, value)
};

State &state();
void reset();
}
