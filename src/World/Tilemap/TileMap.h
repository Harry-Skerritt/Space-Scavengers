//
// Created by Harry Skerritt on 10/02/2026.
//

#ifndef TILEMAP_H
#define TILEMAP_H
#pragma once

#include <vector>
#include <optional>

#include <SFML/Graphics.hpp>

#include "Tiles.h"
#include "../Tileset/Tileset.h"

class TileMap {
// Funcs
public:
    TileMap(int width, int height);

    bool setTileset(Tileset& tileset, TileLayer layer = TileLayer::BACKGROUND);
    [[nodiscard]] bool inBounds(int x, int y) const;
    [[nodiscard]] sf::Vector2i worldToGrid(sf::Vector2f world_pos) const;
    [[nodiscard]] sf::Vector2f gridToWorld(sf::Vector2i grid_pos) const;

    void setTile(int x, int y, SimpleTile simple_tile, TileLayer layer = TileLayer::BACKGROUND);

    void setWorldSize(sf::Vector2i world_size);

    bool setTileHovered(int x, int y, bool hovered);

    Tile* getTile(int x, int y);
    std::vector<Tile*> getNavMap(); // Todo: Consider deprecating
    std::vector<Tile*> getNeighbours(int x, int y);

    [[nodiscard]] bool isDirty() const { return is_dirty; }

    void renderGrid(sf::RenderTarget& target, sf::RenderStates states) const;

    // Static Funcs
    static float getTileSize() { return TILE_SIZE;}
    static sf::Vector2i mapWorldToGrid(sf::Vector2f world_pos, sf::Vector2i map_size);
    static sf::Vector2f mapGridToWorld(sf::Vector2i grid_pos, sf::Vector2i map_size);

    // Getters
    [[nodiscard]] int getWidth() const { return m_width; }
    [[nodiscard]] int getHeight() const { return m_height; }
    [[nodiscard]]  std::vector<Tile> getGrid() const { return m_grid; }



// Vars
private:
    int m_width;
    int m_height;
    static constexpr float TILE_SIZE = 64.0f;
    bool is_dirty = false;

    std::vector<Tile> m_grid;

    Tileset* m_background_tileset = nullptr;
    Tileset* m_foreground_tileset = nullptr;

    sf::VertexArray m_background_verts;
    sf::VertexArray m_foreground_verts;


};



#endif //TILEMAP_H
