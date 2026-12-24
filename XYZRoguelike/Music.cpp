#include "Music.h"
#include <AudioComponent.h>
#include <Logger.h>
#include <ResourceSystem.h>

using namespace XYZEngine;

namespace XYZRoguelike
{
	Music::Music(const std::string &soundName)
	{
		auto sound = ResourceSystem::Instance()->GetSound(soundName);
		if (sound == nullptr)
		{
			return;
		}

		gameObject = GameWorld::Instance()->CreateGameObject("Music: " + soundName);
		auto music = gameObject->AddComponent<AudioComponent>();
		music->SetAudio(*sound);
		music->SetLoop(true);
		music->SetVolume(22.f);
		music->Play();
		Logger::Instance()->Info("Playing music: " + soundName);
	}
}
