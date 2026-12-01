#include "core/Game.hpp"

#include <algorithm>

Game::Game()
    : m_window(sf::VideoMode({1280u, 720u}), "Commune")
    , m_world(48, 32)
{
    m_window.setVerticalSyncEnabled(true);
    m_camera = m_window.getDefaultView();
    m_camera.setCenter(m_world.pixelSize() / 2.f);
}

void Game::run()
{
    sf::Clock clock;
    float accumulator = 0.f;

    while (m_window.isOpen())
    {
        handleEvents();

        // Clamp so a long stall (window drag, breakpoint) doesn't cause a spiral of catch-up ticks
        accumulator += std::min(clock.restart().asSeconds(), 0.25f);
        while (accumulator >= kTickSeconds)
        {
            update(kTickSeconds);
            accumulator -= kTickSeconds;
        }

        render();
    }
}

void Game::handleEvents()
{
    while (const std::optional event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            m_window.close();
        }
        else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
        {
            if (key->code == sf::Keyboard::Key::Escape)
                m_window.close();
            else if (key->code >= sf::Keyboard::Key::Num1 && key->code <= sf::Keyboard::Key::Num4)
                m_world.setBrush(static_cast<int>(key->code) - static_cast<int>(sf::Keyboard::Key::Num0));
        }
        else if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>())
        {
            const float factor = wheel->delta > 0 ? 0.9f : 1.1f;
            const float newZoom = std::clamp(m_zoom * factor, 0.35f, 3.f);
            m_camera.zoom(newZoom / m_zoom);
            m_zoom = newZoom;
        }
        else if (const auto* resized = event->getIf<sf::Event::Resized>())
        {
            m_camera.setSize(sf::Vector2f(resized->size) * m_zoom);
        }
    }

    // Held mouse buttons paint / erase tiles
    const sf::Vector2f mouseWorld = m_window.mapPixelToCoords(sf::Mouse::getPosition(m_window), m_camera);
    if (m_window.hasFocus())
    {
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
            m_world.paint(mouseWorld);
        else if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
            m_world.erase(mouseWorld);
    }
    m_world.setHover(mouseWorld);
}

void Game::update(float dt)
{
    updateCamera(dt);
    m_world.update(dt);
}

void Game::updateCamera(float dt)
{
    if (!m_window.hasFocus())
        return;

    using K = sf::Keyboard::Key;
    sf::Vector2f dir;
    if (sf::Keyboard::isKeyPressed(K::W) || sf::Keyboard::isKeyPressed(K::Up))    dir.y -= 1.f;
    if (sf::Keyboard::isKeyPressed(K::S) || sf::Keyboard::isKeyPressed(K::Down))  dir.y += 1.f;
    if (sf::Keyboard::isKeyPressed(K::A) || sf::Keyboard::isKeyPressed(K::Left))  dir.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(K::D) || sf::Keyboard::isKeyPressed(K::Right)) dir.x += 1.f;

    constexpr float kPanSpeed = 600.f; // pixels per second at zoom 1
    m_camera.move(dir * kPanSpeed * m_zoom * dt);
}

void Game::render()
{
    m_window.clear(sf::Color(42, 38, 46));
    m_window.setView(m_camera);
    m_window.draw(m_world);
    m_window.display();
}
