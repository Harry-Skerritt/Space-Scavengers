//
// Created by Harry Skerritt on 27/02/2026.
//

#include "ProceduralGenerator.h"
#include <random>

void ProceduralGenerator::setFillPercent(const float fill_percent) {
   m_fill_percent = fill_percent;
}

void ProceduralGenerator::setTiles(const Tile tile_1, const Tile tile_2) {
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
         Tile selected_tile = d(gen) ? m_tile_1 : m_tile_2;
         m_tilemap->setTile(x, y, selected_tile.id, selected_tile.layer);
      }
   }

   smooth(iterations);
}

void ProceduralGenerator::smooth(const int iterations) const {
   for (int i = 0; i < iterations; i++) {

      for (int x = 1; x < m_width - 1; x++) {
         for (int y = 1; y < m_height - 1; y++) {
            int neighbors = countNeighbours(x, y, m_tile_1.id);

            if (neighbors > 4) m_tilemap->setTile(x, y, m_tile_1);
            else if (neighbors < 4) m_tilemap->setTile(x, y, m_tile_2);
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


void ProceduralGenerator::addBiomes() {
   for (int x = 0; x < m_width; x++) {
      for (int y = 0; y < m_height; y++) {

         for (Biome b : m_biomes) {
            if (!isInRadius(x, y, b.distance_from_centre)) {
               m_tilemap->setTile(x, y, b.tile_1);
            }
         }

      }
   }
}

bool ProceduralGenerator::isInRadius(const int x, const int y, const int r) const {
   // Calc Euclidian Distance
   const sf::Vector2i centre = {
      m_tilemap->getWidth() / 2,
      m_tilemap->getHeight() / 2
   };

   const auto r_sq = r * r;

   const int dx = x - centre.x;
   const int dy = y - centre.y;
   const int dist = (dx * dx) + (dy * dy);

   if (dist > r_sq) {
      return false;
   }

   return true;

}

