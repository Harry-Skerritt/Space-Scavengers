cmake_minimum_required(VERSION 3.16)
project(TopDownSFML)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)

include(FetchContent)   # Allows fetching content remotely at configure time

#---- Fetch SFML, only works if you have git installed on your machine ----#
FetchContent_Declare(   # Fetches SFML from github and puts it in the build directory
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 69ea0cd863aed1d4092b970b676924a716ff718b    # Makes sure to fetch SFML version 2.6.1
)

FetchContent_MakeAvailable(SFML)    # Makes sure SFML and its dependencies are avaiable for the project

#---- Fetch nlohamann json ----#
FetchContent_Declare(
        nlohmann_json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG v3.11.2
)

FetchContent_MakeAvailable(nlohmann_json)

#---- File management & .exe creation ----#

set(SOURCE_FILES
        src/main.cpp
        src/Game.cpp
        src/Game.h

        src/World/Tilemap/TileMap.h
        src/World/Tilemap/TileMap.cpp
        src/World/Tilemap/Tiles.h
        src/World/Tileset/Tileset.h
        src/World/Tileset/Tileset.cpp
        src/World/Procedural/ProceduralGenerator.h
        src/World/Procedural/ProceduralGenerator.cpp
        src/World/Procedural/Biomes.h
        src/World/Camera.h
        src/World/Camera.cpp

        src/Managers/StateManager/State.h
        src/Managers/StateManager/StateManager.h
        src/Managers/StateManager/StateManager.cpp
        src/Managers/TextureManager/TextureManager.h
        src/Managers/TextureManager/TextureManager.cpp
        src/Managers/SaveManager/SaveManager.h
        src/Managers/SaveManager/SaveManager.cpp
        src/Managers/SaveManager/SaveData.h
        src/Managers/FontManager/FontManager.h
        src/Managers/FontManager/FontManager.cpp
        src/Managers/ShaderManager/ShaderManager.h
        src/Managers/ShaderManager/ShaderManager.cpp
        src/Managers/EnemyManager/EnemyManager.h
        src/Managers/EnemyManager/EnemyManager.cpp
        src/Managers/EnemyManager/EnemyData.h
        src/Managers/CollectableManager/CollectableManager.h
        src/Managers/CollectableManager/CollectableManager.cpp
        src/Managers/CollectableManager/CollectableData.h
        src/Managers/AudioManager/AudioManager.h
        src/Managers/AudioManager/AudioManager.cpp
        src/Managers/SharedContext.h

        src/States/GameState/GameState.h
        src/States/GameState/GameState.cpp
        src/States/MainMenuState/MainMenuState.h
        src/States/MainMenuState/MainMenuState.cpp
        src/States/LoadGameState/LoadGameState.h
        src/States/LoadGameState/LoadGameState.cpp
        src/States/PauseMenuState/PauseMenuState.h
        src/States/PauseMenuState/PauseMenuState.cpp
        src/States/GameOverState/GameOverState.h
        src/States/GameOverState/GameOverState.cpp
        src/States/GameWinState/GameWinState.h
        src/States/GameWinState/GameWinState.cpp

        src/GameObjects/Base/GameObject.h
        src/GameObjects/Base/GameObject.cpp
        src/GameObjects/Pathfinding/Pathfinding.cpp
        src/GameObjects/Pathfinding/Pathfinding.h
        src/GameObjects/Base/Animations/Animator/Animator.h
        src/GameObjects/Base/Animations/Animator/Animator.cpp
        src/GameObjects/Base/Animations/AnimatedObject.h
        src/GameObjects/Base/Animations/AnimatedObject.cpp
        src/GameObjects/Player/Player.h
        src/GameObjects/Player/Player.cpp
        src/GameObjects/Cursor/Cursor.h
        src/GameObjects/Cursor/Cursor.cpp
        src/GameObjects/Collectables/Base/Collectable.h
        src/GameObjects/Collectables/Base/Collectable.cpp
        src/GameObjects/Collectables/OxygenTank/OxygenTank.h
        src/GameObjects/Collectables/OxygenTank/OxygenTank.cpp
        src/GameObjects/Collectables/MedPack/MedPack.h
        src/GameObjects/Collectables/MedPack/MedPack.cpp
        src/GameObjects/Collectables/AmmoPickup/AmmoPickup.h
        src/GameObjects/Collectables/AmmoPickup/AmmoPickup.cpp
        src/GameObjects/Collectables/ShipParts/ShipParts.h
        src/GameObjects/Collectables/ShipParts/ShipParts.cpp
        src/GameObjects/Bullet/Bullet.h
        src/GameObjects/Bullet/Bullet.cpp
        src/GameObjects/Enemies/Base/EnemyObject.h
        src/GameObjects/Enemies/Base/EnemyObject.cpp
        src/GameObjects/Enemies/AlienEnemy/AlienEnemy.h
        src/GameObjects/Enemies/AlienEnemy/AlienEnemy.cpp
        src/GameObjects/Enemies/MartianEnemy/MartianEnemy.h
        src/GameObjects/Enemies/MartianEnemy/MartianEnemy.cpp

        src/UI/UIColourPalette.h
        src/UI/Base/UIElement.h
        src/UI/Base/UIElement.cpp
        src/UI/MenuButton/MenuButton.h
        src/UI/MenuButton/MenuButton.cpp
        src/UI/SaveSlot/SaveSlot.h
        src/UI/SaveSlot/SaveSlot.cpp
        src/UI/TitleText/TitleText.h
        src/UI/TitleText/TitleText.cpp
        src/UI/UIBar/UIBar.h
        src/UI/UIBar/UIBar.cpp
        src/UI/FeedbackFade/VignetteFade.h
        src/UI/FeedbackFade/VignetteFade.cpp
        src/UI/ItemSlot/ItemSlot.h
        src/UI/ItemSlot/ItemSlot.cpp
        src/UI/NotificationFeed/NotificationFeed.h
        src/UI/NotificationFeed/NotificationFeed.cpp

)  # Sets variable SOURCE_FILES to hold names & locations of files that need to be compiled into the application
add_executable(TopDownSFML ${SOURCE_FILES})  # Names the application and tells compiler which source files to use


target_link_libraries(TopDownSFML PRIVATE sfml-graphics sfml-window sfml-system sfml-network sfml-audio nlohmann_json::nlohmann_json) # Links the SFML libraries we need to our application
target_compile_features(TopDownSFML PRIVATE cxx_std_20)  # Defines which standard of C++ the compiler should use

if(WIN32)
    add_custom_command(
        TARGET TopDownSFML
        COMMENT "Copy OpenAL DLL to build directory so app can have sound"
        PRE_BUILD COMMAND ${CMAKE_COMMAND} -E copy ${SFML_SOURCE_DIR}/extlibs/bin/$<IF:$<EQUAL:${CMAKE_SIZEOF_VOID_P},8>,x64,x86>/openal32.dll $<TARGET_FILE_DIR:TopDownSFML>
        VERBATIM)

elseif (APPLE)
    target_link_options(TopDownSFML PRIVATE "-F${SFML_SOURCE_DIR}/extlibs/libs-osx/Frameworks")
    target_link_libraries(TopDownSFML PRIVATE "-framework OpenAL")
    set_target_properties(TopDownSFML PROPERTIES
            INSTALL_RPATH "${SFML_SOURCE_DIR}/extlibs/libs-osx/Frameworks"
    )
endif()

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/Data/ DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/Data/)  # Copies data from source directory to build directory (so the executable can access it)

