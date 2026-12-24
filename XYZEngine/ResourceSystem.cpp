#include "pch.h"
#include "ResourceSystem.h"
#include "Logger.h"
#include <stdexcept>

namespace XYZEngine
{
	ResourceSystem *ResourceSystem::Instance()
	{
		static ResourceSystem resourceSystem;
		return &resourceSystem;
	}

	void ResourceSystem::LoadTexture(const std::string &name, std::string sourcePath, bool isSmooth)
	{
		if (textures.find(name) != textures.end())
		{
			return;
		}

		auto texture = std::make_unique<sf::Texture>();
		if (!texture->loadFromFile(sourcePath))
		{
			throw std::runtime_error("Could not load texture: " + sourcePath);
		}

		texture->setSmooth(isSmooth);
		textures.emplace(name, std::move(texture));
		Logger::Instance()->Info("Loaded texture: " + sourcePath);
	}

	void ResourceSystem::CreateFallbackTexture(const std::string &name, sf::Color color)
	{
		sf::Image image;
		image.create(16, 16, color);
		auto texture = std::make_unique<sf::Texture>();
		if (!texture->loadFromImage(image))
		{
			throw std::runtime_error("Could not create fallback texture: " + name);
		}

		textures.emplace(name, std::move(texture));
		Logger::Instance()->Info("Created fallback texture: " + name);
	}

	const sf::Texture *ResourceSystem::GetTextureShared(const std::string &name) const
	{
		auto texture = textures.find(name);
		return texture == textures.end() ? nullptr : texture->second.get();
	}

	sf::Texture *ResourceSystem::GetTextureCopy(const std::string &name) const
	{
		const auto texture = GetTextureShared(name);
		return texture == nullptr ? nullptr : new sf::Texture(*texture);
	}

	void ResourceSystem::DeleteSharedTexture(const std::string &name)
	{
		textures.erase(name);
	}

	void ResourceSystem::LoadTextureMap(const std::string &name, std::string sourcePath, sf::Vector2u elementPixelSize,
	                                    int totalElements, bool isSmooth)
	{
		if (textureMaps.find(name) != textureMaps.end())
		{
			return;
		}

		if (elementPixelSize.x == 0 || elementPixelSize.y == 0 || totalElements <= 0)
		{
			throw std::invalid_argument("Invalid texture map size: " + name);
		}

		sf::Image image;
		if (!image.loadFromFile(sourcePath))
		{
			throw std::runtime_error("Could not load texture map: " + sourcePath);
		}

		const auto size = image.getSize();
		const unsigned int columns = size.x / elementPixelSize.x;
		const unsigned int rows = size.y / elementPixelSize.y;
		if (columns == 0 || rows == 0 ||
		    static_cast<unsigned long long>(columns) * rows < static_cast<unsigned int>(totalElements))
		{
			throw std::runtime_error("Not enough tiles in texture map: " + sourcePath);
		}

		std::vector<std::unique_ptr<sf::Texture>> elements;
		elements.reserve(totalElements);
		for (int i = 0; i < totalElements; ++i)
		{
			const unsigned int x = i % columns * elementPixelSize.x;
			const unsigned int y = i / columns * elementPixelSize.y;
			const sf::IntRect rect(static_cast<int>(x), static_cast<int>(y), static_cast<int>(elementPixelSize.x),
			                       static_cast<int>(elementPixelSize.y));
			auto texture = std::make_unique<sf::Texture>();
			if (!texture->loadFromImage(image, rect))
			{
				throw std::runtime_error("Could not load tile " + std::to_string(i) + " from " + sourcePath);
			}

			texture->setSmooth(isSmooth);
			elements.push_back(std::move(texture));
		}

		textureMaps.emplace(name, std::move(elements));
		Logger::Instance()->Info("Loaded texture map: " + sourcePath + " (" + std::to_string(totalElements) +
		                         " tiles)");
	}

	const sf::Texture *ResourceSystem::GetTextureMapElementShared(const std::string &name, int elementIndex) const
	{
		auto textureMap = textureMaps.find(name);
		if (textureMap == textureMaps.end() || elementIndex < 0 ||
		    elementIndex >= static_cast<int>(textureMap->second.size()))
		{
			return nullptr;
		}

		return textureMap->second[elementIndex].get();
	}

	sf::Texture *ResourceSystem::GetTextureMapElementCopy(const std::string &name, int elementIndex) const
	{
		const auto texture = GetTextureMapElementShared(name, elementIndex);
		return texture == nullptr ? nullptr : new sf::Texture(*texture);
	}

	int ResourceSystem::GetTextureMapElementsCount(const std::string &name) const
	{
		auto textureMap = textureMaps.find(name);
		return textureMap == textureMaps.end() ? 0 : static_cast<int>(textureMap->second.size());
	}

	void ResourceSystem::DeleteSharedTextureMap(const std::string &name)
	{
		textureMaps.erase(name);
	}

	void ResourceSystem::LoadSound(const std::string &name, const std::string &sourcePath)
	{
		if (sounds.find(name) != sounds.end())
		{
			return;
		}

		sf::SoundBuffer sound;
		if (!sound.loadFromFile(sourcePath))
		{
			throw std::runtime_error("Could not load sound: " + sourcePath);
		}

		sounds.emplace(name, sound);
		Logger::Instance()->Info("Loaded sound: " + sourcePath);
	}

	const sf::SoundBuffer *ResourceSystem::GetSound(const std::string &name) const
	{
		auto sound = sounds.find(name);
		return sound == sounds.end() ? nullptr : &sound->second;
	}

	void ResourceSystem::DeleteSound(const std::string &name)
	{
		sounds.erase(name);
	}

	void ResourceSystem::Clear()
	{
		sounds.clear();
		textures.clear();
		textureMaps.clear();
		Logger::Instance()->Info("Resources cleared");
	}
}
