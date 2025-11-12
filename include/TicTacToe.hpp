#pragma once

#include <array>
#include <vector>

class TicTacToe {
public:
    static constexpr char EmptyCell = ' ';

    TicTacToe();

    void reset();
    bool makeMove(int index, char symbol);
    void undoMove(int index);
    bool isValidMove(int index) const;

    char currentPlayer() const;
    void switchPlayer();

    bool hasWinner() const;
    char winner() const;
    bool isDraw() const;

    const std::array<char, 9>& board() const;
    std::vector<int> availableMoves() const;

    void printBoard() const;

private:
    bool checkLine(char first, char second, char third) const;
    bool checkWinner(char symbol) const;

    std::array<char, 9> m_board;
    char m_currentPlayer;
    char m_winner;
};
