#include "world/World.hpp"

namespace
{
sf::Color colorFor(Tile tile, bool checker)
{
    switch (tile)
    {
    case Tile::Grass:  return checker ? sf::Color(122, 168, 98) : sf::Color(114, 160, 92);
    case Tile::Path:   return sf::Color(196, 170, 128);
    case Tile::Garden: return sf::Color(104, 78, 56);
    case Tile::House:  return sf::Color(214, 120, 96);
    case Tile::Water:  return sf::Color(98, 150, 196);
    }
    return sf::Color::Magenta;
}
} // namespace

World::World(int width, int height)
    : m_width(width)
    , m_height(height)
    , m_tiles(static_cast<std::size_t>(width * height), Tile::Grass)
{
    m_vertices.resize(static_cast<std::size_t>(width * height * 6));
    for (int y = 0; y < m_height; ++y)
        for (int x = 0; x < m_width; ++x)
            rebuildCell({x, y});
}

void World::update(float /*dt*/)
{
    // Simulation goes here: crop growth, villager needs, day/night clock, etc.
}

void World::paint(sf::Vector2f worldPos)
{
    if (auto cell = tileAt(worldPos))
        setTile(*cell, m_brush);
}

void World::erase(sf::Vector2f worldPos)
{
    if (auto cell = tileAt(worldPos))
        setTile(*cell, Tile::Grass);
}

void World::setHover(sf::Vector2f worldPos)
{
    m_hover = tileAt(worldPos);
}

void World::setBrush(int index)
{
    switch (index)
    {
    case 1: m_brush = Tile::Path; break;
    case 2: m_brush = Tile::Garden; break;
    case 3: m_brush = Tile::House; break;
    case 4: m_brush = Tile::Water; break;
    default: break;
    }
}

sf::Vector2f World::pixelSize() const
{
    return {m_width * kTileSize, m_height * kTileSize};
}

std::optional<sf::Vector2i> World::tileAt(sf::Vector2f worldPos) const
{
    if (worldPos.x < 0.f || worldPos.y < 0.f)
        return std::nullopt;
    const sf::Vector2i cell(static_cast<int>(worldPos.x / kTileSize), static_cast<int>(worldPos.y / kTileSize));
    if (cell.x >= m_width || cell.y >= m_height)
        return std::nullopt;
    return cell;
}

void World::setTile(sf::Vector2i cell, Tile tile)
{
    auto& current = m_tiles[static_cast<std::size_t>(cell.y * m_width + cell.x)];
    if (current == tile)
        return;
    current = tile;
    rebuildCell(cell);
}

void World::rebuildCell(sf::Vector2i cell)
{
    const Tile tile = m_tiles[static_cast<std::size_t>(cell.y * m_width + cell.x)];
    const sf::Color color = colorFor(tile, (cell.x + cell.y) % 2 == 0);

    const float x0 = cell.x * kTileSize;
    const float y0 = cell.y * kTileSize;
    const float x1 = x0 + kTileSize;
    const float y1 = y0 + kTileSize;

    sf::Vertex* v = &m_vertices[static_cast<std::size_t>((cell.y * m_width + cell.x) * 6)];
    v[0] = {{x0, y0}, color};
    v[1] = {{x1, y0}, color};
    v[2] = {{x0, y1}, color};
    v[3] = {{x0, y1}, color};
    v[4] = {{x1, y0}, color};
    v[5] = {{x1, y1}, color};
}

void World::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(m_vertices, states);

    if (m_hover)
    {
        sf::RectangleShape outline({kTileSize - 2.f, kTileSize - 2.f});
        outline.setPosition({m_hover->x * kTileSize + 1.f, m_hover->y * kTileSize + 1.f});
        outline.setFillColor(sf::Color::Transparent);
        outline.setOutlineColor(sf::Color(255, 250, 230, 200));
        outline.setOutlineThickness(1.f);
        target.draw(outline, states);
    }
}
