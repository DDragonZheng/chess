#pragma once

#include "TicTacToe.hpp"

class AIPlayer {
public:
    AIPlayer(char aiSymbol, char humanSymbol);
    int chooseMove(const TicTacToe& game);

private:
    int minimax(TicTacToe game, bool maximizingPlayer, int depth);
    int evaluateBoard(const TicTacToe& game, int depth) const;

    char m_aiSymbol;
    char m_humanSymbol;
};
