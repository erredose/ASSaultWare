#pragma once

#include <cmath>

namespace SDK
{
	struct Vector2
	{
		float x = 0.0f;
		float y = 0.0f;

		constexpr Vector2() = default;
		constexpr Vector2(float x, float y) : x(x), y(y) {}

		constexpr Vector2 operator+(const Vector2& other) const
		{
			return { x + other.x, y + other.y };
		}

		constexpr Vector2 operator-(const Vector2& other) const
		{
			return { x - other.x, y - other.y };
		}

		constexpr Vector2 operator*(float scalar) const
		{
			return { x * scalar, y * scalar };
		}

		constexpr Vector2 operator/(float scalar) const
		{
			return { x / scalar, y / scalar };
		}

		constexpr Vector2& operator+=(const Vector2& other)
		{
			x += other.x;
			y += other.y;
			return *this;
		}

		constexpr Vector2& operator-=(const Vector2& other)
		{
			x -= other.x;
			y -= other.y;
			return *this;
		}

		constexpr Vector2& operator*=(float scalar)
		{
			x *= scalar;
			y *= scalar;
			return *this;
		}

		constexpr Vector2& operator/=(float scalar)
		{
			x /= scalar;
			y /= scalar;
			return *this;
		}

		constexpr float dot(const Vector2& other) const
		{
			return x * other.x + y * other.y;
		}

		constexpr float length_squared() const
		{
			return dot(*this);
		}

		constexpr Vector2& operator+=(float sum)
		{
			x += sum;
			y += sum;
			return *this;
		}

		constexpr Vector2 operator+(float sum)
		{
			return { this->x + sum, this->y + sum };
		}

		float length() const
		{
			return std::sqrt(length_squared());
		}

		Vector2 normalized() const
		{
			const float len = length();
			return len > 0.0f ? *this / len : Vector2{};
		}
	};

	struct Vector3
	{
		float x = 0.0f;
		float y = 0.0f;
		float z = 0.0f;

		constexpr Vector3() = default;
		constexpr Vector3(float x, float y, float z) : x(x), y(y), z(z) {}

		constexpr Vector3 operator+(const Vector3& other) const
		{
			return { x + other.x, y + other.y, z + other.z };
		}

		constexpr Vector3 operator-(const Vector3& other) const
		{
			return { x - other.x, y - other.y, z - other.z };
		}

		constexpr Vector3 operator-() const
		{
			return { -x, -y, -z };
		}

		constexpr Vector3 operator*(float scalar) const
		{
			return { x * scalar, y * scalar, z * scalar };
		}

		constexpr Vector3 operator/(float scalar) const
		{
			return { x / scalar, y / scalar, z / scalar };
		}

		constexpr Vector3& operator+=(const Vector3& other)
		{
			x += other.x;
			y += other.y;
			z += other.z;
			return *this;
		}

		constexpr Vector3& operator-=(const Vector3& other)
		{
			x -= other.x;
			y -= other.y;
			z -= other.z;
			return *this;
		}

		constexpr Vector3& operator*=(float scalar)
		{
			x *= scalar;
			y *= scalar;
			z *= scalar;
			return *this;
		}

		constexpr Vector3& operator/=(float scalar)
		{
			x /= scalar;
			y /= scalar;
			z /= scalar;
			return *this;
		}

		Vector3 ToAngle(const Vector3& other)
		{
			Vector3 d = *this - other;

			constexpr float PI = 3.14159;
			constexpr float radsToDegsMult = 180 / PI;

			float yaw = atan2(d.y, d.x) * radsToDegsMult - 90.f;
			float pitch = -atan2(d.z, sqrt((d.x * d.x) + (d.y * d.y))) * radsToDegsMult;

			return { yaw, pitch , 0 };
		}

		constexpr float dot(const Vector3& other) const
		{
			return x * other.x + y * other.y + z * other.z;
		}

		constexpr Vector3 cross(const Vector3& other) const
		{
			return {
				y * other.z - z * other.y,
				z * other.x - x * other.z,
				x * other.y - y * other.x
			};
		}

		constexpr float sqrDistance(const Vector3& other) const
		{
			const float dx = x - other.x;
			const float dy = y - other.y;
			const float dz = z - other.z;
			return dx * dx + dy * dy + dz * dz;
		}

		float distance(const Vector3& other) const
		{
			return std::sqrt(this->sqrDistance(other));
		}

		constexpr float length_squared() const
		{
			return dot(*this);
		}

		float length() const
		{
			return std::sqrt(length_squared());
		}

		Vector3 normalized() const
		{
			const float len = length();
			return len > 0.0f ? *this / len : Vector3{};
		}

		constexpr bool is_zero() const
		{
			return x == 0.0f && y == 0.0f && z == 0.0f;
		}
	};

	struct Vector4
	{
		float x, y, z, w;

		Vector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
		Vector4(const Vector2& v1, const Vector2& v2) : x(v1.x), y(v1.y), z(v2.x), w(v2.y) {}
	};

	struct Vector2Int
	{
		int x, y;

		Vector2Int(int x, int y) : x(x), y(y) {}
	};

	struct matrix_4x4
	{
		float contents[4][4];
	};
}