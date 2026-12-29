#pragma once
#include "Particle.h"

struct SimulationSample
{
	Particle particle;
	int ParticleID = 0;
	int PositionX = 0;
	int PositionY = 0;
	float AirPressure = 0;
	float AirTemperature = 0;
	float AirVelocityX = 0;
	float AirVelocityY = 0;
	short oneWayDir = 0;
	float Stress = 0.0f;
	double Resistance = 0.0;

	int WallType = 0;
	int frames = 0;
	float Gravity = 0;
	float GravityVelocityX = 0;
	float GravityVelocityY = 0;

	int NumParts = 0;
	bool isMouseInSim = true;
	bool stressEnabled = false;
};
