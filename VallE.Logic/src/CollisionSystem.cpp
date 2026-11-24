#include "CollisionSystem.h"

#include <algorithm>
#include <cmath>
#include <limits>

#include "PhysicsConfig.h"

namespace valle
{
	namespace
	{
		// A body resting exactly on a cell edge does not overlap that cell.
		constexpr float EdgeTolerance = 1e-4f;

		// Cell that contains a left or top edge.
		int GetFirstCell(float edge)
		{
			return static_cast<int>(std::floor(edge));
		}

		// Cell that contains a right or bottom edge.
		int GetLastCell(float edge)
		{
			return static_cast<int>(std::floor(edge - EdgeTolerance));
		}

		void RecordContact(const TileMap& tileMap, TileCell cell, TileCollisionResult& result)
		{
			if (tileMap.GetTile(cell) == ETileType::FlagPole)
			{
				result.touchedFlagPole = true;
			}
		}

		bool IsColumnBlocked(const TileMap& tileMap, int column, const PhysicsBody& body, TileCollisionResult& result)
		{
			bool isBlocked = false;
			for (int row = GetFirstCell(body.y); row <= GetLastCell(body.GetBottom()); ++row)
			{
				if (tileMap.IsSolid({column, row}))
				{
					RecordContact(tileMap, {column, row}, result);
					isBlocked = true;
				}
			}
			return isBlocked;
		}

		bool IsRectangleFree(const TileMap& tileMap, float left, float top, float right, float bottom)
		{
			for (int row = GetFirstCell(top); row <= GetLastCell(bottom); ++row)
			{
				for (int column = GetFirstCell(left); column <= GetLastCell(right); ++column)
				{
					if (tileMap.IsSolid({column, row}))
					{
						return false;
					}
				}
			}
			return true;
		}
	} // namespace

	TileCollisionResult CollisionSystem::MoveAndCollide(PhysicsBody& body, float duration, const TileMap& tileMap)
	{
		TileCollisionResult result;
		MoveHorizontally(body, body.velocityX * duration, tileMap, result);
		MoveVertically(body, body.velocityY * duration, tileMap, result);
		return result;
	}

	bool CollisionSystem::IsAreaFree(const PhysicsBody& body, const TileMap& tileMap)
	{
		return IsRectangleFree(tileMap, body.x, body.y, body.GetRight(), body.GetBottom());
	}

	void CollisionSystem::MoveHorizontally(PhysicsBody& body, float distance, const TileMap& tileMap,
	                                       TileCollisionResult& result)
	{
		body.x += distance;
		if (distance > 0.f)
		{
			const int column = GetLastCell(body.GetRight());
			if (IsColumnBlocked(tileMap, column, body, result))
			{
				body.x = static_cast<float>(column) - body.width;
				body.velocityX = 0.f;
				result.hitWall = true;
			}
		}
		else if (distance < 0.f)
		{
			const int column = GetFirstCell(body.x);
			if (IsColumnBlocked(tileMap, column, body, result))
			{
				body.x = static_cast<float>(column + 1);
				body.velocityX = 0.f;
				result.hitWall = true;
			}
		}

		const float levelWidth = static_cast<float>(tileMap.GetWidth());
		if (body.x < 0.f || body.GetRight() > levelWidth)
		{
			body.x = body.x < 0.f ? 0.f : levelWidth - body.width;
			body.velocityX = 0.f;
		}
	}

	void CollisionSystem::MoveVertically(PhysicsBody& body, float distance, const TileMap& tileMap,
	                                     TileCollisionResult& result)
	{
		body.y += distance;
		body.isGrounded = false;
		const int firstColumn = GetFirstCell(body.x);
		const int lastColumn = GetLastCell(body.GetRight());

		if (distance > 0.f)
		{
			const int row = GetLastCell(body.GetBottom());
			for (int column = firstColumn; column <= lastColumn; ++column)
			{
				if (tileMap.IsSolid({column, row}))
				{
					RecordContact(tileMap, {column, row}, result);
					result.landed = true;
				}
			}
			if (result.landed)
			{
				body.y = static_cast<float>(row) - body.height;
				body.velocityY = 0.f;
				body.isGrounded = true;
			}
			return;
		}

		if (distance < 0.f)
		{
			const int row = GetFirstCell(body.y);
			int blockedLeft = std::numeric_limits<int>::max();
			int blockedRight = std::numeric_limits<int>::min();
			for (int column = firstColumn; column <= lastColumn; ++column)
			{
				if (tileMap.IsSolid({column, row}))
				{
					blockedLeft = std::min(blockedLeft, column);
					blockedRight = std::max(blockedRight, column);
				}
			}
			if (blockedLeft > blockedRight || TryCornerCorrection(body, blockedLeft, blockedRight, tileMap))
			{
				return;
			}

			// One block per bump: the blocked cell closest to the centre of the head.
			int bumpedColumn = blockedLeft;
			float bumpedDistance = std::numeric_limits<float>::max();
			for (int column = blockedLeft; column <= blockedRight; ++column)
			{
				if (!tileMap.IsSolid({column, row}))
				{
					continue;
				}
				RecordContact(tileMap, {column, row}, result);
				const float distanceToCenter = std::abs(static_cast<float>(column) + 0.5f - body.GetCenterX());
				if (distanceToCenter < bumpedDistance)
				{
					bumpedColumn = column;
					bumpedDistance = distanceToCenter;
				}
			}
			result.bumpedCell = TileCell{bumpedColumn, row};
			body.y = static_cast<float>(row + 1);
			body.velocityY = 0.f;
			result.hitCeiling = true;
		}
	}

	bool CollisionSystem::TryCornerCorrection(PhysicsBody& body, int blockedColumnLeft, int blockedColumnRight,
	                                          const TileMap& tileMap)
	{
		// Shift right when the blocked cells end just after the left edge of the body,
		// shift left when they start just before its right edge.
		const float shiftRight = static_cast<float>(blockedColumnRight + 1) - body.x;
		const float shiftLeft = body.GetRight() - static_cast<float>(blockedColumnLeft);
		const float shift = shiftRight <= shiftLeft ? shiftRight : -shiftLeft;
		if (std::abs(shift) > PhysicsConfig::CornerCorrection)
		{
			return false;
		}

		const float newX = body.x + shift;
		if (newX < 0.f || newX + body.width > static_cast<float>(tileMap.GetWidth()) ||
		    !IsRectangleFree(tileMap, newX, body.y, newX + body.width, body.GetBottom()))
		{
			return false;
		}
		body.x = newX;
		return true;
	}
} // namespace valle
