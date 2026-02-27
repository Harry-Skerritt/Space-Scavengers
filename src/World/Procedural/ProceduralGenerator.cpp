//
// Created by Harry Skerritt on 27/02/2026.
//

#include "ProceduralGenerator.h"
#include <random>

void ProceduralGenerator::setFillPercent(float fill_percent) {
   m_fill_percent = fill_percent;
}

void ProceduralGenerator::setTiles(int tile_1, int tile_2) {
   m_tile_1 = tile_1;
   m_tile_2 = tile_2;
}

void ProceduralGenerator::setTilemap(TileMap *tilemap) {
   m_tilemap = tilemap;
}

void ProceduralGenerator::runGeneration() const {
   if (!m_tilemap) return;

   static std::random_device rd;
   static std::mt19937 gen(rd());
   std::bernoulli_distribution d(m_fill_percent);

   int width = m_tilemap->getWidth();
   int height = m_tilemap->getHeight();

   for (int x = 0; x < width; x++) {
      for (int y = 0; y < height; y++) {
         int selected_tile = d(gen) ? m_tile_1 : m_tile_2;
         m_tilemap->setTile(x, y, selected_tile, TileLayer::Background);
      }
   }
}



