//
// Created by Harry Skerritt on 10/02/2026.
//

#ifndef TILEMAP_H
#define TILEMAP_H
#pragma once

#include <vector>
#include <SFML/Graphics.hpp>

#include "../../Types.h"
#include "../Tileset/Tileset.h"


struct GridTileData {
    int background_id = -1;
    int foreground_id = -1;
    int collectable_id = -1;
    bool is_solid = false;
    bool is_hovered = false;
};

struct Tile {
    int id = -1;
    bool is_solid = false;
    TileLayer layer = TileLayer::Background;
};

class TileMap {
// Funcs
public:
    TileMap(int width, int height);

    bool setTileset(Tileset& tileset, TileLayer layer = TileLayer::Background);
    [[nodiscard]] bool in_bounds(int x, int y) const;
    [[nodiscard]] sf::Vector2i worldToGrid(sf::Vector2f world_pos) const;
    [[nodiscard]] sf::Vector2f gridToWorld(sf::Vector2i grid_pos) const;

    GridTileData* getTile(int x, int y);
    void setTile(int x, int y, int tile_id, TileLayer layer  = TileLayer::Background, bool is_solid = false);
    void setTile(int x, int y, Tile tile);

    void setTileHovered(int x, int y, bool hovered);

    void render_grid(sf::RenderTarget& target, sf::RenderStates states) const;

    // Debug
    static float getTileSize() { return TILE_SIZE;}

    static sf::Vector2i mapWorldToGrid(sf::Vector2f world_pos, sf::Vector2i map_size);
    static sf::Vector2f mapGridToWorld(sf::Vector2i grid_pos, sf::Vector2i map_size);

    // Getters
    [[nodiscard]] int getWidth() const { return m_width; }
    [[nodiscard]] int getHeight() const { return m_height; }
    [[nodiscard]]  std::vector<GridTileData> getGrid() const { return m_grid; }



// Vars
private:
    int m_width;
    int m_height;
    static constexpr float TILE_SIZE = 64.0f;

    std::vector<GridTileData> m_grid;

    Tileset* m_background_tileset = nullptr;
    Tileset* m_foreground_tileset = nullptr;

    sf::VertexArray m_background_verts;
    sf::VertexArray m_foreground_verts;


};



#endif //TILEMAP_H
