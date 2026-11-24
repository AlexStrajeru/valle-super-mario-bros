#pragma once

#include <optional>
#include <string>

#include "Scenes/MenuPageScene.h"

// Profile management (UC-01): one row per profile, then New Profile and Back. Enter makes a profile active,
// Delete pressed twice removes it (the last profile cannot be removed), New Profile asks for a name typed on
// the keyboard. Every change is saved at once.
class ProfilesScene : public MenuPageScene
{
public:
	explicit ProfilesScene(SceneContext& sceneContext);

	void Update(float deltaSeconds) override;

private:
	void OnRowActivated(std::size_t index) override;
	// Typing a name, and Delete on a profile row.
	bool HandlePageEvent(const sf::Event& event) override;

	bool HandleNameInput(const sf::Event& event);
	void CreateProfile();
	void RequestDelete(std::size_t index);
	void SaveProfiles(const std::string& status);
	void RebuildRows();
	void ShowSelectedProfile();
	std::size_t GetNewProfileRow() const;

	// Set while a new profile's name is being typed.
	std::optional<std::string> m_typedName;
	// A first Delete press arms the deletion; the second one on the same row confirms it.
	std::optional<std::size_t> m_pendingDeleteIndex;
	std::size_t m_shownSelection = 0;
};
