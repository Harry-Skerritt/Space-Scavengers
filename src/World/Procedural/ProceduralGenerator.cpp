//
// Created by Harry Skerritt on 27/02/2026.
//

#include "ProceduralGenerator.h"
#include <random>

void ProceduralGenerator::setFillPercent(const float fill_percent) {
   m_fill_percent = fill_percent;
}

void ProceduralGenerator::setTiles(const int tile_1, const int tile_2) {
   m_tile_1 = tile_1;
   m_tile_2 = tile_2;
}

void ProceduralGenerator::setTilemap(TileMap *tilemap) {
   m_tilemap = tilemap;
   m_width = m_tilemap->getWidth();
   m_height = m_tilemap->getHeight();
}

void ProceduralGenerator::runGeneration(const int iterations) const {
   if (!m_tilemap) return;

   static std::random_device rd;
   static std::mt19937 gen(rd());
   std::bernoulli_distribution d(m_fill_percent);

   for (int x = 0; x < m_width; x++) {
      for (int y = 0; y < m_height; y++) {
         int selected_tile = d(gen) ? m_tile_1 : m_tile_2;
         m_tilemap->setTile(x, y, selected_tile, TileLayer::Background);
      }
   }

   smooth(iterations);
}

void ProceduralGenerator::smooth(const int iterations) const {
   for (int i = 0; i < iterations; i++) {

      for (int x = 1; x < m_width - 1; x++) {
         for (int y = 1; y < m_height - 1; y++) {
            int neighbors = countNeighbours(x, y, m_tile_1);

            if (neighbors > 4) m_tilemap->setTile(x, y, m_tile_1, TileLayer::Background);
            else if (neighbors < 4) m_tilemap->setTile(x, y, m_tile_2, TileLayer::Background);
         }
      }
   }
}

int ProceduralGenerator::countNeighbours(const int x, const int y, const int target_tile_id) const {
   int count = 0;
   for (int neighbourY = y - 1; neighbourY <= y + 1; neighbourY++) {
      for (int neighbourX = x - 1; neighbourX <= x + 1; neighbourX++) {

         if (neighbourX == x && neighbourY == y) continue;

         if (neighbourX >= 0 && neighbourX < m_width && neighbourY >= 0 && neighbourY < m_height) {
            if (m_tilemap->getTile(neighbourX, neighbourY)->background_id == target_tile_id) {
               count++;
            }
         } else {
            count++;
         }
      }
   }
   return count;
}




