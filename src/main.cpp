#include <SFML/Graphics.hpp>
#include <iostream>
#include <imgui.h>
#include <imgui-SFML.h>

#include "cube.h"

sf::Vector2u winSize({1000, 600});
const float CD = 1.f;
int moveSpeed = 1500.f;

void zoomInOut(sf::View &view, float dt);

int main(){
    sf::RenderWindow window(sf::VideoMode(winSize), "idk, CUBES!");
    window.setFramerateLimit(60);

    sf::View view = window.getDefaultView();
    view.zoom(1.5);

    Cube cube;

    if(!ImGui::SFML::Init(window)) return 1;

    sf::Clock clock; sf::Clock times; sf::Clock cd;
    while (window.isOpen()){
        float time = times.getElapsedTime().asSeconds();
        float dt = clock.restart().asSeconds();
        float Cd = cd.getElapsedTime().asSeconds();
        while (const std::optional event = window.pollEvent()){
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>() || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape)){
                // cube.printH();
                window.close();
            }
        }
        ImGui::SFML::Update(window, clock.restart());

        ImGui::Begin("Terrain");

        ImGui::Text("WASD to move the camera");
        ImGui::Text("Arrow Keys to move the terrain position");
        ImGui::Text("Press I/O to Zoom in/out");
        
        if (ImGui::SliderInt("Seed", &cube.seed, 0, 1000000)){
            cube.perlinReset();
        }
        if (ImGui::SliderFloat("Scale", &cube.scale, 0, 0.05)){
            cube.perlinReset();
        }
        if (ImGui::SliderInt("Octave", &cube.octave, 0, 20)){
            cube.perlinReset();
        }
        if (ImGui::SliderInt("Max Height", &cube.MAXHEIGHT, 0, 100)){
            cube.perlinReset();
        }
        if (ImGui::SliderInt("Cubes", &cube.CUBES, 0, 500)){
            cube.perlinReset();
        }
        if (ImGui::SliderInt("Camera Speed", &moveSpeed, 1000, 5000)){

        }

        ImGui::End();

        zoomInOut(view, dt);
        window.setView(view);
        window.clear();
        cube.draw(window, time);
        ImGui::SFML::Render(window);
        window.display();
        if (Cd > CD){
            std::cout<<"FPS: "<<1.f/dt<<", CUBES: "<<cube.getAns()<<'\n';
            cd.restart();
        }
    }
    ImGui::SFML::Shutdown();
}

void zoomInOut(sf::View &view, float dt){
    using K = sf::Keyboard::Key;
    if (sf::Keyboard::isKeyPressed(K::O)){
        view.zoom(1.05f);
    }
    if (sf::Keyboard::isKeyPressed(K::I)){
        view.zoom(0.95f);
    }
    if (sf::Keyboard::isKeyPressed(K::W)){
        view.move(sf::Vector2f(0.f, -moveSpeed * dt));
    }
    if (sf::Keyboard::isKeyPressed(K::S)){
        view.move(sf::Vector2f(0.f, moveSpeed * dt));
    }
    if (sf::Keyboard::isKeyPressed(K::D)){
        view.move(sf::Vector2f(moveSpeed * dt, 0.f));
    }
    if (sf::Keyboard::isKeyPressed(K::A)){
        view.move(sf::Vector2f(-moveSpeed * dt, 0.f));
    }
}
