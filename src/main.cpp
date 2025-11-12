#include "AIPlayer.hpp"
#include "TicTacToe.hpp"

#include <iostream>
#include <limits>

namespace {
int promptMove() {
    while (true) {
        std::cout << "请选择一个位置 (1-9): ";
        int choice;
        if (std::cin >> choice) {
            if (choice >= 1 && choice <= 9) {
                return choice - 1;
            }
            std::cout << "输入无效，请输入 1 到 9 之间的数字。\n";
        } else {
            std::cout << "输入无效，请重新输入。\n";
            std::cin.clear();
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

bool askForRestart() {
    while (true) {
        std::cout << "是否再来一局？(y/n): ";
        char answer;
        if (std::cin >> answer) {
            if (answer == 'y' || answer == 'Y') {
                return true;
            }
            if (answer == 'n' || answer == 'N') {
                return false;
            }
            std::cout << "请输入 y 或 n。\n";
        } else {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}
}

int main() {
    std::cout << "欢迎来到井字棋游戏！\n";
    std::cout << "你是 X，电脑是 O。X 先手。\n";

    TicTacToe game;
    const char humanSymbol = 'X';
    const char aiSymbol = 'O';
    AIPlayer ai(aiSymbol, humanSymbol);

    bool playing = true;
    while (playing) {
        game.printBoard();

        if (game.currentPlayer() == humanSymbol) {
            int move = promptMove();
            if (!game.makeMove(move, humanSymbol)) {
                std::cout << "该位置已被占用或不合法，请重新选择。\n";
                continue;
            }
        } else {
            int move = ai.chooseMove(game);
            std::cout << "电脑选择了位置 " << (move + 1) << "。\n";
            game.makeMove(move, aiSymbol);
        }

        if (game.hasWinner()) {
            game.printBoard();
            if (game.winner() == humanSymbol) {
                std::cout << "恭喜，你赢了！\n";
            } else {
                std::cout << "很遗憾，电脑赢了。\n";
            }

            playing = askForRestart();
            if (playing) {
                game.reset();
            }
            continue;
        }

        if (game.isDraw()) {
            game.printBoard();
            std::cout << "平局！\n";
            playing = askForRestart();
            if (playing) {
                game.reset();
            }
            continue;
        }

        game.switchPlayer();
    }

    std::cout << "感谢游玩！\n";
    return 0;
}
