#include "AIPlayer.hpp"

#include <algorithm>
#include <limits>

AIPlayer::AIPlayer(char aiSymbol, char humanSymbol)
    : m_aiSymbol(aiSymbol), m_humanSymbol(humanSymbol) {}

int AIPlayer::chooseMove(const TicTacToe& game) {
    int bestScore = std::numeric_limits<int>::min();
    int bestMove = -1;

    for (int move : game.availableMoves()) {
        TicTacToe nextState = game;
        if (!nextState.makeMove(move, m_aiSymbol)) {
            continue;
        }

        if (!nextState.hasWinner() && !nextState.isDraw()) {
            nextState.switchPlayer();
        }

        int score = minimax(nextState, false, 1);
        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}

int AIPlayer::minimax(TicTacToe game, bool maximizingPlayer, int depth) {
    if (game.hasWinner() || game.isDraw()) {
        return evaluateBoard(game, depth);
    }

    if (maximizingPlayer) {
        int bestScore = std::numeric_limits<int>::min();
        for (int move : game.availableMoves()) {
            TicTacToe nextState = game;
            if (!nextState.makeMove(move, m_aiSymbol)) {
                continue;
            }
            if (!nextState.hasWinner() && !nextState.isDraw()) {
                nextState.switchPlayer();
            }
            int score = minimax(nextState, false, depth + 1);
            bestScore = std::max(bestScore, score);
        }
        return bestScore;
    }

    int bestScore = std::numeric_limits<int>::max();
    for (int move : game.availableMoves()) {
        TicTacToe nextState = game;
        if (!nextState.makeMove(move, m_humanSymbol)) {
            continue;
        }
        if (!nextState.hasWinner() && !nextState.isDraw()) {
            nextState.switchPlayer();
        }
        int score = minimax(nextState, true, depth + 1);
        bestScore = std::min(bestScore, score);
    }
    return bestScore;
}

int AIPlayer::evaluateBoard(const TicTacToe& game, int depth) const {
    if (game.hasWinner()) {
        if (game.winner() == m_aiSymbol) {
            return 10 - depth;
        }
        if (game.winner() == m_humanSymbol) {
            return depth - 10;
        }
    }
    return 0;
}
