#include "TicTacToe.hpp"

#include <algorithm>
#include <array>
#include <iostream>

namespace {
constexpr std::array<std::array<int, 3>, 8> WinningLines{{
    {{0, 1, 2}},
    {{3, 4, 5}},
    {{6, 7, 8}},
    {{0, 3, 6}},
    {{1, 4, 7}},
    {{2, 5, 8}},
    {{0, 4, 8}},
    {{2, 4, 6}},
}};
}

TicTacToe::TicTacToe() : m_board{}, m_currentPlayer('X'), m_winner(EmptyCell) {
    reset();
}

void TicTacToe::reset() {
    m_board.fill(EmptyCell);
    m_currentPlayer = 'X';
    m_winner = EmptyCell;
}

bool TicTacToe::makeMove(int index, char symbol) {
    if (symbol != m_currentPlayer || !isValidMove(index)) {
        return false;
    }

    m_board[index] = symbol;

    if (checkWinner(symbol)) {
        m_winner = symbol;
    }

    return true;
}

void TicTacToe::undoMove(int index) {
    if (index >= 0 && index < static_cast<int>(m_board.size())) {
        m_board[index] = EmptyCell;
        m_winner = EmptyCell;
    }
}

bool TicTacToe::isValidMove(int index) const {
    return index >= 0 && index < static_cast<int>(m_board.size()) &&
           m_board[index] == EmptyCell;
}

char TicTacToe::currentPlayer() const {
    return m_currentPlayer;
}

void TicTacToe::switchPlayer() {
    m_currentPlayer = (m_currentPlayer == 'X') ? 'O' : 'X';
}

bool TicTacToe::hasWinner() const {
    return m_winner != EmptyCell;
}

char TicTacToe::winner() const {
    return m_winner;
}

bool TicTacToe::isDraw() const {
    return std::none_of(m_board.begin(), m_board.end(), [](char cell) {
        return cell == EmptyCell;
    }) && !hasWinner();
}

const std::array<char, 9>& TicTacToe::board() const {
    return m_board;
}

std::vector<int> TicTacToe::availableMoves() const {
    std::vector<int> moves;
    for (int index = 0; index < static_cast<int>(m_board.size()); ++index) {
        if (m_board[index] == EmptyCell) {
            moves.push_back(index);
        }
    }
    return moves;
}

void TicTacToe::printBoard() const {
    std::cout << "\n";
    for (int row = 0; row < 3; ++row) {
        if (row > 0) {
            std::cout << "-----------\n";
        }
        for (int col = 0; col < 3; ++col) {
            int index = row * 3 + col;
            char cell = m_board[index];
            char display = (cell == EmptyCell) ? static_cast<char>('1' + index) : cell;
            std::cout << " " << display << " ";
            if (col < 2) {
                std::cout << "|";
            }
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

bool TicTacToe::checkLine(char first, char second, char third) const {
    return first != EmptyCell && first == second && second == third;
}

bool TicTacToe::checkWinner(char symbol) const {
    for (const auto& line : WinningLines) {
        if (checkLine(m_board[line[0]], m_board[line[1]], m_board[line[2]]) &&
            m_board[line[0]] == symbol) {
            return true;
        }
    }
    return false;
}
