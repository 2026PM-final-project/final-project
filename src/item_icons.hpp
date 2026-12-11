#pragma once
#include <array>
#include <vector>

namespace bomber {
// [01] Shared embedded icon data and cached lighting preparation.
constexpr int ItemIconSize=64;
using IconPixels=std::vector<unsigned char>;
using ItemIconImages=std::array<IconPixels,3>;

// Fire, Bomb and Speed PNGs are embedded so launching from another folder works.
bool loadItemIconImages(ItemIconImages& images);
IconPixels shadeItemIcon(const IconPixels& source);
} // namespace bomber
