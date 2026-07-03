#include "GameController.h"
#include <iostream>

GameController::GameController(GameMode mode)
    : game_(mode) {}

void GameController::run() {
    while (!game_.isGameOver()) {
        view_.draw(game_);
        handleTurn();
    }

    view_.draw(game_);
}

void GameController::handleTurn() {
        std::pair<int, int> pos;
        CellState cur = game_.getCurrentPlayer();
        GameMode mode = game_.getMode();

        // 根据模式和当前玩家选择对应玩家对象
        if (mode == GameMode::HumanVsHuman) {
            // 双人对战：X、O均为人类
            if (cur == CellState::X) {
                pos = game_.getHumanX().play(game_.getBoard());
            }
            else {
                pos = game_.getHumanO().play(game_.getBoard());
            }
        }
        else {
            // 人机对战：X人类，O AI
            if (cur == CellState::X) {
                pos = game_.getHumanX().play(game_.getBoard());
            }
            else {
                pos = game_.getAIPlayer().play(game_.getBoard());
            }
        }

        int r = pos.first;
        int c = pos.second;
        bool ok = game_.makeMove(r, c);
        // 落子失败则重新执行本回合
        if (!ok) {
            std::cout << "落子失败，请重新操作！\n";
            handleTurn();
        }
    
    // TODO 6：
    // 1. 根据当前玩家和游戏模式，选择 HumanPlayer 或 AIPlayer
    // 2. 调用 play 获取坐标
    // 3. 调用 game_.makeMove(row, col)
    // 4. 如果落子失败，提示重新输入
}