#include "Player.h"
#include <iostream>
#include <limits>

Player::Player(CellState mark) : mark_(mark) {}

CellState Player::getMark() const {
    return mark_;
}

HumanPlayer::HumanPlayer(CellState mark) : Player(mark) {}

std::pair<int, int> HumanPlayer::play(const Board& board) {
        int row, col;
        while (true) {
            std::cout << "请输入落子行 列（空格分隔，0~2）：";
            if (!(std::cin >> row >> col)) {
                // 输入非数字，清空错误流
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "输入格式错误，请输入两个数字！\n";
                continue;
            }
            // 清空剩余换行
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            // 校验坐标合法且格子为空
            if (board.isInside(row, col) && board.isEmpty(row, col)) {
                return { row, col };
            }
            else {
                std::cout << "坐标超出范围或该位置已有棋子，请重新输入！\n";
            }
        }
    

    // TODO 2：
    // 1. 从命令行输入 row 和 col
    // 2. 如果输入非法，需要清理输入流
    // 3. 返回玩家输入的坐标

    return { -1, -1 };
}

AIPlayer::AIPlayer(CellState mark) : Player(mark) {}

std::pair<int, int> AIPlayer::play(const Board& board) {
   
        // 简单 AI：从左到右、从上到下寻找第一个空格
        for (int r = 0; r < BOARD_SIZE; ++r) {
            for (int c = 0; c < BOARD_SIZE; ++c) {
                if (board.isEmpty(r, c)) {
                    return { r, c };
                }
            }
        }
        // 棋盘已满，理论不会走到这里
        return { -1, -1 };
    
    // TODO 3：
    // 简单 AI：从左到右、从上到下寻找第一个空格

 
}