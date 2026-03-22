//
// Created by Harry Skerritt on 27/02/2026.
//

#include "ProceduralGenerator.h"

#include <iostream>
#include <random>

#include "Biomes.h"
#include "../../GameObjects/Collectables/AmmoPickup/AmmoPickup.h"
#include "../../GameObjects/Collectables/Base/Collectable.h"
#include "../../GameObjects/Collectables/MedPack/MedPack.h"
#include "../../GameObjects/Collectables/OxygenTank/OxygenTank.h"
#include "../../Managers/CollectableManager/CollectableManager.h"
#include "../../Managers/EnemyManager/EnemyData.h"
#include "../../Managers/EnemyManager/EnemyManager.h"

ProceduralGenerator::ProceduralGenerator(TileMap *tilemap)
   : m_tilemap(tilemap)
{
   m_width = m_tilemap->getWidth();
   m_height = m_tilemap->getHeight();
   m_current_seed = 0;

   m_ca_map.resize(m_width * m_height);
}


void ProceduralGenerator::generateMap(const std::optional<int> iteration_count, const std::optional<long> world_seed) {
   // Generate the CA map
   generateCA(iteration_count.value_or(15), world_seed);

   // Fill tiles with biomes
   for (int x = 0; x < m_width; x++) {
      for (int y = 0; y < m_height; y++) {

         const Biome *biome = getBiomeAt(x, y);
         int ca_val = m_ca_map[x + y * m_width];

         if (ca_val == 0) {
            m_tilemap->setTile(x, y, biome->main_tile);
         } else {
            m_tilemap->setTile(x, y, biome->secondary_tile);
         }
      }
   }

   // Add variation to biomes
   for (int x = 0; x < m_width; x++) {
      for (int y = 0; y < m_height; y++) {


      }
   }
}

// CA
void ProceduralGenerator::setFillPercent(const float fill_percent) {
   m_fill_percent = fill_percent;
}

// --- PRIVATE ---
// Cellular Automata
void ProceduralGenerator::generateCA(const int iterations, const std::optional<long> world_seed) {
   if (!m_tilemap) return;

   static std::random_device rd;
   std::mt19937 gen;

   if (world_seed.has_value()) {
      m_current_seed = world_seed.value();
      std::cout << "[ProcGen] Using provided seed: " << m_current_seed << std::endl;
   } else {
      m_current_seed = static_cast<long>(rd());
      std::cout << "[ProcGen] No seed given. Generating new random seed... " << m_current_seed << std::endl;
   }

   gen.seed(m_current_seed);

   std::bernoulli_distribution d(m_fill_percent);

   for (int x = 0; x < m_width; x++) {
      for (int y = 0; y < m_height; y++) {
         const int selected_tile = d(gen) ? 0 : 1;
         m_ca_map[x + y * m_width] = selected_tile;
      }
   }

   smooth(iterations);
}

void ProceduralGenerator::smooth(const int iterations) {
   for (int i = 0; i < iterations; i++) {

      for (int x = 1; x < m_width - 1; x++) {
         for (int y = 1; y < m_height - 1; y++) {
            int neighbors = countNeighbours(x, y);

            if (neighbors > 4) {
               m_ca_map[x + y * m_width] = 0;
            }
            else if (neighbors < 4) {
               m_ca_map[x + y * m_width] = 1;
            }
         }
      }
   }
}

int ProceduralGenerator::countNeighbours(const int x, const int y) const {
   int count = 0;
   for (int neighbourY = y - 1; neighbourY <= y + 1; neighbourY++) {
      for (int neighbourX = x - 1; neighbourX <= x + 1; neighbourX++) {

         if (neighbourX == x && neighbourY == y) continue;

         if (neighbourX >= 0 && neighbourX < m_width && neighbourY >= 0 && neighbourY < m_height) {
            if (m_ca_map[neighbourX + neighbourY * m_width] == 0) {
               count++;
            }
         } else {
            count++;
         }
      }
   }
   return count;
}

// Biomes
Biome* ProceduralGenerator::getBiomeAt(const int x, const int y) const {
   if (biome_registry.empty()) {
      throw std::runtime_error("Biome registry is empty");
   }

   if (biome_registry.size() == 1) {
      return &biome_registry.at(0);
   }

   for (auto& biome : biome_registry) {
      if (isInRadius(x, y, biome.radius_from_centre)) {
         return &biome;
      }
   }

   // Return largest?
   return &biome_registry.at(biome_registry.size()-1);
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

void ProceduralGenerator::placeCollectables(SharedContext* context, const std::optional<long> world_seed) {
   if (world_seed.has_value()) {
      m_current_seed = world_seed.value();
      std::cout << "[ProcGen] Using provided seed for item placement: " << m_current_seed << std::endl;
   } else {
      std::cout << "[ProcGen] No seed given. Using locally stored seed... " << m_current_seed << std::endl;
   }

   std::mt19937 gen(static_cast<unsigned int>(m_current_seed + m_item_seed_offset));
   std::uniform_real_distribution<float> dist(0.0f, 1.0f);

   // Handle ensuring there is exactly x ship parts
   ship_part_qty = 0;

   std::vector<sf::Vector2i> valid_tiles;
   for (int y = 0; y < m_height; y++) {
      for (int x = 0; x < m_width; x++) {
         Tile* tile = context->tilemap->getTile(x, y);

         if (tile && !tile->is_solid) {

            const Biome* biome = getBiomeAt(x, y);
            bool can_place = false;

            for (const auto& entry : biome->allowed_collectables) {
               if (entry.type == CollectableTypes::SHIP_PARTS) {
                  can_place = true;
                  break;
               }
            }

            if (can_place) {
               valid_tiles.push_back({x, y});
            }
         }
      }
   }

   std::shuffle(valid_tiles.begin(), valid_tiles.end(), gen);
   for (int i = 0; i < context->total_ship_parts && i < valid_tiles.size(); i++) {
      context->collectable_manager->summonCollectable(CollectableTypes::SHIP_PARTS, valid_tiles[i], context);
      ship_part_qty++;
   }

   std::cout << "[ProcGen] Successfully placed " << ship_part_qty << " ship parts." << std::endl;


   // Place other items
   for (int y = 0; y < m_height; y++) {
      for (int x = 0; x < m_width; x++) {

         // Only place on non-solid tiles
         if (Tile* tile = m_tilemap->getTile(x, y); !tile || tile->is_solid) continue;

         // Check tile isn't occupied
         if (m_tilemap->isTileOccupied({x, y}) != OccupancyType::UNOCCUPIED) continue;

         const Biome* biome = getBiomeAt(x, y);
         if (biome->allowed_collectables.empty()) continue;

         // Will the tile have an item
         if (dist(gen) < global_item_spawn_density) {

            // Determine total weight
            float total_weight = 0.0f;
            for (const auto& entry : biome->allowed_collectables) {
               if (entry.type == CollectableTypes::SHIP_PARTS) continue;
               total_weight += entry.spawn_chance;
            }

            if (total_weight <= 0.0f) continue;

            std::uniform_real_distribution<float> weight_dist(0.0f, total_weight);
            float roll = weight_dist(gen);

            // Choose item to place from random
            CollectableTypes chosen_type = {};
            float cumulative_weight = 0.0f;

            for (const auto& entry : biome->allowed_collectables) {
               cumulative_weight += entry.spawn_chance;
               if (roll <= cumulative_weight) {
                  chosen_type = entry.type;
                  break;
               }
            }

            if (chosen_type == CollectableTypes::OXYGEN) {
               context->collectable_manager->summonCollectable(CollectableTypes::OXYGEN, {x, y}, context);
            }
            else if (chosen_type == CollectableTypes::HEALTH) {
               context->collectable_manager->summonCollectable(CollectableTypes::HEALTH, {x, y}, context);
            }
            else if (chosen_type == CollectableTypes::AMMO) {
               context->collectable_manager->summonCollectable(CollectableTypes::AMMO, {x, y}, context);
            }
         }
      }
   }
}

void ProceduralGenerator::placeEnemySpawners(SharedContext *context, const std::optional<long> world_seed) {
   if (world_seed.has_value()) {
      m_current_seed = world_seed.value();
      std::cout << "[ProcGen] Using provided seed for spawner placement: " << m_current_seed << std::endl;
   } else {
      std::cout << "[ProcGen] No seed given. Using locally stored seed... " << m_current_seed << std::endl;
   }

   std::mt19937 gen(static_cast<unsigned int>(m_current_seed + m_spawner_seed_offset));
   std::uniform_real_distribution<float> dist(0.0f, 1.0f);

   for (int y = 0; y < m_height; y++) {
      for (int x = 0; x < m_width; x++) {
         // Only place on non-solid tiles
         if (Tile* tile = context->tilemap->getTile(x, y); !tile || tile->is_solid) continue;

         const Biome* biome = getBiomeAt(x, y);
         if (!biome->can_enemies_spawn) continue;

         // Will this tile be a spawner?
         if (dist(gen) < global_spawner_spawn_density) {

            // Determine total weight
            float total_weight = 1.0f; // 50 / 50 - Martian / Alien

            std::uniform_real_distribution<float> weight_dist(0.0f, total_weight);
            float roll = weight_dist(gen);

            // Choose spawner type
            EnemySpawner spawner = {};

            if (roll < 0.5f) {
               // Alien
               spawner.type = EnemyType::ALIEN;
               spawner.spawn_chance = 0.15f;
               spawner.spawner_radius = 6;
               spawner.max_enemies_surrounding = 6;
            }
            else {
               // Martian
               spawner.type =  EnemyType::MARTIAN;
               spawner.spawn_chance = 0.2f;
               spawner.spawner_radius = 6;
               spawner.max_enemies_surrounding = 6;
            }


            spawner.pos = { x, y };
            spawner.spawner_active = true;

            context->enemy_manager->addSpawner(spawner);

            if (context->debug_mode)
               context->tilemap->setTile(x, y, { 7, -1, false });
         }
      }
   }
}


