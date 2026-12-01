#pragma once

#include <SFML/Graphics.hpp>

#include "world/World.hpp"

// Owns the window and runs the main loop.
// Simulation runs on a fixed timestep (stable, deterministic villager/crop logic);
// rendering runs as fast as the frame limit allows.
class Game
{
public:
    Game();
    void run();

private:
    void handleEvents();
    void update(float dt);   // fixed-step simulation tick
    void render();

    void updateCamera(float dt);

    sf::RenderWindow m_window;
    sf::View m_camera;
    float m_zoom = 1.f;

    World m_world;

    static constexpr float kTickSeconds = 1.f / 60.f;
};
