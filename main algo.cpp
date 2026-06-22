// main.cpp
#include "board.h"
#include "minimax.h"
#include "genetic.h"
#include<conio.h>

// ─────────────────────────────────────────────────────────
// GAME LOOP: MINIMAX vs GA
// Minimax = X (player 0)
// GA      = O (player 1)
// ─────────────────────────────────────────────────────────
void playMinimaxVsGA() {
    bitboard[0] = bitboard[1] = 0;
    memset(col_height, 0, sizeof(col_height));
    move_counter = 0;
    zobrist_key = 0;
    memset(TT, 0, sizeof(TT));

    char board[ROWS][COLS];
    clearBoard(board);

    while (true) {
        system("cls");
        printtable(board);

        if (move_counter == ROWS * COLS) { cout << "Draw!\n"; break; }
        if (checkWin(board, 'X')) { cout << "Minimax (X) WINS!\n"; break; }
        if (checkWin(board, 'O')) { cout << "GA (O) WINS!\n";      break; }

        int col;

        if (move_counter % 2 == 0) {
            cout << "Minimax{X} turn .. (press Enter to continue)\n";
            (void)_getch();
            col = get_best_move(board);
            int r = getDropRow(board, col);
            board[r][col] = 'X';
            make_move(0, col);
        }
        else {
            cout << "GA turn... (press Enter to continue)\n";
            (void)_getch;
            col = getBestMoveByGA(board);
            int r = getDropRow(board, col);
            board[r][col] = 'O';
            syncCharToBitboard(board, bitboard, col_height, move_counter);
            zobrist_key = 0;
            for (int c = 0; c < COLS; c++)
                for (int row = 0; row < col_height[c]; row++)
                {
                    int player = (board[ROWS - 1 - row][c] == 'X') ? 0 : 1;
                    zobrist_key ^= zobrist_table[player][row][c];
                }
        }
    }

    system("pause");
}

// ─────────────────────────────────────────────────────────
// GAME LOOP: HUMAN vs MINIMAX
// Human = X, Minimax = O
// ─────────────────────────────────────────────────────────
void playHumanVsMinimax(bool debugMode) {
    minimaxDebugMode = debugMode;

    bitboard[0] = bitboard[1] = 0;
    memset(col_height, 0, sizeof(col_height));
    move_counter = 0;
    zobrist_key = 0;
    memset(TT, 0, sizeof(TT));

    char board[ROWS][COLS];
    clearBoard(board);

    while (true) {
        
        if (!minimaxDebugMode) {
            system("cls");
        }

        printtable(board, minimaxDebugMode,
            "Your turn", nodes_count, tt_hits);

        if (move_counter == ROWS * COLS) { cout << "Draw!\n"; break; }

        int col;

        if (move_counter % 2 == 0) {
            // Human turn (X)
            char input;
            cout << "Your move (a-g): ";
            cin >> input;
            col = tolower(input) - 'a';
            if (col < 0 || col >= COLS || !is_legal(col)) continue;

            int r = getDropRow(board, col);
            board[r][col] = 'X';
            make_move(0, col);
        }
        else {
            // Minimax turn (O)
            col = get_best_move(board);

            int r = getDropRow(board, col);
            board[r][col] = 'O';
            make_move(1, col);
        }

        system("cls");
        // ← and here after every move
        printtable(board, minimaxDebugMode,
            "Minimax played col " + string(1, (char)('a' + col)),
            nodes_count, tt_hits);

        if (checkWin(board, 'X')) { cout << "You WIN!\n";      break; }
        if (checkWin(board, 'O')) { cout << "Minimax WINS!\n"; break; }
        if (boardFull(board)) { cout << "Draw!\n";         break; }
    }

    system("pause");
}

// ─────────────────────────────────────────────────────────
// GAME LOOP: HUMAN vs GA
// Human = X, GA = O
// ─────────────────────────────────────────────────────────
void playHumanVsGA(bool debugMode) {
    gaDebugMode = debugMode;

    char board[ROWS][COLS];
    clearBoard(board);
    int turn = 0;

    while (turn < ROWS * COLS) 
    {
        if (!gaDebugMode) {
            system("cls");
        }
        printtable(board);

        int col;

        if (turn % 2 == 0) {
            // Human turn (X)
            char input;
            cout << "Your move (a-g): ";
            cin >> input;
            col = tolower(input) - 'a';
            if (col < 0 || col >= COLS || getDropRow(board, col) == -1) {
                cout << "Invalid move.\n"; continue;
            }
        }
        else {
            // GA turn (O)
            cout << "GA is thinking...\n";
            col = getBestMoveByGA(board);
        }

        int row = getDropRow(board, col);
        char piece = (turn % 2 == 0) ? 'X' : 'O';
        board[row][col] = piece;

        if (checkWin(board, piece)) {
            system("cls");
            printtable(board);
            cout << (piece == 'X' ? "You WIN!\n" : "GA WINS!\n");
            break;
        }
        if (boardFull(board)) {
            system("cls");
            printtable(board);
            cout << "Draw!\n";
            break;
        }
        turn++;
    }

    system("pause");
}

// ─────────────────────────────────────────────────────────
// MAIN
// ─────────────────────────────────────────────────────────
int main() {
    srand((unsigned)time(0));
    init_zobrist();

    bool gaDebug = false;
    bool minimaxDebug = false;

    int choice;
    while (true) {
        showMainMenu();
        cout << "Selection: ";

        if (cin >> choice) {

            if (choice == 1) playMinimaxVsGA();
            else if (choice == 2) playHumanVsMinimax(minimaxDebug);
            else if (choice == 3) playHumanVsGA(gaDebug);
            else if (choice == 4) showOptionsMenu(gaDebug, minimaxDebug);
            else if (choice == 5) break;
        }
        else
        {
            cout << "invalid";
            break;
        }

        
    }

    return 0;
}