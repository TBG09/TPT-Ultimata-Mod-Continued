#pragma once
#include "Particle.h"
#include "simulation/circuits/circuits.h"
#include "Sign.h"
#include "Stickman.h"
#include "common/tpt-rand.h"
#include <vector>
#include <array>
#include <cstdint>
#include <json/json.h>

class Snapshot
{
public:
	std::vector<float> AirPressure;
	std::vector<float> AirVelocityX;
	std::vector<float> AirVelocityY;
	std::vector<float> AmbientHeat;

	std::vector<Particle> Particles;

	std::vector<float> GravForceX;
	std::vector<float> GravForceY;
	std::vector<float> GravMass;
	std::vector<uint32_t> GravMask;

	std::vector<unsigned char> BlockMap;
	std::vector<unsigned char> ElecMap;
	std::vector<unsigned char> BlockAir;
	std::vector<unsigned char> BlockAirH;
	std::vector<unsigned short> FaradayMap;
	unsigned int timer;

	std::vector<char> TimeDilation;
	std::vector<float> FanVelocityX;
	std::vector<float> FanVelocityY;
	std::vector<short> oneWayDir;
	std::vector<Circuit> circuits;

	std::vector<Particle> PortalParticles;
	std::vector<unsigned char> WirelessData;
	std::vector<playerst> players;
	std::vector<fighterst> fighters;
	std::vector<sign> signs;

	unsigned char fighcount;
	uint64_t FrameCount;
	RNG::State RngState;

	uint32_t Hash() const;

	Json::Value Authors;

	virtual ~Snapshot() = default;
};
