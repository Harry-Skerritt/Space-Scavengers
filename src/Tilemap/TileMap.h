//
// Created by Harry Skerritt on 10/02/2026.
//

#ifndef TILEMAP_H
#define TILEMAP_H

#include <vector>
#include <SFML/Graphics.hpp>


struct TileData {
    int background_id = -1;
    int foreground_id = -1;
    int collectable_id = -1;
    bool is_solid = false;
};

class TileMap {
// Funcs
public:
    TileMap(int width, int height);

    bool load_tileset(const std::string &path, float source_size);

    TileData* getTile(int x, int y);
    void setTile(int x, int y, int background_id);

    bool in_bounds(int x, int y) const;

    static sf::Vector2i worldToGrid(sf::Vector2f world_pos);

    void render_grid(sf::RenderTarget& target, sf::RenderStates states) const;

    // Debug
    static float get_tile_size() { return TILE_SIZE;}


// Vars
private:
    int m_width;
    int m_height;
    static constexpr float TILE_SIZE = 64.0f;
    float m_source_tile_size;

    std::vector<TileData> m_grid;

    sf::Texture m_tileset;
    sf::VertexArray m_vertices;


};



#endif //TILEMAP_H
