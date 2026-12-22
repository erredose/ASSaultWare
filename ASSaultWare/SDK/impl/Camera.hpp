#pragma once
#pragma once
#include "types.hpp"
#include "WindowUtils.hpp"

namespace SDK
{
	namespace Camera
	{
		namespace Internal
		{
			inline bool WorldToScreenInternal(
				const Vector3& world,
				Vector2& screen,
				const matrix_4x4* m,
				const Vector2Int* screenSize)
			{
				float clipX =
					world.x * m->contents[0][0] +
					world.y * m->contents[1][0] +
					world.z * m->contents[2][0] +
					m->contents[3][0];

				float clipY =
					world.x * m->contents[0][1] +
					world.y * m->contents[1][1] +
					world.z * m->contents[2][1] +
					m->contents[3][1];

				float clipW =
					world.x * m->contents[0][3] +
					world.y * m->contents[1][3] +
					world.z * m->contents[2][3] +
					m->contents[3][3];

				// Behind the camera
				if (clipW <= 0.0001f)
					return false;

				float ndcX = clipX / clipW;
				float ndcY = clipY / clipW;

				screen.x = (ndcX + 1.0f) * 0.5f * screenSize->x;
				screen.y = (1.0f - ndcY) * 0.5f * screenSize->y;

				return true;
			}
		}

		bool WorldToScreen(const Vector3& pos, Vector2& outScreenPos);
	}
}
