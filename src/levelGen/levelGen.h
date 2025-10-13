#pragma once
#include <random>
#include <PerlinNoise.hpp>


class LevelGen {

    public:
        siv::PerlinNoise::seed_type seedOverworld;
        siv::PerlinNoise::seed_type biomeSeedOverworld;
        siv::PerlinNoise noiseGeneratorOverworld;
        siv::PerlinNoise biomeNoiseGeneratorOverworld;
        std::mt19937 levelRng;
        std::mt19937 gameRng;





        LevelGen(int levelSeed);



        




};