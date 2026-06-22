#pragma once
// board.h
#ifndef BOARD_H
#define BOARD_H

#include <iostream>
#include <string>
#include <windows.h>
#include <cstring>
#include <algorithm>
#include <iomanip>

using namespace std;

// ─────────────────────────────────────────────────────────
// CONSTANTS
// ─────────────────────────────────────────────────────────
const int ROWS = 6;
const int COLS = 7;

int centerOut[COLS] = { 3, 2, 4, 1, 5, 0, 6 };

struct MoveData { int score; bool evaluated; }

column_math[COLS];

// ─────────────────────────────────────────────────────────
// MENU
// ─────────────────────────────────────────────────────────
void showMainMenu() {
    system("CLS");
    cout << endl;
    cout << setw(70) << "============================" << endl;
    cout << setw(50) << " " << "Connect Four" << endl;
    cout << setw(70) << "============================" << endl;
    cout << endl;
    cout << setw(62) << "1. Minimax  vs  GA" << endl;
    cout << setw(67) << "2. Human    vs  Minimax" << endl;
    cout << setw(62) << "3. Human    vs  GA" << endl;
    cout << setw(54) << "4. Options" << endl;
    cout << setw(51) << "5. Quit" << endl;
    cout << endl;
}

void showOptionsMenu(bool& gaDebug, bool& minimaxDebug) {
    int choice;
    while (true) {
        system("CLS");
        cout << endl;
        cout << setw(70) << "============================" << endl;
        cout << setw(50) << " " << "Options" << endl;
        cout << setw(70) << "============================" << endl;
        cout << endl;
        cout << setw(60) << "1. GA Debug Print    [ ";
        cout << (gaDebug ? "ON " : "OFF") << " ]" << endl;
        cout << setw(60) << "2. Minimax Debug     [ ";
        cout << (minimaxDebug ? "ON " : "OFF") << " ]" << endl;
        cout << setw(50) << "3. Back" << endl;
        cout << endl;
        cout << "Selection: ";
        cin >> choice;

        if (choice == 1) gaDebug = !gaDebug;
        else if (choice == 2) minimaxDebug = !minimaxDebug;
        else if (choice == 3) break;
    }
}

// ─────────────────────────────────────────────────────────
// BOARD PRINT
// ─────────────────────────────────────────────────────────
void printtable(char mat[ROWS][COLS], bool showScores = false,
    string status = "", long long nodes = 0,
    long long ttHits = 0, int color1 = 4, int color2 = 1) {

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    cout << endl << "{ a }{ b }{ c }{ d }{ e }{ f }{ g }" << endl;

    for (int i = 0; i < ROWS; i++) {
        cout << "-----------------------------------" << endl;
        for (int j = 0; j < COLS; j++) {
            cout << "| ";
            if (mat[i][j] == 'X') {
                SetConsoleTextAttribute(hConsole, color1);
                cout << mat[i][j];
                SetConsoleTextAttribute(hConsole, 7);
            }
            else if (mat[i][j] == 'O') {
                SetConsoleTextAttribute(hConsole, color2);
                cout << mat[i][j];
                SetConsoleTextAttribute(hConsole, 7);
            }
            else {
                cout << mat[i][j];
            }
            cout << " |";
        }
        cout << " {" << i + 1 << "}" << endl;
        if (i == ROWS - 1)
            cout << "-----------------------------------" << endl;
    }

    // Minimax scores — only if ON
    if (showScores) {
        cout << " ";  // left padding to match "| X |" board alignment
        for (int i = 0; i < COLS; i++) {
            if (column_math[i].evaluated) {
                int s = column_math[i].score;
                if (s > 500000) { SetConsoleTextAttribute(hConsole, 10); cout << " WIN "; }
                else if (s < -500000) { SetConsoleTextAttribute(hConsole, 12); cout << "LOSS "; }
                else { cout << setw(4) << s << " "; }
                SetConsoleTextAttribute(hConsole, 7);
            }
            else cout << "  ?  ";
        }
        cout << "\n";
        cout << "[Nodes: " << nodes << " | TT Hits: " << ttHits << "]\n";
        if (!status.empty())
            cout << "[STATUS]: " << status << "\n";
    }

    cout << endl;
}

// ─────────────────────────────────────────────────────────
// BOARD FUNCTIONS
// ─────────────────────────────────────────────────────────
void clearBoard(char board[ROWS][COLS]) {
    memset(board, ' ', sizeof(char) * ROWS * COLS);
}

int getDropRow(char board[ROWS][COLS], int col) 
{
    for (int r = ROWS - 1; r >= 0; r--)
    {
        if (board[r][col] == ' ') return r;
    }
    return -1;
}

bool boardFull(char board[ROWS][COLS]) {
    for (int c = 0; c < COLS; c++)
    {
        if (board[0][c] == ' ') return false;
    }
       
    return true;
}

bool checkWin(char board[ROWS][COLS], char piece) {
    // Horizontal
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c <= COLS - 4; c++)
            if (board[r][c] == piece && board[r][c + 1] == piece &&
                board[r][c + 2] == piece && board[r][c + 3] == piece) return true;
    // Vertical
    for (int c = 0; c < COLS; c++)
        for (int r = 0; r <= ROWS - 4; r++)
            if (board[r][c] == piece && board[r + 1][c] == piece &&
                board[r + 2][c] == piece && board[r + 3][c] == piece) return true;
    // Diagonal down-right
    for (int r = 0; r <= ROWS - 4; r++)
        for (int c = 0; c <= COLS - 4; c++)
            if (board[r][c] == piece && board[r + 1][c + 1] == piece &&
                board[r + 2][c + 2] == piece && board[r + 3][c + 3] == piece) return true;
    // Diagonal up-right
    for (int r = 3; r < ROWS; r++)
        for (int c = 0; c <= COLS - 4; c++)
            if (board[r][c] == piece && board[r - 1][c + 1] == piece &&
                board[r - 2][c + 2] == piece && board[r - 3][c + 3] == piece) return true;
    return false;
}

int maxConnected(char board[ROWS][COLS], int row, int col, char piece) {
    int dr[4] = { 0, 1,  1, -1 };
    int dc[4] = { 1, 0,  1,  1 };
    int best = 1;
    for (int d = 0; d < 4; d++) {
        int count = 1;
        for (int k = 1; k < 4; k++) {
            int r = row + k * dr[d], c = col + k * dc[d];
            if (r < 0 || r >= ROWS || c < 0 || c >= COLS || board[r][c] != piece) break;
            count++;
        }
        for (int k = 1; k < 4; k++) {
            int r = row - k * dr[d], c = col - k * dc[d];
            if (r < 0 || r >= ROWS || c < 0 || c >= COLS || board[r][c] != piece) break;
            count++;
        }
        best = max(best, count);
    }
    return best;
}

// ─────────────────────────────────────────────────────────
// SYNC: char board -> minimax bitboard state
// Used in vs mode so minimax can read the shared board
// ─────────────────────────────────────────────────────────
void syncCharToBitboard(char board[ROWS][COLS],unsigned long long bitboard[2],int col_height[COLS],int& move_counter) {
    bitboard[0] = bitboard[1] = 0;
    move_counter = 0;
    memset(col_height, 0, sizeof(int) * COLS);

    for (int c = 0; c < COLS; c++) {
        for (int r = ROWS - 1; r >= 0; r--) {
            if (board[r][c] != ' ') {
                int bitRow = (ROWS - 1) - r;
                unsigned long long mask = 1ULL << (c * 7 + bitRow);
                int player = (board[r][c] == 'X') ? 0 : 1;
                bitboard[player] |= mask;
                col_height[c]++;
                move_counter++;
            }
        }
    }
}

#endif