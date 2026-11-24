#include "Assets/AssetManager.h"

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <stdexcept>
#include <utility>
#include <vector>

namespace
{
	constexpr const char* MenuFontPath = "fonts/menu.ttf";
	// shortcut: no font is shipped yet (decision D1: a CC0 pack); the Windows font keeps the menus readable.
	const std::filesystem::path SystemFallbackFont = "C:/Windows/Fonts/arial.ttf";

	std::filesystem::path GetExecutableDirectory()
	{
		std::vector<wchar_t> buffer(MAX_PATH);
		while (true)
		{
			const DWORD length = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
			if (length == 0)
			{
				return std::filesystem::current_path();
			}
			if (length < buffer.size())
			{
				return std::filesystem::path(std::wstring(buffer.data(), length)).parent_path();
			}
			buffer.resize(buffer.size() * 2);
		}
	}

	std::filesystem::path FindAssetsRoot()
	{
		const std::filesystem::path besideExecutable = GetExecutableDirectory() / "assets";
		return std::filesystem::is_directory(besideExecutable) ? besideExecutable
		                                                       : std::filesystem::current_path() / "assets";
	}
} // namespace

AssetManager::AssetManager() : AssetManager(FindAssetsRoot()) {}

AssetManager::AssetManager(std::filesystem::path assetsRoot) : m_root(std::move(assetsRoot)) {}

std::filesystem::path AssetManager::Resolve(const std::string& relativePath) const
{
	return m_root / relativePath;
}

const sf::Font& AssetManager::GetFont(const std::string& relativePath)
{
	return LoadFontOnce(relativePath, Resolve(relativePath));
}

const sf::Font& AssetManager::GetMenuFont()
{
	const std::filesystem::path shippedFont = Resolve(MenuFontPath);
	return LoadFontOnce(MenuFontPath, std::filesystem::exists(shippedFont) ? shippedFont : SystemFallbackFont);
}

const sf::Font& AssetManager::LoadFontOnce(const std::string& cacheKey, const std::filesystem::path& file)
{
	if (const auto cached = m_fonts.find(cacheKey); cached != m_fonts.end())
	{
		return *cached->second;
	}
	auto font = std::make_unique<sf::Font>();
	if (!font->openFromFile(file))
	{
		throw std::runtime_error("Missing font: " + file.string());
	}
	return *m_fonts.emplace(cacheKey, std::move(font)).first->second;
}
