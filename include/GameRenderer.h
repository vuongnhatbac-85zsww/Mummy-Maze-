#pragma once
#include <SFML/Graphics.hpp>
#include "GameState.h"
#include "AssetManager.h"
#include "WallSpriteSheet.h"
#include "StairsSpriteSheet.h"

class GameRenderer {
public:
    GameRenderer(AssetManager& assets, WallSpriteSheet& walls, StairsSpriteSheet& stairs);

    // Hàm gọi 1 lần lúc bắt đầu game để tạo lưới mê cung
    void initMazeMesh(const GameState& gameState);

    void drawGame(sf::RenderWindow& window, GameState& gameState);

    // hàm lấy vùng bấm
    sf::FloatRect getUndoButtonBounds() const;

private:
    AssetManager& assetManager;
    WallSpriteSheet& wallSprites;
    StairsSpriteSheet& stairSprites;

    // Biến tối ưu hóa
    sf::VertexArray m_wallMesh; // Mảng chứa toàn bộ tường

    sf::Font m_font;      // Font chữ
    sf::Text m_stepText;  // Text để hiển thị số bước

    // Undo
    sf::Sprite m_undoButtonSprite;

    // Hàm vẽ
    void drawBackdropAndFloor(sf::RenderWindow& window, const GameState& gameState);
    void drawWalls(sf::RenderWindow& window);

    // Vẽ chìa khóa, cổng, cầu thang, bẫy, nhân vật
    void drawKey(sf::RenderWindow& window, const GameState& gameState);
    void drawGate(sf::RenderWindow& window, const GameState& gameState);
    void drawStairs(sf::RenderWindow& window, const GameState& gameState);
    void drawTrap(sf::RenderWindow& window, const GameState& gameState);
    void drawCharacters(sf::RenderWindow& window, const GameState& gameState);
};