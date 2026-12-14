#pragma once

#include "primitive_types.h"

#if defined(_WIN64)
#include <DirectXMath.h>
#endif


namespace ds::math {
constexpr f32 pi      = 3.1415926535897932384626433832795f;
constexpr f32 half_pi = pi / 2;
constexpr f32 tau     = 2.f * pi;
constexpr f32 two_pi  = 2.f * pi;
constexpr f32 epsilon = 1e-5f;

#if defined(_WIN64)
// #include <DirectXMath.h>
using v2    = DirectX::XMFLOAT2;
using v2a   = DirectX::XMFLOAT2A;
using v3    = DirectX::XMFLOAT3;
using v3a   = DirectX::XMFLOAT3A;
using v4    = DirectX::XMFLOAT4;
using v4a   = DirectX::XMFLOAT4A;

using v2u   = DirectX::XMUINT2;
using v3u   = DirectX::XMUINT3;
using v4u   = DirectX::XMUINT4;

using v2s   = DirectX::XMINT2;
using v3s   = DirectX::XMINT3;
using v4s   = DirectX::XMINT4;

using m3x3  = DirectX::XMFLOAT3X3; // NOTE: DirectXMath doesn't have aligned 3x3 matrices
using m4x4  = DirectX::XMFLOAT4X4;
using m4x4a = DirectX::XMFLOAT4X4A;

#endif
} // namespace ds::math