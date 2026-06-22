#pragma once
#ifndef MINIMAX_H
#define MINIMAX_H

#include "board.h"

const int DEPTH_LIMIT = 16;
bool minimaxDebugMode = false;

enum TTFlag : uint8_t { EXACT, LOWERBOUND, UPPERBOUND };

struct Entry {
    unsigned long long key;
    int    value;
    int8_t depth;
    int8_t best_move;
    TTFlag flag;
};

const int TABLE_SIZE = 1 << 23;
const int TABLE_MASK = TABLE_SIZE - 1;
Entry TT[TABLE_SIZE];

unsigned long long bitboard[2] = { 0, 0 };
int    col_height[COLS] = { 0 };
int    move_counter = 0;
unsigned long long zobrist_key = 0;

long long nodes_count = 0;
long long tt_hits = 0;

const int search_order[COLS] = { 3, 2, 4, 1, 5, 0, 6 };

unsigned long long zobrist_table[2][ROWS][COLS];

void init_zobrist() {
    unsigned long long s = 0xBEEF600DCAFE1234ULL;
    auto next = [&]() -> unsigned long long {
        s ^= s >> 12; s ^= s << 25; s ^= s >> 27;
        return s * 0x2545F4914F6CDD1DULL;
        };
    for (int p = 0; p < 2; p++)
        for (int r = 0; r < ROWS; r++)
            for (int c = 0; c < COLS; c++)
                zobrist_table[p][r][c] = next();
}

bool has_won(unsigned long long b) {
    unsigned long long t;
    t = b & (b >> 7); if (t & (t >> 14)) return true;
    t = b & (b >> 1); if (t & (t >> 2)) return true;
    t = b & (b >> 6); if (t & (t >> 12)) return true;
    t = b & (b >> 8); if (t & (t >> 16)) return true;
    return false;
}

bool is_legal(int col) { return col_height[col] < ROWS; }
bool is_draw() { return move_counter == ROWS * COLS; }

unsigned long long move_mask(int col) {
    return 1ULL << (col * 7 + col_height[col]);
}

void make_move(int player, int col) {
    bitboard[player] |= move_mask(col);
    zobrist_key ^= zobrist_table[player][col_height[col]][col];
    col_height[col]++;
    move_counter++;
}

void undo_move(int player, int col) {
    move_counter--;
    col_height[col]--;
    bitboard[player] &= ~move_mask(col);
    zobrist_key ^= zobrist_table[player][col_height[col]][col];
}

const int bit_weight[49] = {
     3,  4,  5,  5,  4,  3, 0,
     4,  6,  8,  8,  6,  4, 0,
     8, 10, 11, 11, 10,  8, 0,
    10, 12, 13, 13, 12, 10, 0,
     8, 10, 11, 11, 10,  8, 0,
     4,  6,  8,  8,  6,  4, 0,
     3,  4,  5,  5,  4,  3, 0
};

int evaluate_position() {
    int score = 0;
    for (int i = 0; i < 49; i++) {
        if ((bitboard[1] >> i) & 1) score += bit_weight[i];
        if ((bitboard[0] >> i) & 1) score -= bit_weight[i];
    }
    return score;
}

int minimax(int depth, int alpha, int beta, bool maximizing) {
    nodes_count++;

    if (has_won(bitboard[0])) return -1000000 - depth;
    if (has_won(bitboard[1])) return  1000000 + depth;
    if (is_draw())             return 0;
    if (depth == 0)            return evaluate_position();

    unsigned long long key = zobrist_key;
    Entry& slot = TT[key & TABLE_MASK];
    int tt_best_move = -1;

    if (slot.key == key) {
        tt_best_move = slot.best_move;
        if (slot.depth >= depth) {
            tt_hits++;
            if (slot.flag == EXACT)      return slot.value;
            else if (slot.flag == LOWERBOUND) alpha = max(alpha, slot.value);
            else if (slot.flag == UPPERBOUND) beta = min(beta, slot.value);
            if (alpha >= beta) return slot.value;
        }
    }

    int orig_alpha = alpha;
    int best_val = maximizing ? -2000000 : 2000000;
    int best_move = -1;

    int ordered_moves[COLS], num_moves = 0;
    if (tt_best_move != -1 && is_legal(tt_best_move))
        ordered_moves[num_moves++] = tt_best_move;
    for (int c : search_order)
        if (c != tt_best_move && is_legal(c))
            ordered_moves[num_moves++] = c;

    for (int i = 0; i < num_moves; i++) {
        int c = ordered_moves[i];
        make_move(maximizing ? 1 : 0, c);
        int val;
        if (i == 0) {
            val = minimax(depth - 1, alpha, beta, !maximizing);
        }
        else {
            if (maximizing) {
                val = minimax(depth - 1, alpha, alpha + 1, !maximizing);
                if (val > alpha && val < beta)
                    val = minimax(depth - 1, val, beta, !maximizing);
            }
            else {
                val = minimax(depth - 1, beta - 1, beta, !maximizing);
                if (val > alpha && val < beta)
                    val = minimax(depth - 1, alpha, val, !maximizing);
            }
        }
        undo_move(maximizing ? 1 : 0, c);

        if (maximizing) {
            if (val > best_val) { best_val = val; best_move = c; }
            alpha = max(alpha, val);
        }
        else {
            if (val < best_val) { best_val = val; best_move = c; }
            beta = min(beta, val);
        }
        if (beta <= alpha) break;
    }

    TTFlag flag;
    if (best_val <= orig_alpha) flag = UPPERBOUND;
    else if (best_val >= beta)       flag = LOWERBOUND;
    else                             flag = EXACT;
    slot = { key, best_val, (int8_t)depth, (int8_t)best_move, flag };

    if (depth >= 10 && minimaxDebugMode) {
        cout << "[TT STORE] Key: " << hex << (key & 0xFFFF)
            << " | Score: " << dec << best_val
            << " | Move: " << (char)('a' + best_move)
            << " | Depth: " << (int)depth << endl;
    }

    return best_val;
}

// ── Takes char board so printtable can display scores ──
int get_best_move(char board[ROWS][COLS]) {
    for (int i = 0; i < COLS; i++) column_math[i].evaluated = false;

    for (int c : search_order) {
        if (!is_legal(c)) continue;
        make_move(1, c); bool wins = has_won(bitboard[1]); undo_move(1, c);
        if (wins) return c;
    }
    for (int c : search_order) {
        if (!is_legal(c)) continue;
        make_move(0, c); bool hw = has_won(bitboard[0]); undo_move(0, c);
        if (hw) return c;
    }

    int global_best = search_order[0];

    for (int cur_depth = 1; cur_depth <= DEPTH_LIMIT; cur_depth++) {
        int best_score = -2000000, best_move = -1;
        nodes_count = tt_hits = 0;

        for (int c : search_order) {
            if (!is_legal(c)) continue;
            make_move(1, c);
            int score = minimax(cur_depth - 1, -2000000, 2000000, false);
            undo_move(1, c);
            column_math[c].score = score;
            column_math[c].evaluated = true;
            if (score > best_score) { best_score = score; best_move = c; }
        }

        // Show scores under printtable after each depth
        if (minimaxDebugMode) {
           system("cls");
            printtable(board, true, "Thinking... Depth " + to_string(cur_depth),nodes_count, tt_hits);
        }

        if (best_move != -1) global_best = best_move;
        if (best_score > 900000 || best_score < -900000) break;
    }

    return global_best;
}

#endif