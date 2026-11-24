#include "Scenes/SceneManager.h"

#include <utility>

void SceneManager::Push(std::unique_ptr<IScene> scene)
{
	m_pendingChanges.push_back({EChangeKind::Push, std::move(scene)});
}

void SceneManager::Pop()
{
	m_pendingChanges.push_back({EChangeKind::Pop, nullptr});
}

void SceneManager::ReplaceTop(std::unique_ptr<IScene> scene)
{
	Pop();
	Push(std::move(scene));
}

void SceneManager::ResetTo(std::unique_ptr<IScene> scene)
{
	Clear();
	Push(std::move(scene));
}

void SceneManager::Clear()
{
	m_pendingChanges.push_back({EChangeKind::Clear, nullptr});
}

void SceneManager::ApplyPendingChanges()
{
	// Moved out first: a scene's destructor or OnCovered may queue further changes.
	std::vector<PendingChange> changes = std::move(m_pendingChanges);
	m_pendingChanges.clear();
	for (PendingChange& change : changes)
	{
		switch (change.kind)
		{
		case EChangeKind::Push:
			if (!m_scenes.empty())
			{
				m_scenes.back()->OnCovered();
			}
			m_scenes.push_back(std::move(change.scene));
			break;
		case EChangeKind::Pop:
			if (!m_scenes.empty())
			{
				m_scenes.pop_back();
			}
			break;
		case EChangeKind::Clear:
			m_scenes.clear();
			break;
		}
	}
}

void SceneManager::HandleEvent(const sf::Event& event)
{
	if (!m_scenes.empty())
	{
		m_scenes.back()->HandleEvent(event);
	}
}

void SceneManager::Update(float deltaSeconds)
{
	if (!m_scenes.empty())
	{
		m_scenes.back()->Update(deltaSeconds);
	}
}

void SceneManager::Draw(sf::RenderTarget& target)
{
	if (m_scenes.empty())
	{
		return;
	}
	std::size_t firstVisible = m_scenes.size() - 1;
	while (firstVisible > 0 && m_scenes[firstVisible]->IsOverlay())
	{
		--firstVisible;
	}
	for (std::size_t index = firstVisible; index < m_scenes.size(); ++index)
	{
		m_scenes[index]->Draw(target);
	}
}

bool SceneManager::IsEmpty() const
{
	return m_scenes.empty() && m_pendingChanges.empty();
}
