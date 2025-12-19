#pragma once
#include <SFML/Graphics.hpp>
#include "GameState.h"
#include "AssetManager.h"
#include "GameTypes.h"
#include "WallSpriteSheet.h"
#include "StairsSpriteSheet.h"
#include "GameRenderer.h"
#include "AudioManager.h"
#include <string>

// Lớp GameLoop chạy vòng lặp chính của game
// quản lý cửa sổ game, xử lý event, cập nhật trạng thái và vẽ
class GameLoop {
public:
    GameLoop(std::string mapName, GameState& state, AssetManager& assets, AudioManager& audio, sf::RenderWindow& windowRef);
    void run(); // Hàm chính để bắt đầu và chạy vòng lặp game
    bool isRestartRequested() const { return m_restartRequested; }
    bool isNextLevelRequested() const { return m_nextLevelRequested; }
    bool isReturnToLevelSelectRequested() const { return m_returnToLevelSelect; }

private:
    GameState& gameState;
    AssetManager& assetManager;

    // Các thành phần của SFML
    AudioManager& audio;
    sf::RenderWindow& m_window; // Cửa sổ game
    sf::Clock clock;            // Đồng hồ để đo thời gian giữa các frame (delta time)

    // Biến trạng thái của game
    TurnState currentTurn;      // Lưu trữ lượt chơi hiện tại
    bool isGameOver;            // Flag báo hiệu game đã kết thúc hay chưa
    Difficulty m_difficulty;    // Lưu độ khó của màn chơi
    sf::Time gameOverTimer;
    bool m_gameFinished;

    bool m_returnToLevelSelect = false; // Cờ báo hiệu về Level Select
    sf::Sprite m_menuButtonSprite;      // Nút Menu

    // biến menu
    bool m_isPaused;
    bool m_restartRequested;
    bool m_showGameOverMenu;
    bool m_playerWon;

    // biến Next Level
    bool m_nextLevelRequested;      // Người chơi có bấm Next không?
    bool m_hasNextLevel;            // Map tiếp theo có tồn tại không?
    std::string m_currentMapName;   // Lưu tên map hiện tại

    sf::Font m_font;
    sf::Text m_pauseTitleText;
    sf::Text m_winText;
    sf::Text m_loseText;

    int m_starRating = 0;   // Lưu số sao đạt được (0-3)
    sf::Text m_starText;    // Text để hiển thị sao

    // Sprite
    sf::Sprite m_pauseBgSprite;
    sf::Sprite m_resumeButtonSprite;
    sf::Sprite m_restartButtonSprite;
    sf::Sprite m_quitButtonSprite;
    sf::Sprite m_nextButtonSprite;
    sf::Sprite m_saveButtonSprite;

    // Hàm hỗ trợ
    void initMenus();
    void handlePauseEvents(const sf::Event& event);
    void handleGameOverEvents(const sf::Event& event);
    void drawPauseMenu();
    void drawGameOverMenu();

    // Các đối tượng đồ họa
    WallSpriteSheet m_wallSprites;
    StairsSpriteSheet m_stairSprites;
    GameRenderer m_renderer;

    void handleEvents();        // Xử lý input từ người dùng
    void handleWindowEvents(const sf::Event& event);    // quản lý đóng cửa sổ
    void handleMouseEvents(const sf::Event& event);     // xử lý click chuột trái
    void handleKeyboardEvents(const sf::Event& event);  // xử lý bàn phím
    void update(sf::Time dt);   // Cập nhật toàn bộ logic game
    void draw();                // Vẽ lại mọi thứ lên cửa sổ
};