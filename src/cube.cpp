#include "cube.h"

Cube::Cube()
    : spriteSheets("../assets/sprites/blocks.png"),
    terrainVA(sf::PrimitiveType::Triangles)
{
    heightMap = std::vector<std::vector<float>>(CUBES, std::vector<float>(CUBES));
    setUpPerlin();
}

sf::Vector2f Cube::toScreen(float x, float y, float z, sf::Vector2f origin){
    return {
        origin.x + (x - y) * WIDTH / 2.f, 
        origin.y + (x + y) * HEIGHT / 2.f - z * cubeH
    };
}

void Cube::draw(sf::RenderTarget &target, float time){
    ans = 0;
    handleInput();

    if (needToBuild){
        buildTerrain(origin);
        needToBuild = false;
    }
    
    sf::RenderStates states;
    states.texture = &spriteSheets;
    target.draw(terrainVA, states);
}

void Cube::setUpPerlin(){
    resizeVec(heightMap, CUBES);
    for (int x=0; x<CUBES; x++){
        for (int y=0; y<CUBES; y++){
            double n = perlin.octave2D_01((x + position.x) * scale, (y + position.y) * scale, octave);
            heightMap[x][y] = 1 + static_cast<int>(n * (int)(MAXHEIGHT-1));
        }
    }
}

void Cube::updatePerlin(movement direction){
    setUpPerlin();
    needToBuild = true;
}

void Cube::handleInput(){
    using K = sf::Keyboard::Key;
    if (sf::Keyboard::isKeyPressed(K::Right)){
        position.x += 1;
        updatePerlin(movement::RIGHT);
    }
    if (sf::Keyboard::isKeyPressed(K::Left)){
        position.x -= 1;
        updatePerlin(movement::LEFT);
    }
    if (sf::Keyboard::isKeyPressed(K::Up)){
        position.y -= 1;
        updatePerlin(movement::UP);
    }
    if (sf::Keyboard::isKeyPressed(K::Down)){
        position.y += 1;
        updatePerlin(movement::DOWN);
    }
}

void Cube::addCube(sf::VertexArray &va, sf::Vector2f p, sf::FloatRect tex){
    float left = p.x - WIDTH / 2.f;
    float top = p.y;
    float right = left + WIDTH;
    float bottom = top + 64; //64?

    sf::Vector2f tl{left, top}, tr{right, top}, br{right, bottom}, bl{left, bottom};

    sf::Vector2f ttl{tex.position.x, tex.position.y};
    sf::Vector2f ttr{tex.position.x + tex.size.x, tex.position.y};
    sf::Vector2f tbl{tex.position.x, tex.position.y + tex.size.y};
    sf::Vector2f tbr{tex.position.x + tex.size.x, tex.position.y + tex.size.y};

    auto v = [](sf::Vector2f pos, sf::Vector2f uv){
        sf::Vertex vert;
        vert.position = pos;
        vert.texCoords = uv;
        vert.color = sf::Color::White;

        return vert;
    };

    va.append(v(tl, ttl)); va.append(v(tr, ttr)); va.append(v(br, tbr));
    va.append(v(tl, ttl)); va.append(v(br, tbr)); va.append(v(bl, tbl));
}

void Cube::buildTerrain(sf::Vector2f origin){
    terrainVA.clear();
    for (int x=0; x<CUBES; x++){
        for (int y=0; y<CUBES; y++){
            int h = static_cast<int>(heightMap[x][y]);

            if (h <= seaLevel){
                sf::Vector2f p = toScreen(x, y, seaLevel, origin);
                addCube(terrainVA, p, waterRect);
                ans++;
                continue;
            }

            int hx = x + 1 < CUBES ? heightMap[x+1][y] : heightMap[x][y];
            int hy = y + 1 < CUBES ? heightMap[x][y+1] : heightMap[x][y];
            int hx1 = x - 1 > 0 ? heightMap[x-1][y] : heightMap[x][y];
            int hx2 = y- 1 > 0 ? heightMap[x][y-1] : heightMap[x][y];
            int zStart = std::min({hx, hy, hx1, hx2}) + 1;

            for (int z = zStart; z < h; z++){
                ans++;
                sf::Vector2f p = toScreen(x, y, z, origin);
                if (z >= snowLevel){
                    addCube(terrainVA, p, snowRect);
                }else if(z >= stoneLevel){
                    addCube(terrainVA, p, stoneRect);
                }else{
                    addCube(terrainVA, p, dirtRect);
                }
            }

            sf::Vector2f p = toScreen(x, y, h, origin);

            if (h >= snowLevel){
                addCube(terrainVA, p, snowRect);
            }else if (h >= stoneLevel){
                addCube(terrainVA, p, stoneRect);
            }else if (h > sandHeight){
                addCube(terrainVA, p, grassRect);
            }else{
                addCube(terrainVA, p, sandRect);
            }
            ans++;
        }
    }
}

void Cube::perlinReset(){
    perlin.reseed(seed);
    setUpPerlin();
    needToBuild = true;
}

void Cube::resizeVec(std::vector<std::vector<float>> &v, int CUBES){
    v.resize(CUBES);
    for (auto &i : v){
        i.resize(CUBES);
    }
}