/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "MoveSplineFlag.h"
#include "Define.h"
#include "SmartEnum.h"
#include <stdexcept>

namespace Trinity::Impl::EnumUtilsImpl
{

/*************************************************************************************\
|* data for enum 'Movement::MoveSplineFlagEnum' in 'MoveSplineFlag.h' auto-generated *|
\*************************************************************************************/
template <>
TC_API_EXPORT EnumText EnumUtils<Movement::MoveSplineFlagEnum>::ToString(Movement::MoveSplineFlagEnum value)
{
    switch (value)
    {
        case Movement::MoveSplineFlagEnum::None: return { "None", "None", "" };
        case Movement::MoveSplineFlagEnum::Unknown_0x1: return { "Unknown_0x1", "Unknown_0x1", "NOT VERIFIED" };
        case Movement::MoveSplineFlagEnum::Unknown_0x2: return { "Unknown_0x2", "Unknown_0x2", "NOT VERIFIED" };
        case Movement::MoveSplineFlagEnum::Unknown_0x4: return { "Unknown_0x4", "Unknown_0x4", "NOT VERIFIED" };
        case Movement::MoveSplineFlagEnum::JumpOrientationFixed: return { "JumpOrientationFixed", "JumpOrientationFixed", "Model orientation fixed (jump animation)" };
        case Movement::MoveSplineFlagEnum::FallingSlow: return { "FallingSlow", "FallingSlow", "" };
        case Movement::MoveSplineFlagEnum::Done: return { "Done", "Done", "" };
        case Movement::MoveSplineFlagEnum::Falling: return { "Falling", "Falling", "Affects elevation computation, can't be combined with Parabolic flag" };
        case Movement::MoveSplineFlagEnum::No_Spline: return { "No_Spline", "No_Spline", "" };
        case Movement::MoveSplineFlagEnum::Unknown_0x100: return { "Unknown_0x100", "Unknown_0x100", "NOT VERIFIED" };
        case Movement::MoveSplineFlagEnum::Flying: return { "Flying", "Flying", "Smooth movement(Catmullrom interpolation mode), flying animation" };
        case Movement::MoveSplineFlagEnum::OrientationFixed: return { "OrientationFixed", "OrientationFixed", "Model orientation fixed (knockback animation)" };
        case Movement::MoveSplineFlagEnum::Catmullrom: return { "Catmullrom", "Catmullrom", "Used Catmullrom interpolation mode" };
        case Movement::MoveSplineFlagEnum::Cyclic: return { "Cyclic", "Cyclic", "Movement by cycled spline" };
        case Movement::MoveSplineFlagEnum::Enter_Cycle: return { "Enter_Cycle", "Enter_Cycle", "Everytimes appears with cyclic flag in monster move packet, erases first spline vertex after first cycle done" };
        case Movement::MoveSplineFlagEnum::Turning: return { "Turning", "Turning", "Turns in place" };
        case Movement::MoveSplineFlagEnum::TransportEnter: return { "TransportEnter", "TransportEnter", "" };
        case Movement::MoveSplineFlagEnum::TransportExit: return { "TransportExit", "TransportExit", "" };
        case Movement::MoveSplineFlagEnum::Unknown_0x20000: return { "Unknown_0x20000", "Unknown_0x20000", "NOT VERIFIED" };
        case Movement::MoveSplineFlagEnum::Unknown_0x40000: return { "Unknown_0x40000", "Unknown_0x40000", "NOT VERIFIED" };
        case Movement::MoveSplineFlagEnum::Backward: return { "Backward", "Backward", "" };
        case Movement::MoveSplineFlagEnum::SmoothGroundPath: return { "SmoothGroundPath", "SmoothGroundPath", "" };
        case Movement::MoveSplineFlagEnum::CanSwim: return { "CanSwim", "CanSwim", "" };
        case Movement::MoveSplineFlagEnum::UncompressedPath: return { "UncompressedPath", "UncompressedPath", "" };
        case Movement::MoveSplineFlagEnum::Unknown_0x800000: return { "Unknown_0x800000", "Unknown_0x800000", "NOT VERIFIED" };
        case Movement::MoveSplineFlagEnum::FastSteering: return { "FastSteering", "FastSteering", "Predicts spline only 500ms into the future for smoothing instead of 1s (making turns sharper) and turns off clientside obstacle detection" };
        case Movement::MoveSplineFlagEnum::Animation: return { "Animation", "Animation", "Plays animation after some time passed" };
        case Movement::MoveSplineFlagEnum::Parabolic: return { "Parabolic", "Parabolic", "Affects elevation computation, can't be combined with Falling flag" };
        case Movement::MoveSplineFlagEnum::FadeObject: return { "FadeObject", "FadeObject", "" };
        case Movement::MoveSplineFlagEnum::Steering: return { "Steering", "Steering", "" };
        case Movement::MoveSplineFlagEnum::UnlimitedSpeed: return { "UnlimitedSpeed", "UnlimitedSpeed", "" };
        case Movement::MoveSplineFlagEnum::Unknown_0x40000000: return { "Unknown_0x40000000", "Unknown_0x40000000", "NOT VERIFIED" };
        case Movement::MoveSplineFlagEnum::Unknown_0x80000000: return { "Unknown_0x80000000", "Unknown_0x80000000", "NOT VERIFIED" };
        default: throw std::out_of_range("value");
    }
}

template <>
TC_API_EXPORT size_t EnumUtils<Movement::MoveSplineFlagEnum>::Count() { return 33; }

template <>
TC_API_EXPORT Movement::MoveSplineFlagEnum EnumUtils<Movement::MoveSplineFlagEnum>::FromIndex(size_t index)
{
    switch (index)
    {
        case 0: return Movement::MoveSplineFlagEnum::None;
        case 1: return Movement::MoveSplineFlagEnum::Unknown_0x1;
        case 2: return Movement::MoveSplineFlagEnum::Unknown_0x2;
        case 3: return Movement::MoveSplineFlagEnum::Unknown_0x4;
        case 4: return Movement::MoveSplineFlagEnum::JumpOrientationFixed;
        case 5: return Movement::MoveSplineFlagEnum::FallingSlow;
        case 6: return Movement::MoveSplineFlagEnum::Done;
        case 7: return Movement::MoveSplineFlagEnum::Falling;
        case 8: return Movement::MoveSplineFlagEnum::No_Spline;
        case 9: return Movement::MoveSplineFlagEnum::Unknown_0x100;
        case 10: return Movement::MoveSplineFlagEnum::Flying;
        case 11: return Movement::MoveSplineFlagEnum::OrientationFixed;
        case 12: return Movement::MoveSplineFlagEnum::Catmullrom;
        case 13: return Movement::MoveSplineFlagEnum::Cyclic;
        case 14: return Movement::MoveSplineFlagEnum::Enter_Cycle;
        case 15: return Movement::MoveSplineFlagEnum::Turning;
        case 16: return Movement::MoveSplineFlagEnum::TransportEnter;
        case 17: return Movement::MoveSplineFlagEnum::TransportExit;
        case 18: return Movement::MoveSplineFlagEnum::Unknown_0x20000;
        case 19: return Movement::MoveSplineFlagEnum::Unknown_0x40000;
        case 20: return Movement::MoveSplineFlagEnum::Backward;
        case 21: return Movement::MoveSplineFlagEnum::SmoothGroundPath;
        case 22: return Movement::MoveSplineFlagEnum::CanSwim;
        case 23: return Movement::MoveSplineFlagEnum::UncompressedPath;
        case 24: return Movement::MoveSplineFlagEnum::Unknown_0x800000;
        case 25: return Movement::MoveSplineFlagEnum::FastSteering;
        case 26: return Movement::MoveSplineFlagEnum::Animation;
        case 27: return Movement::MoveSplineFlagEnum::Parabolic;
        case 28: return Movement::MoveSplineFlagEnum::FadeObject;
        case 29: return Movement::MoveSplineFlagEnum::Steering;
        case 30: return Movement::MoveSplineFlagEnum::UnlimitedSpeed;
        case 31: return Movement::MoveSplineFlagEnum::Unknown_0x40000000;
        case 32: return Movement::MoveSplineFlagEnum::Unknown_0x80000000;
        default: throw std::out_of_range("index");
    }
}

template <>
TC_API_EXPORT size_t EnumUtils<Movement::MoveSplineFlagEnum>::ToIndex(Movement::MoveSplineFlagEnum value)
{
    switch (value)
    {
        case Movement::MoveSplineFlagEnum::None: return 0;
        case Movement::MoveSplineFlagEnum::Unknown_0x1: return 1;
        case Movement::MoveSplineFlagEnum::Unknown_0x2: return 2;
        case Movement::MoveSplineFlagEnum::Unknown_0x4: return 3;
        case Movement::MoveSplineFlagEnum::JumpOrientationFixed: return 4;
        case Movement::MoveSplineFlagEnum::FallingSlow: return 5;
        case Movement::MoveSplineFlagEnum::Done: return 6;
        case Movement::MoveSplineFlagEnum::Falling: return 7;
        case Movement::MoveSplineFlagEnum::No_Spline: return 8;
        case Movement::MoveSplineFlagEnum::Unknown_0x100: return 9;
        case Movement::MoveSplineFlagEnum::Flying: return 10;
        case Movement::MoveSplineFlagEnum::OrientationFixed: return 11;
        case Movement::MoveSplineFlagEnum::Catmullrom: return 12;
        case Movement::MoveSplineFlagEnum::Cyclic: return 13;
        case Movement::MoveSplineFlagEnum::Enter_Cycle: return 14;
        case Movement::MoveSplineFlagEnum::Turning: return 15;
        case Movement::MoveSplineFlagEnum::TransportEnter: return 16;
        case Movement::MoveSplineFlagEnum::TransportExit: return 17;
        case Movement::MoveSplineFlagEnum::Unknown_0x20000: return 18;
        case Movement::MoveSplineFlagEnum::Unknown_0x40000: return 19;
        case Movement::MoveSplineFlagEnum::Backward: return 20;
        case Movement::MoveSplineFlagEnum::SmoothGroundPath: return 21;
        case Movement::MoveSplineFlagEnum::CanSwim: return 22;
        case Movement::MoveSplineFlagEnum::UncompressedPath: return 23;
        case Movement::MoveSplineFlagEnum::Unknown_0x800000: return 24;
        case Movement::MoveSplineFlagEnum::FastSteering: return 25;
        case Movement::MoveSplineFlagEnum::Animation: return 26;
        case Movement::MoveSplineFlagEnum::Parabolic: return 27;
        case Movement::MoveSplineFlagEnum::FadeObject: return 28;
        case Movement::MoveSplineFlagEnum::Steering: return 29;
        case Movement::MoveSplineFlagEnum::UnlimitedSpeed: return 30;
        case Movement::MoveSplineFlagEnum::Unknown_0x40000000: return 31;
        case Movement::MoveSplineFlagEnum::Unknown_0x80000000: return 32;
        default: throw std::out_of_range("value");
    }
}
}
