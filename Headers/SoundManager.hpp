#pragma once
#include <SFML/Audio.hpp>

class SoundManager
{
private:
	sf::SoundBuffer backGroundBuffer, eatDotBuffer, eatEnergizerBuffer, eatGhostBuffer, dieBuffer, winBuffer, introBuffer;

	sf::Sound backGroundSound, eatDotSound, eatEnergizerSound, eatGhostSound, dieSound, winSound, introSound;
public:
	SoundManager();

	void playBackGroundMusic();

	void playEatDot();

    void playEatEnergizer();

	void playEatGhost();

	void playDie();

	void playWin();

	void playIntro();

	void stopSound();
};	

