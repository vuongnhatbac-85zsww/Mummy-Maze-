#include <SFML/Graphics.hpp>
#include "AssetManager.h"
#include "AudioManager.h"
#include "GameState.h"
#include "GameLoop.h"
#include "MainMenu.h"
#include "LevelSelect.h"
#include "AppTypes.h"
#include "GameLogic.h"
#include <string>
#include <iostream>
#include <memory>

int main() {
    // 1. Tạo cửa sổ với kích thước LỚN HƠN (nhân với hệ số scale)
    sf::RenderWindow window(sf::VideoMode(GAME_WIDTH * WINDOW_SCALE, GAME_HEIGHT * WINDOW_SCALE), "Mummy Maze");
    window.setFramerateLimit(60);

    // 2. Tạo một View (Camera) với kích thước GỐC
    // Điều này sẽ khiến nội dung 494x480 tự động giãn ra để lấp đầy cửa sổ lớn
    sf::View gameView(sf::FloatRect(0.f, 0.f, (float)GAME_WIDTH, (float)GAME_HEIGHT));
    window.setView(gameView);

    sf::Image icon;
    if (icon.loadFromFile("assets/images/icon.png")) {
        // Hàm setIcon yêu cầu: chiều rộng, chiều cao, và mảng pixel
        window.setIcon(icon.getSize().x, icon.getSize().y, icon.getPixelsPtr());
    }

    AssetManager assetManager;
    AudioManager audio;
    if (!audio.load()) {
        std::cerr << "Loi: Khong the load am thanh!" << std::endl;
    }

    // 2. Tạo màn hình
    MainMenu mainMenu(assetManager, audio);
    LevelSelect levelSelect(assetManager, audio);

    AppState currentState = AppState::MainMenu;
    std::string selectedMap = "";

    bool isLoadingFromSave = false; // Cờ kiểm tra xem có phải đang load game không

    // 3. Vòng lặp tổng
    while (window.isOpen()) {

        // Xử lý sự kiện chung (Close window)
        sf::Event event;
        // Lưu ý: Ta chỉ pollEvent để check đóng cửa sổ hoặc xử lý cho Menu/LevelSelect
        // Khi vào InGame, GameLoop sẽ tự quản lý pollEvent của nó.

        // state machine
        switch (currentState) {
            case AppState::MainMenu:
                while (window.pollEvent(event)) {
                    if (event.type == sf::Event::Closed) window.close();
                    mainMenu.handleEvent(event, currentState, window);

                    // Kiểm tra nếu bấm Continue ở Main Menu
                    if (mainMenu.isContinueSelected()) {
                        isLoadingFromSave = true;       // Đánh dấu là muốn Load Game
                        mainMenu.resetContinueFlag();   // Reset cờ trong menu để dùng cho lần sau
                    }
                }
                break;

            case AppState::LevelSelect:
                while (window.pollEvent(event)) {
                    if (event.type == sf::Event::Closed) window.close();
                    levelSelect.handleEvent(event, currentState, selectedMap, window);
                }
                break;

            case AppState::InGame:
                // Không xử lý event ở đây, GameLoop sẽ lo
                break;

            case AppState::Exiting:
                window.close();
                break;
        }

        if (currentState == AppState::Exiting) {
            window.close();
            continue;
        }

        // Vẽ màn hình (Chỉ vẽ cho Menu và LevelSelect, InGame tự vẽ)
        if (currentState != AppState::InGame) {
            window.clear();
            if (currentState == AppState::MainMenu) {
                mainMenu.draw(window);
            } else if (currentState == AppState::LevelSelect) {
                levelSelect.draw(window);
            }
            window.display();
        }

        // logic chuyển vào game
        if (currentState == AppState::InGame) {

            std::unique_ptr<GameState> gameStatePtr;

            if (isLoadingFromSave) {
                // TRƯỜNG HỢP 1: LOAD GAME TỪ FILE
                std::cout << "Dang load game tu file save..." << std::endl;
                std::string loadedMapName;

                // Hàm GameLogic::loadGameProgress sẽ:
                // 1. Đọc file
                // 2. Tạo mới GameState và trả về qua con trỏ gameStatePtr
                // 3. Cập nhật vị trí nhân vật, quái vật...
                bool success = GameLogic::loadGameProgress(gameStatePtr, loadedMapName, assetManager);

                if (success) {
                    selectedMap = loadedMapName; // Cập nhật tên map để dùng cho logic restart nếu cần
                    isLoadingFromSave = false;   // Đã load xong, reset cờ
                } else {
                    std::cerr << "Loi load game! Quay ve menu." << std::endl;
                    currentState = AppState::MainMenu;
                    isLoadingFromSave = false;
                    continue; // Bỏ qua lượt này, quay lại vòng lặp
                }
            }
            else {
                // TH2: New Game (Chơi từ Level Select hoặc Next Level)
                // Tự tạo mới GameState như bình thường
                gameStatePtr = std::make_unique<GameState>(selectedMap, assetManager);
            }

            // Khởi tạo GameLoop với con trỏ gameStatePtr
            GameLoop loop(selectedMap, *gameStatePtr, assetManager, audio, window);

            // Chạy vòng lặp game (Blocking)
            loop.run();
            audio.stopMusic();

            // Xử lý sau khi game kết thúc (Thắng/Thua/Pause/Exit)
            // 1. Chơi lại (Restart)
            if (loop.isRestartRequested()) {
                // Giữ nguyên trạng thái InGame, vòng lặp sau sẽ tạo loop mới
                currentState = AppState::InGame;
            }

            // 2. Màn tiếp theo (Next Level)
            else if (loop.isNextLevelRequested()) {
                size_t lastUnderscore = selectedMap.find_last_of('_');
                size_t dotTxt = selectedMap.find(".txt");

                bool conversionSuccess = false;

                if (lastUnderscore != std::string::npos && dotTxt != std::string::npos) {
                    try {
                        // Tách phần đầu: "map6_"
                        std::string prefix = selectedMap.substr(0, lastUnderscore + 1);
                        // Tách phần số: "1"
                        std::string numStr = selectedMap.substr(lastUnderscore + 1, dotTxt - lastUnderscore - 1);

                        // Chuyển chuỗi sang số và cộng 1
                        int currentNum = std::stoi(numStr);
                        int nextNum = currentNum + 1;

                        // Tạo tên map mới
                        std::string nextMapName = prefix + std::to_string(nextNum) + ".txt";

                        // Cập nhật và giữ trạng thái InGame
                        selectedMap = nextMapName;
                        currentState = AppState::InGame; // Đảm bảo vẫn ở trong game
                        conversionSuccess = true;

                        printf("Chuyen sang map: %s\n", nextMapName.c_str());

                    } catch (...) {
                        // Nếu lỗi stoi
                        conversionSuccess = false;
                    }
                }

                // Nếu có lỗi bất kỳ (không parse được tên file), về Menu
                if (!conversionSuccess) {
                    printf("Loi: Khong the xac dinh map tiep theo tu: %s\n", selectedMap.c_str());
                    currentState = AppState::MainMenu;
                }

            }

            // 3. Level Select (Về chọn màn)
            else if (loop.isReturnToLevelSelectRequested()) {
                currentState = AppState::LevelSelect;
                selectedMap = "";
            }

            // 4. Mặc định: Về Main Menu (Quit/Win/Lose mà không chọn gì khác)
            else {
                currentState = AppState::MainMenu;
            }
        }
    }

    return 0;
}