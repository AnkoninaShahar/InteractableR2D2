#include "AudioUtilz.h"

std::vector<sf::Sound> soundList; // List of all the sounds
std::vector<sf::SoundBuffer> soundBufferList;
std::vector<std::string> soundNameList;

std::vector<sf::Music*> musicList; // List of all the music

/// <summary>
/// Loads all the audio files into the program
/// </summary>
/// <param name="soundNames"> The names of all the sound files </param>
/// <param name="soundSize"> The number of sound files </param>
/// <param name="soundVolume"> The volume for the sound files </param>
/// <param name="musicNames"> The names of all the music files </param>
/// <param name="musicSize"> The number of music files </param>
/// <param name="musicVolume"> The volume of the music </param>
void AudioUtilz::LoadAudio(const std::string soundNames[], int soundSize, float soundVolume, const std::string musicNames[], int musicSize, float musicVolume) {

	// Loads the sounds
	if (soundSize > 0) {
		soundBufferList = std::vector<sf::SoundBuffer>(soundSize);
		for (int i = 0; i < soundSize; ++i) {
			if (!soundBufferList.at(i).loadFromFile("Audio/" + soundNames[i])) {
				std::cout << "FAILED TO LOAD FILE " << soundNames[i] << std::endl;
				break;
			}
			soundNameList.push_back(soundNames[i].substr(0, soundNames[i].find("Sound")));
			soundList.push_back(sf::Sound(soundBufferList.at(i)));
			soundList.at(i).setVolume(soundVolume);
		}
	}

	// Loads the music
	if (musicSize > 0) {
		sf::Music* music = new sf::Music();
		for (int i = 0; i < musicSize; ++i) {
			if (!music->openFromFile("Audio/" + musicNames[i])) {
				std::cout << "FAILED TO LOAD FILE " << musicNames[i] << std::endl;
				break;
			}
			musicList.push_back(music);
			musicList.at(i)->setVolume(musicVolume);
		}
	}
}

/// <summary>
/// Plays a sound found from an index
/// </summary>
/// <param name="index"> Index of the sound within the list </param>
const void AudioUtilz::PlaySound(int index, bool instPlay) {
	if (instPlay || soundList.at(index).getStatus() != sf::Sound::Status::Playing)
		soundList.at(index).play();
}

/// <summary>
/// Plays sound found from the name
/// </summary>
/// <param name="name"> Name of the sound </param>
void AudioUtilz::PlaySound(const std::string name, bool instPlay) {
	// Finds all index where the name appears
	std::vector<int>allIndex;
	for (int i = 0; i < soundNameList.size(); ++i) {
		if (name == soundNameList.at(i))
			allIndex.push_back(i);
	}
	int index = (rand() % allIndex.size()) + allIndex[0]; // Randomly selects one of the index
	PlaySound(index, instPlay);
}

/// <summary>
/// Plays music found from an index
/// </summary>
/// <param name="index"> Index of the music within the list </param>
/// <param name="loop"> Option to loop the music </param>
const void AudioUtilz::PlayMusic(int index, bool loop) {
	musicList.at(index)->setLooping(loop);
	musicList.at(index)->play();
}

/// <summary>
/// Pauses a sound found from an index
/// </summary>
/// <param name="index"> Index of the sound within the list </param>
const void AudioUtilz::PauseSound(int index) {
	soundList.at(index).pause();
}

/// <summary>
/// Pauses music founf from an index
/// </summary>
/// <param name="index"> Index of the music within the list </param>
const void AudioUtilz::PauseMusic(int index) {
	musicList.at(index)->pause();
}

/// <summary>
/// Stops a sound found from an index
/// </summary>
/// <param name="index"> Index of the sound within the list </param>
const void AudioUtilz::StopSound(int index) {
	soundList.at(index).stop();
}

/// <summary>
/// Stops music found from an index
/// </summary>
/// <param name="index"> Index of the music within the list </param>
const void AudioUtilz::StopMusic(int index) {
	musicList.at(index)->stop();
}

/// <summary>
/// Deletes all pointers to music
/// </summary>
void AudioUtilz::DeleteMusic() {
	for (sf::Music* m : musicList)
		delete m;
}
