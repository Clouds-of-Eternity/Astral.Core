#pragma once
#include "math.h"
#include "Maths/Vec2.hpp"
#include "Linxc.h"

#define PI 3.1415927f
#define DOUBLEPI 3.14159265358979323846
constexpr float Degree2Radian = 3.1415927f / 180.0f;
constexpr float Radian2Degree = 180.0f / 3.1415927f;

#define AC_LERP(A, B, amount) A + (B - A) * amount
#define AC_FloatMin -3.40282347E+38f
#define AC_FloatMax 3.40282347E+38f
#define AC_U64Min 0
#define AC_U64Max 18446744073709551615llu
#define AC_U32Min 0
#define AC_U32Max 4294967295
#define AC_U16Min 0
#define AC_U16Max 65535
#define AC_U8Min 0
#define AC_U8Max 255
#define AC_I64Min -9223372036854775808ll
#define AC_I64Max 9223372036854775807ll
#define AC_I32Min -2147483648
#define AC_I32Max 2147483647
#define AC_I16Min -32768
#define AC_I16Max 32767
#define AC_I8Min -128
#define AC_I8Max 127

#define AC_MAX(a, b) ((a > b) ? a : b)
#define AC_MIN(a, b) ((a < b) ? a : b)

namespace Maths
{
	template<typename T>
	inline T Max(T A, T B)
	{
		return A > B ? A : B;
	}
	template<typename T>
	inline T Min(T A, T B)
	{
		return A < B ? A : B;
	}
	inline constexpr u64 rotl64(u64 value, u64 amount)
	{
		const u64 modulod = amount % 64;
		return (value << modulod) | (value >> (64 - modulod));
	}
	inline constexpr u32 rotl32(u32 value, u32 amount)
	{
		const u32 modulod = amount % 32;
		return (value << modulod) | (value >> (32 - modulod));
	}
	inline constexpr u64 rotr64(u64 value, u64 amount)
	{
		const u64 modulod = amount % 64;
		return (value >> modulod) | (value << (64 - modulod));
	}
	inline constexpr u32 rotr32(u32 value, u32 amount)
	{
		const u32 modulod = amount % 32;
		return (value >> modulod) | (value << (32 - modulod));
	}
	inline float LengthdirX(float len, float dirInRadians)
	{
		return cosf(dirInRadians) * len;
	}
	inline float LengthdirY(float len, float dirInRadians)
	{
		return sinf(dirInRadians) * len;
	}
	inline Vec2 Lengthdir(float len, float dirInRadians)
	{
		return Vec2(cosf(dirInRadians) * len, sinf(dirInRadians) * len);
	}
	inline float DirectionTowards(Vec2 A, Vec2 B)
	{
		return atan2f(B.Y - A.Y, B.X - A.X);
	}
	inline float DirectionTowards(float AX, float AY, float BX, float BY)
	{
		return atan2f(BY - AY, BX - AX);
	}
	inline constexpr i32 Sign(i32 value)
	{
		return (0 < value) - (value < 0);
	}
	inline constexpr i32 Sign(float value)
	{
		return (0.0f < value) - (value < 0.0f);
	}
	inline float QuadraticStep(float A, float B, float amount)
	{
		float equation = Sign(B - A) * amount * amount + (B < A ? 1.0f : 0.0f);
		return A + (B - A) * equation;
	}
	inline constexpr float BarycentricCoords(float A, float B, float C, float amount1, float amount2)
	{
		return A + (B - A) * amount1 + (C - A) * amount2;
	}
	inline constexpr float Clamp(float min, float max, float value)
	{
		if (value < min)
		{
			return min;
		}
		else if (value > max)
		{
			return max;
		}
		return value;
	}
	inline constexpr i32 Clamp(i32 min, i32 max, i32 value)
	{
		if (value < min)
		{
			return min;
		}
		else if (value > max)
		{
			return max;
		}
		return value;
	}
	inline float Distance(float A, float B)
	{
		return fabsf(B - A);
	}
	inline constexpr float Hermite(float v1, float t1, float v2, float t2, float amount)
	{
		if (amount == 0.0f)
		{
			return (float)v1;
		}
		else if (amount == 1.0f)
		{
			return (float)v2;
		}
		else
		{
			const double amtCubed = amount * amount * amount;
			const double amtSquared = amount * amount;
			return (float)((2 * v1 - 2 * v2 + t2 + t1) * amtCubed +
				(3 * v2 - 3 * v1 - 2 * t1 - t2) * amtSquared +
				t1 * amount +
				v1);
		}
	}
	inline float ModuloFloat(float A, float B)
	{
		i32 n = (i32)floor(A / B);
		return A - (n * B);
	}
	inline float WrapAngle(float angle)
	{
		if ((angle > -PI) && (angle <= PI))
			return angle;
		angle = ModuloFloat(angle, PI * 2.0f);
		if (angle <= -PI)
			return angle + PI * 2.0f;
		if (angle > PI)
			return angle - PI * 2.0f;
		return angle;
	}
	inline constexpr float LerpFloat(float current, float designated, float amt)
	{
		return current + (designated - current) * amt;
	}
	inline float LerpAngle(float current, float designated, float amt)
	{
		if (designated < current)
		{
			if (designated + (180.0f * Degree2Radian) < current)
			{
				float distance = (2 * PI) - fabsf(designated - current);
				return WrapAngle(current + (amt * distance));
			}
			else
			{
				float distance = current - designated;
				return WrapAngle(current - (distance * amt));
			}
		}
		else if (current < designated)
		{
			if (designated - (180.0f * Degree2Radian) > current)
			{
				float distance = (2 * PI) - fabsf(designated - current);
				return WrapAngle(current - (amt * distance));
			}
			else
			{
				float distance = designated - current;
				return WrapAngle(current + (distance * amt));
			}
		}
		else return current;
	}
	inline constexpr float Approach(float value, float toApproach, float amount)
	{
		return value + (toApproach - value) * amount;
	}
	inline float ApproachAngle(float curAngle, float targetAngle, float maxChange)
	{
		curAngle = WrapAngle(curAngle);
		targetAngle = WrapAngle(targetAngle);
		if (curAngle < targetAngle)
		{
			if (targetAngle - curAngle > PI)
			{
				curAngle += PI * 2.0f;
			}
		}
		else if (curAngle - targetAngle > PI)
		{
			curAngle -= PI * 2.0f;
		}
		curAngle += Clamp(targetAngle - curAngle, -maxChange, maxChange);
		return WrapAngle(curAngle);
	}
	inline Vec2 RotateAbout(Vec2 thisPoint, Vec2 pivot, float s, float c)
	{
		if (thisPoint == pivot)
		{
			return thisPoint;
		}

		thisPoint -= pivot;
		float num = thisPoint.X * c - thisPoint.Y * s;
		float num2 = thisPoint.X * s + thisPoint.Y * c;
		thisPoint = Vec2(num + pivot.X, num2 + pivot.Y);
		return thisPoint;
	}
	inline Vec2 RotateAbout(Vec2 thisPoint, Vec2 pivot, float angle)
	{
		if (thisPoint == pivot)
		{
			return thisPoint;
		}

		float s = sinf(angle);
		float c = cosf(angle);
		return RotateAbout(thisPoint, pivot, s, c);
	}
	inline Vec2 TripleProduct(Vec2 A, Vec2 B, Vec2 C)
	{
		float num = A.X * B.Y - A.Y * B.X;
		return Vec2((0.0f - C.Y) * num, C.X * num);
	}

	inline bool CharIsHex(char charValue)
	{
		return (charValue >= '0' && charValue <= '9') || (charValue >= 'A' && charValue <= 'F') || (charValue >= 'a' && charValue <= 'f');
	}
	inline constexpr u8 CharHexToByte(char charAt)
	{
		if (charAt >= '0' && charAt <= '9')
		{
			return charAt - '0';
		}
		else
		{
			if (charAt >= 'A' && charAt <= 'F')
			{
				return charAt - 'A' + 10;
			}
			else if (charAt >= 'a' && charAt <= 'f')
			{
				return charAt - 'a' + 10;
			}
		}
		return 0;
	}
	inline constexpr u8 HexToByte(text hex)
	{
		return (u8)(CharHexToByte(hex[1]) + CharHexToByte(hex[0]) * 16);
	}
	inline constexpr u64 HexToU64(text hex, u32 length)
	{
		u64 result = 0;
		u64 inverse = 0;
		for (i32 i = length - 1; i >= 0; i--)
		{
			if (hex[i] == '\0')
			{
				continue;
			}
			u64 nibble = CharHexToByte(hex[i]);
			
			u64 power16 = 1;
			for (u32 j = 0; j < inverse; j++)
			{
				power16 *= 16;
			}
			result += nibble * power16;
			inverse++;
		}
		return result;
	}
	inline constexpr float Flip(float value, float about)
	{
		return ((value - about) * -1.0f) + about;
	}
	inline constexpr i32 Flip(i32 value, i32 about)
	{
		return ((value - about) * -1) + about;
	}
}