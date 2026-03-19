//
// Created by Harry Skerritt on 15/03/2026.
//

#include "LoadGameState.h"

#include "../../UI/UIColourPalette.h"
#include "../../Tools.h"
#include "../../Managers/SaveManager/SaveManager.h"
#include "../../Managers/TextureManager/TextureManager.h"
#include "../MainMenuState/MainMenuState.h"
#include "../../UI/SaveSlot/SaveSlot.h"
#include "../GameState/GameState.h"


LoadGameState::LoadGameState(SharedContext *context)
    : m_context(context), m_elapsed_time(0.0f)
{
    m_main_menu_shader = m_context->shaders->getShader("main-menu-shader");

    m_camera.setCameraMaxZoom(1.0f);
    m_camera.setCameraMinZoom(1.0f);
    m_camera.setCameraMode(CameraMode::STATIC);

    const auto window_size = m_context->window->getSize();
    LoadGameState::handleResize(static_cast<float>(window_size.x), static_cast<float>(window_size.y));

    setupBackgrounds();
    setupTitle();
    setupButtons();
    loadSaveData();
}

void LoadGameState::update(float dt) {
    // Shader
    m_elapsed_time += dt;

    // Scroll View
    const float centre_y = (m_scroll_view.getSize().y / 2.0f) + m_scroll_pos;
    m_scroll_view.setCenter(m_scroll_view.getSize().x / 2.0f, centre_y);

    // Button Hovers
    m_back_button.handleHover(*m_context->window, m_camera.getCameraView());

    for (const auto& slot : m_save_slots) {
        slot->handleHover(*m_context->window, &m_scroll_view);
    }

}

void LoadGameState::render(sf::RenderWindow &window) {
    window.setView(*m_camera.getCameraView());
    m_main_menu_shader->setUniform("time", m_elapsed_time);
    window.draw(m_background, m_main_menu_shader);
    window.draw(m_background_shadow);

    window.draw(m_title);
    window.draw(m_back_button);

    // Scroll View
    const float centre_y = (m_scroll_view.getSize().y / 2.0f) + m_scroll_pos;
    m_scroll_view.setCenter(m_scroll_view.getSize().x / 2.0f, centre_y);
    window.setView(m_scroll_view);

    for (auto& slot : m_save_slots) {
        window.draw(*slot);
    }

    // Reset
    window.setView(*m_camera.getCameraView());
}


// --- Event Handlers ---
void LoadGameState::handleResize(float width, float height) {
    m_camera.setNewCameraView(width, height, width / 2.0f, height / 2.0f);
    m_camera.setCameraZoom(1.0f);

    // Scroll View
    constexpr float viewport_top = 0.2f;
    constexpr float viewport_height = 0.8f;

    m_scroll_view.setSize(width, height * viewport_height);
    m_scroll_view.setViewport(sf::FloatRect(0.0f, viewport_top, 1.0f, viewport_height));

    setupBackgrounds();
    setupTitle();
    setupButtons();
    setupSaveSlots();
}

void LoadGameState::handleKey(sf::Keyboard::Key key, float dt) {}

void LoadGameState::handleMouseButtons(const sf::Event &event) {
    if (!m_context || !m_context->window) return;

    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            if (m_back_button.isHovered()) {
                // Go Back
                m_context->state_manager->popState();
            }

            for (const auto& slot : m_save_slots) {
                if (slot.get()->isPlayHovered()) {
                    LoadData* slot_data = slot.get()->getSlotData();
                    if (slot_data == nullptr) return;

                    std::cout << "Slot " << slot_data->slot_no << " clicked. Loading: " << slot_data->file_name << std::endl;
                    m_context->file_to_load = slot_data->file_name;

                    m_context->state_manager->changeState(std::make_unique<GameState>(m_context));
                }
            }

        }
    }
}

void LoadGameState::handleMouseMove(int x, int y) {

}

void LoadGameState::handleMouseScrolled(float delta) {
    if (m_can_scroll) {
        m_scroll_pos -= delta * m_scroll_speed;

        if (m_scroll_pos < 0.0f) {
            m_scroll_pos = 0.0f;
        }
        else if (m_scroll_pos > m_max_scroll) {
            m_scroll_pos = m_max_scroll;
        }
    }
}

// --- PRIVATE ---
void LoadGameState::setupBackgrounds() {
    auto window_size = m_context->window->getSize();

    // Shader Background
    m_background.setSize(static_cast<sf::Vector2f>(window_size));
    m_main_menu_shader->setUniform("resolution", m_background.getSize());

    // Background Dark
    m_background_shadow.setSize(static_cast<sf::Vector2f>(window_size));
    m_background_shadow.setFillColor(m_background_color);
}

void LoadGameState::setupTitle() {
    m_title.setSize({ 620, 100 });
    m_title.setPosition(
        m_context->window->getSize().x / 2.0f - m_title.getGlobalBounds().width / 2.0f,
        m_title.getGlobalBounds().height / 5.0f
    );

    m_title.setFont(m_context->fonts->getFont("dream-mma"));
    m_title.setCharacterSize(40);
    m_title.setMainColour(UIPalette::title_main_colour);
    m_title.setShadowColour(UIPalette::title_shadow_colour);
    m_title.setShadowEnabled(true);
    m_title.setShadowCount(5);
    m_title.setString("load game");
    m_title.setBackgroundTexture(m_context->textures->getTexture("title-background"));
    m_title.setBackgroundEnabled(true);
    m_title.setCharacterSize(70);
}

void LoadGameState::setupButtons() {
    m_back_button.setSize(m_back_button_size);
    m_back_button.setPosition(Tools::getPositionScaling(*m_context->window, {60, 628}));
    m_back_button.setOutlineColour(UIPalette::button_colour, UIPalette::button_hovered_colour);
    m_back_button.setFillColour(UIPalette::button_background, UIPalette::button_background_hovered);
    m_back_button.setOutlineThickness(5.0f);
    m_back_button.setText("< Back");
    m_back_button.setFont(m_context->fonts->getFont("space-age"));
    m_back_button.setTextColour(UIPalette::button_colour, UIPalette::button_hovered_colour);
    m_back_button.setTextSize(40);
}

void LoadGameState::setupSaveSlots() {
    const auto window = m_context->window;

    m_save_slots.clear();

    float vertical_offset = 50;

    for (auto& data : m_saves) {
        auto slot = std::make_unique<SaveSlot>(sf::Vector2f(500.f, 100.f));

        slot->setOutlineColour(UIPalette::button_colour, UIPalette::button_hovered_colour);
        slot->setFillColour(UIPalette::button_background, UIPalette::button_background_hovered);
        slot->setOutlineThickness(5.0f);
        slot->setPlayTextColour(UIPalette::button_colour, UIPalette::play_button_colour);
        slot->setFont(
            m_context->fonts->getFont("dream-mma"),
            m_context->fonts->getFont("space-age")
        );

        slot->setSlotName("Save Slot " + std::to_string(data.slot_no));
        slot->setDateCreated(data.creation_date);
        slot->setLastPlayed(data.last_played_date);

        slot->setSlotData(&data);

        slot->setPosition(
             static_cast<float>(window->getSize().x) / 2.0f - m_slot_size.x / 2.0f,
              vertical_offset
        );
        vertical_offset += 130.0f;

        m_save_slots.push_back(std::move(slot));
    }

    if (m_save_slots.size() > 4) m_can_scroll = true;

    const float camera_height = m_camera.getCameraView()->getSize().y;
    const float visible_height = camera_height * 0.8f;
    const float total_height = vertical_offset;

    m_max_scroll = total_height - visible_height;

    if (m_max_scroll < 0) {
        m_max_scroll = 0;
        m_can_scroll = false;
    } else {
        m_can_scroll = true;
    }
}

void LoadGameState::loadSaveData() {
    m_saves.clear();
    std::string save_dir = SaveManager::getInstance().getSaveDirectory();
    if (!std::filesystem::exists(save_dir)) return;

    int save_count = 1;
    for (const auto& entry : std::filesystem::directory_iterator(save_dir)) {
        if (entry.is_regular_file() && entry.path().extension() == ".json") {

            auto data = SaveManager::getInstance().loadGame(entry.path().filename().string());

            if (data.has_value()) {
                LoadData load_data;

                load_data.slot_no = save_count;
                load_data.creation_date = data.value().creation_date;
                load_data.last_played_date = data.value().last_played_date;
                load_data.file_name = entry.path().filename().string();

                m_saves.push_back(load_data);
                save_count++;
            }
        }
    }

    std::cout << "[LoadGameState] Loaded " << save_count-1 << " saves" << std::endl;

    setupSaveSlots();
}







