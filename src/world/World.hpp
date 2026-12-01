#pragma once

#include <SFML/Graphics.hpp>

#include <cstdint>
#include <optional>
#include <vector>

// Placeholder tile types. Replace / extend once the design settles
// (e.g. move these into data files so you can add buildings without recompiling).
enum class Tile : std::uint8_t
{
    Grass,
    Path,
    Garden,
    House,
    Water,
};

// The tile grid. Drawn as a single vertex array (one draw call for the whole map).
class World : public sf::Drawable
{
public:
    static constexpr float kTileSize = 32.f;

    World(int width, int height);

    void update(float dt);

    void paint(sf::Vector2f worldPos);
    void erase(sf::Vector2f worldPos);
    void setHover(sf::Vector2f worldPos);
    void setBrush(int index);   // 1=Path 2=Garden 3=House 4=Water

    sf::Vector2f pixelSize() const;

private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    std::optional<sf::Vector2i> tileAt(sf::Vector2f worldPos) const;
    void setTile(sf::Vector2i cell, Tile tile);
    void rebuildCell(sf::Vector2i cell);

    int m_width;
    int m_height;
    std::vector<Tile> m_tiles;
    sf::VertexArray m_vertices{sf::PrimitiveType::Triangles};
    Tile m_brush = Tile::Garden;
    std::optional<sf::Vector2i> m_hover;
};
