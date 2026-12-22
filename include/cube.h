#ifndef CUBE_H
#define CUBE_H

#include <SFML/Graphics.hpp>
#include <cmath>
#include <iostream>
#include "PerlinNoise.hpp"

enum class movement{
    UP, DOWN, LEFT, RIGHT
};

class Cube{
private:
    sf::Texture spriteSheets;
public:
    Cube();

    void draw(sf::RenderTarget &target, float time);
    void setUpPerlin();
    void resizeVec(std::vector<std::vector<float>> &v, int CUBES);
    void updatePerlin(movement direction);
    void handleInput();
    void addCube(sf::VertexArray &va, sf::Vector2f p, sf::FloatRect tex);
    void buildTerrain(sf::Vector2f origin);
    void perlinReset();
    sf::Vector2f toScreen(float x, float y, float z, sf::Vector2f origin);

    enum class BlockType{
        Dirt,
        Grass,
        Sand,
        Water,
        Snow,
        Stone,
        Air,
        COUNT
    };

    const float WIDTH = 64.f;
    const float HEIGHT = 32.f;
    const float cubeH = 32.f;
    int MAXHEIGHT = 64;
    int CUBES = 150;
    std::vector<std::vector<float>> heightMap;
    sf::Vector2f cubePosition = sf::Vector2f(1, 1);
    sf::Vector2f origin = sf::Vector2f(400.f, 100.f);
    sf::Vector2i mapPos = sf::Vector2i(0, 0);
    sf::Vector2i position = sf::Vector2i(0, 0);

    sf::VertexArray terrainVA;

    int seed = 123456;
    siv::PerlinNoise perlin{ static_cast<siv::PerlinNoise::seed_type>(seed) };
    float scale = 0.02f;
    int octave = 4;
    int seaLevel = 15;
    int sandHeight = seaLevel + 3;
    int snowLevel = 70;
    int stoneLevel = snowLevel - 3;

    sf::FloatRect dirtRect = sf::FloatRect({(int)BlockType::Dirt * 64, 0}, {64, 64});
    sf::FloatRect grassRect = sf::FloatRect({(int)BlockType::Grass * 64, 0}, {64, 64});
    sf::FloatRect waterRect = sf::FloatRect({(int)BlockType::Water * 64, 0}, {64, 64});
    sf::FloatRect sandRect = sf::FloatRect({(int)BlockType::Sand * 64, 0}, {64, 64});
    sf::FloatRect snowRect = sf::FloatRect({(int)BlockType::Snow * 64, 0}, {64, 64});
    sf::FloatRect stoneRect = sf::FloatRect({(int)BlockType::Stone * 64, 0}, {64, 64});

    int ans = 0;
    int getAns() {return ans;}
    bool needToBuild = true;
};

#endif