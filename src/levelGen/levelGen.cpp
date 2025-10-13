#include "levelGen.h"

// siv::PerlinNoise::seed_type seedOverworld;
// siv::PerlinNoise::seed_type biomeSeedOverworld;
// siv::PerlinNoise noiseGeneratorOverworld;
// siv::PerlinNoise biomeNoiseGeneratorOverworld;
// std::mt19937 levelRng;
// std::mt19937 gameRng;





LevelGen::LevelGen(int levelSeed) : levelRng(levelSeed) {

    std::uniform_int_distribution<unsigned int> dist1(1, 4294967294);

    std::random_device rd;

    gameRng = std::mt19937(rd());



    seedOverworld = dist1(levelRng);
    biomeSeedOverworld = dist1(levelRng);

    noiseGeneratorOverworld = siv::PerlinNoise(seedOverworld);
    biomeNoiseGeneratorOverworld = siv::PerlinNoise(biomeSeedOverworld);
    
}



        



