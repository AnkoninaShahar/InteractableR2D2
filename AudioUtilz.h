#pragma once

#include <string>
#include <vector>
#include <cmath>
#include <iostream>
#include <SFML/Audio.hpp>

/// <summary>
/// Namespace that assists when playing audio
/// </summary>
namespace AudioUtilz
{
	void LoadAudio(const std::string soundNames[], int soundSize, float soundVolume, const std::string musicNames[], int musicSize, float musicVolume);

	const void PlaySound(int index, bool instPlay = false);
	void PlaySound(const std::string name, bool instPlay = false);
	const void PlayMusic(int index, bool loop = 0);

	const void PauseSound(int index);
	const void PauseMusic(int index);

	const void StopSound(int index);
	const void StopMusic(int index);

	void DeleteMusic();
};

