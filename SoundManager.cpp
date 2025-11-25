#include <SFML/Audio.hpp>

#include "Headers/SoundManager.hpp"

SoundManager::SoundManager(){
	backGroundBuffer.loadFromFile("Resources\\Sounds\\BackGround.mp3");
	backGroundSound.setBuffer(backGroundBuffer);

	eatDotBuffer.loadFromFile("Resources\\Sounds\\EatDot.wav");
	eatDotSound.setBuffer(eatDotBuffer);
    
    eatEnergizerBuffer.loadFromFile("Resources\\Sounds\\EatEnergizer.mp3");
    eatEnergizerSound.setBuffer(eatEnergizerBuffer);

	eatGhostBuffer.loadFromFile("Resources\\Sounds\\EatGhost.wav");
    eatGhostSound.setBuffer(eatGhostBuffer);

	dieBuffer.loadFromFile("Resources\\Sounds\\DeathSound.wav");
	dieSound.setBuffer(dieBuffer);

	winBuffer.loadFromFile("Resources\\Sounds\\WinSound.wav");
	winSound.setBuffer(winBuffer);

	introBuffer.loadFromFile("Resources\\Sounds\\Intro.wav");
	introSound.setBuffer(introBuffer);
}

void SoundManager::playBackGroundMusic()
{
	backGroundSound.setLoop(true);
	backGroundSound.play();
}

void SoundManager::playEatDot() 
{
	eatDotSound.play();
}

void SoundManager::playEatEnergizer()
{
    eatEnergizerSound.play();
}

void SoundManager::playEatGhost()
{
	eatGhostSound.play();
}

void SoundManager::playDie()
{
	dieSound.play();
}

void SoundManager::playWin()
{
	winSound.play();
}

void SoundManager::playIntro()
{
	introSound.play();
}

void SoundManager::stopSound()
{
	backGroundSound.stop();

	eatDotSound.stop();

	eatEnergizerSound.stop();

	eatGhostSound.stop();

	dieSound.stop();

	winSound.stop();
}