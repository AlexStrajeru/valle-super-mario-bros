#include "Block.h"

#include "Points.h"

namespace valle
{
	Block::Block(int id, EEntityType type, TileCell cell, std::optional<EEntityType> contents)
	    : Entity(id, type, MakeBodyInCell(cell, 1.f, 1.f)), m_cell(cell), m_contents(contents)
	{
	}

	TileCell Block::GetCell() const
	{
		return m_cell;
	}

	std::optional<EEntityType> Block::GetContents() const
	{
		return m_contents;
	}

	void Block::OnBumped(EPlayerForm bumperForm, IGameContext& context)
	{
		if (GetState() == EEntityState::Used)
		{
			return;
		}
		const TileCell cellAbove{m_cell.column, m_cell.row - 1};
		if (GetType() == EEntityType::BrickBlock)
		{
			if (bumperForm != EPlayerForm::Small)
			{
				context.ReportPointsAwarded(Points::BrokenBrick, GetX(), GetY());
				MarkForRemoval();
			}
			return;
		}

		if (m_contents == EEntityType::Coin)
		{
			context.ReportCoinCollected(static_cast<float>(cellAbove.column), static_cast<float>(cellAbove.row));
		}
		else if (m_contents)
		{
			// shortcut: the item appears on top of the block at once; rising out of it is a UI effect for later.
			context.SpawnEntity(*m_contents, cellAbove);
		}
		SetState(EEntityState::Used);
	}
} // namespace valle
