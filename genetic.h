#pragma once
// genetic.h
#ifndef GENETIC_H
#define GENETIC_H

#include "board.h"

bool gaDebugMode = false;


const int NUM_STRATEGIES = 9;
const int POP_SIZE = 40;
const int GENERATIONS = 25;
const int SIM_TURNS = 25;
const int MUTATION_RATE = 20;
const int MAX_WEIGHT = 100;
const int STYLE_INJECTION_COUNT = 12;
const int STYLE_MUTATION_RANGE = 10;
const int STYLE_INJECTION_EVERY = 10;

// ─────────────────────────────────────────────────────────
// STRATEGY IDS
// ─────────────────────────────────────────────────────────
enum StrategyID {
    MAKE3_CENTER = 0,
    BLOCK3,
    MAKE2_CENTER,
    BLOCK2,
    MAKE3_ANY,
    MAKE2_ANY,
    MAKE3_LEFT,
    MAKE3_RIGHT,
    MOST_EMPTY
};

const string STRATEGY_NAME[NUM_STRATEGIES] = {
    "Make3Center",
    "Block3",
    "Make2Center",
    "Block2",
    "Make3Any",
    "Make2Any",
    "Make3Left",
    "Make3Right",
    "MostEmpty"
};

// ─────────────────────────────────────────────────────────
// CHROMOSOME
// ─────────────────────────────────────────────────────────
struct Chromosome {
    int weight[NUM_STRATEGIES];
    int fitness;
};

// ─────────────────────────────────────────────────────────
// STRATEGY HELPERS
// ─────────────────────────────────────────────────────────
int findMoveThatMakes(char board[ROWS][COLS], char piece, int target, int colMin, int colMax) { //3alola
   
    for (int i = 0; i < COLS; i++) {
        int c = centerOut[i];

        if (c < colMin || c > colMax) {
            continue;
        }

        int r = getDropRow(board, c);
        if (r == -1) {
            continue; 
        }
        board[r][c] = piece;

        int connected = maxConnected(board, r, c, piece);

        board[r][c] = ' ';

        if (connected >= target) {
            return c;
        }
    }

    // No suitable column found
    return -1;
}

int findMoveToBlock(char board[ROWS][COLS], char opponent, int target) { //ahmed
    for (int i = 0; i < COLS; i++) {
        int c = centerOut[i];

        int r = getDropRow(board, c);

        if (r == -1) continue;

        board[r][c] = opponent;

        int connected = maxConnected(board, r, c, opponent);

        board[r][c] = ' ';
        if (connected >= target) {
            return c;
        }
    }
    return -1;
}

int mostEmptyColumn(char board[ROWS][COLS]) { //3alola + 2y 7ad
    int bestCol = 3, mostEmpty = -1;
    for (int c = 0; c < COLS; c++) {

        int emptyCount = 0;

        for (int r = 0; r < ROWS; r++) {
            if (board[r][c] == ' ')
            {
                emptyCount++;
            }
        }
        if (emptyCount > mostEmpty)
        { mostEmpty = emptyCount;
        bestCol = c; 
        }
    }
    return bestCol;
}

int useStrategy(char board[ROWS][COLS], int strategyID) { //haitham
    switch (strategyID) {
    case MAKE3_CENTER: return findMoveThatMakes(board, 'O', 3, 2, 4);
    case BLOCK3:       return findMoveToBlock(board, 'X', 3);
    case MAKE2_CENTER: return findMoveThatMakes(board, 'O', 2, 2, 4);
    case BLOCK2:       return findMoveToBlock(board, 'X', 2);
    case MAKE3_ANY:    return findMoveThatMakes(board, 'O', 3, 0, 6);
    case MAKE2_ANY:    return findMoveThatMakes(board, 'O', 2, 0, 6);
    case MAKE3_LEFT:   return findMoveThatMakes(board, 'O', 3, 0, 2);
    case MAKE3_RIGHT:  return findMoveThatMakes(board, 'O', 3, 4, 6);
    case MOST_EMPTY:   return mostEmptyColumn(board);
    default:           return mostEmptyColumn(board);
    }
}

int pickStrategyByWeight(int weight[NUM_STRATEGIES]) { //3alola
    int total = 0;
    for (int i = 0; i < NUM_STRATEGIES; i++) {
        total += max(weight[i], 1);
    }

    int randomValue = rand() % total, sum = 0;

    for (int i = 0; i < NUM_STRATEGIES; i++) {
        sum += max(weight[i], 1);
        if (randomValue < sum) return i;
    }
    return MOST_EMPTY;
}

// ─────────────────────────────────────────────────────────
// AI MOVE
// ─────────────────────────────────────────────────────────

int getAIMove(char board[ROWS][COLS], int weight[NUM_STRATEGIES]) //haitham & ahmed
{
    for (int i = 0; i < COLS; i++) 
    {
        int c = centerOut[i], r = getDropRow(board, c);

        if (r == -1) continue;

        board[r][c] = 'O'; 
        bool win = checkWin(board, 'O'); board[r][c] = ' ';

        if (win) {
            return c;
        }
    }
    for (int i = 0; i < COLS; i++) 
    {
        int c = centerOut[i], r = getDropRow(board, c);

        if (r == -1) continue;

        board[r][c] = 'X';
        bool danger = checkWin(board, 'X');
        
        board[r][c] = ' ';

        if (danger) {
            return c;
        }
    }

    int strategyID = pickStrategyByWeight(weight);
    int col = useStrategy(board, strategyID);

    if(col != -1) {
        return col;
    }
    else {
        mostEmptyColumn(board);
    }
}

// ─────────────────────────────────────────────────────────
// SIMPLE OPPONENT
// ─────────────────────────────────────────────────────────
int getSimpleOpponentMove(char board[ROWS][COLS]) { //haitham & ahmed
    for (int c = 0; c < COLS; c++) 
    {
        int r = getDropRow(board, c);
        if (r == -1) continue;

        board[r][c] = 'X';
        bool win = checkWin(board, 'X');
        
        board[r][c] = ' ';
        if (win) {
            return c;
        }
    }
    for (int c = 0; c < COLS; c++) {
        int r = getDropRow(board, c); 
        if (r == -1) continue;

        board[r][c] = 'O';
        bool danger = checkWin(board, 'O');
        
        board[r][c] = ' ';
        if (danger) return c;
    }
    for (int i = 0; i < COLS; i++)
    {
        if (getDropRow(board, centerOut[i]) != -1) return centerOut[i];
    }
    return -1;
}

// ─────────────────────────────────────────────────────────
// FITNESS
// ─────────────────────────────────────────────────────────
int evaluateFitness(char realBoard[ROWS][COLS], Chromosome& ch) { //ahmed

    char sim[ROWS][COLS];

    memcpy(sim, realBoard, sizeof(sim));

    int fitness = 0;

    for (int turn = 0; turn < SIM_TURNS; turn++)
    {
        int aiCol = getAIMove(sim, ch.weight);

        int aiRow = getDropRow(sim, aiCol);

        if (aiRow == -1) break;

        sim[aiRow][aiCol] = 'O';

        if (checkWin(sim, 'O')) { fitness += 5000 - turn * 50; return fitness; }

        int connected = maxConnected(sim, aiRow, aiCol, 'O');
        if (connected == 2) fitness += 100;
        if (connected == 3) fitness += 250;

        int blocked = maxConnected(sim, aiRow, aiCol, 'X');
        if (blocked >= 3) fitness += 200;
        if (blocked == 2) fitness += 50;

        int oppCol = getSimpleOpponentMove(sim);
        int oppRow = getDropRow(sim, oppCol);
        if (oppRow == -1) break;
        sim[oppRow][oppCol] = 'X';

        if (checkWin(sim, 'X')) {
            fitness -= 1000; return fitness;
        }

        if (boardFull(sim))
        {
            return fitness;
        }
            
    }
    return fitness;
}

// ─────────────────────────────────────────────────────────
// GA OPERATORS
// ─────────────────────────────────────────────────────────
Chromosome createRandomChromosome() { //haitham
    Chromosome ch;
    for (int i = 0; i < NUM_STRATEGIES; i++)
    {
        ch.weight[i] = rand() % MAX_WEIGHT + 1;
        ch.fitness = 0;
    }
    return ch;
}

Chromosome createStyleChromosome(int styleID){ //haitham
    Chromosome ch;

    int attack[NUM_STRATEGIES] = { 60, 30, 60, 20, 75, 50, 45, 45, 20 };
    int defense[NUM_STRATEGIES] = { 35, 75, 25, 65, 35, 30, 20, 20, 30 };
    int center[NUM_STRATEGIES] = { 75, 40, 65, 45, 55, 50, 15, 15, 35 };

    if (styleID == 0) {
        memcpy(ch.weight, attack, sizeof(attack));
    }
    else if (styleID == 1) {
        memcpy(ch.weight, defense, sizeof(defense));
    }
    else {
        memcpy(ch.weight, center, sizeof(center));
    }
    ch.fitness = 0;
    return ch;
}

void lowVarianceMutate(Chromosome& ch) { //ahmed

    for (int i = 0; i < NUM_STRATEGIES; i++) {

        int change = (rand() % (2 * STYLE_MUTATION_RANGE + 1) - STYLE_MUTATION_RANGE);

        ch.weight[i] += change;

        if (ch.weight[i] < 1)
            ch.weight[i] = 1;

        if (ch.weight[i] > MAX_WEIGHT)
            ch.weight[i] = MAX_WEIGHT;
    }
}


void injectStyleChromosomes(Chromosome population[], char board[ROWS][COLS]) { //ahmed
    int startIndex = POP_SIZE - STYLE_INJECTION_COUNT;

    for (int i = startIndex; i < POP_SIZE; i++) 
    {
        int styleID = (i - startIndex) % 3;
        population[i] = createStyleChromosome(styleID);

        lowVarianceMutate(population[i]);
        population[i].fitness = evaluateFitness(board, population[i]);
    }
}

void findTopThree(Chromosome population[], int& best1, int& best2, int& best3) { //haitham
    best1 = 0;
    best2 = 1;
    best3 = 2;

    if (population[best2].fitness > population[best1].fitness) {
        swap(best1, best2);
    }
    if (population[best3].fitness > population[best1].fitness) {
        swap(best1, best3);
    }
    if (population[best3].fitness > population[best2].fitness) {
        swap(best2, best3);
    }

    for (int i = 3; i < POP_SIZE; i++) {
        if (population[i].fitness > population[best1].fitness) {
            best3 = best2;
            best2 = best1;
            best1 = i;
        } else if (population[i].fitness > population[best2].fitness) {
            best3 = best2;
            best2 = i;
        } else if (population[i].fitness > population[best3].fitness) {
            best3 = i;
        }
    }
}

Chromosome tournamentSelect(Chromosome population[], int top1, int top2, int top3) //haitham
{
    int tops[3] = { top1, top2, top3 };
    return population[tops[rand() % 3]];
}

Chromosome crossover(Chromosome p1, Chromosome p2, Chromosome p3) { //ahmed
    Chromosome child;

    for (int i = 0; i < NUM_STRATEGIES; i++) {
        // Randomly choose 0, 1, or 2
        int src = rand() % 3;

        if (src == 0) {
            child.weight[i] = p1.weight[i];   // take from first parent
        }
        else if (src == 1) {
            child.weight[i] = p2.weight[i];   // take from second parent
        }
        else {
            child.weight[i] = p3.weight[i];   // take from third parent
        }
    }

    child.fitness = 0;   // fitness will be calculated later
    return child;
}

void mutate(Chromosome& ch) { //ahmed
    for (int i = 0; i < NUM_STRATEGIES; i++) {

        int RNG = rand() % 100;

        if (RNG < MUTATION_RATE) {


            int change = (rand() % 21) - 10;
            ch.weight[i] += change;

            //check 
            if (ch.weight[i] < 1) {
                ch.weight[i] = 1;
            }

            if (ch.weight[i] > MAX_WEIGHT) {
                ch.weight[i] = MAX_WEIGHT;
            }
        }
    }
}


int getBestMoveByGA(char board[ROWS][COLS]) { //haitham

    Chromosome population[POP_SIZE];

    int selected1 = 0, selected2 = 1, selected3 = 2;
    int top1, top2, top3;

    for (int i = 0; i < POP_SIZE; i++) {
        population[i] = createRandomChromosome();
        population[i].fitness = evaluateFitness(board, population[i]);
    }

    for (int gen = 0; gen < GENERATIONS; gen++) {

        Chromosome nextGeneration[POP_SIZE];
        findTopThree(population, top1, top2, top3);

        selected1 = top1;
        selected2 = top2;
        selected3 = top3;

        Chromosome elite1 = population[top1];
        Chromosome elite2 = population[top2];
        Chromosome elite3 = population[top3];

        nextGeneration[0] = elite1;
        nextGeneration[1] = elite2;
        nextGeneration[2] = elite3;

        for (int i = 3; i < POP_SIZE; i++) {

            Chromosome parent1, parent2, parent3;

            if (i < POP_SIZE / 4) {
                parent1 = tournamentSelect(population, top1, top2, top3);
                parent2 = tournamentSelect(population, top1, top2, top3);
                parent3 = tournamentSelect(population, top1, top2, top3);
            }
            else {

                parent1 = population[rand() % POP_SIZE];
                parent2 = population[rand() % POP_SIZE];
                parent3 = population[rand() % POP_SIZE];
            }

            Chromosome child = crossover(parent1, parent2, parent3);
            mutate(child);

            child.fitness = evaluateFitness(board, child);
            nextGeneration[i] = child;
        }

        for (int i = 0; i < POP_SIZE; i++) {
            population[i] = nextGeneration[i];
        }

        if (gen != 0 && gen % STYLE_INJECTION_EVERY == 0) {
            injectStyleChromosomes(population, board);
        }

        if (gaDebugMode) {
            cout << "Gen " << gen + 1 << " | top1=" << population[0].fitness << " | top2=" << population[1].fitness << " | top3=" << population[2].fitness << "\n";
        }
    }

    int best = 0;
    for (int i = 1; i < POP_SIZE; i++)
    {
        if (population[i].fitness > population[best].fitness)
        {
            best = i;
        }
    }

    if (gaDebugMode)
    {
        cout << "\n[GA] Best Chromosome:\n";
        for (int j = 0; j < NUM_STRATEGIES; j++) {
            for (int i = 0; i < 40; i++) {
                cout << "[" << right << setw(2) << i + 1 << "] " << left << setw(14) << STRATEGY_NAME[j] << " = " << setw(4) << population[i].weight[j] << " | ";
                if ((i + 1) % 4 == 0) {
                    cout << "\n";
                }
            }
            cout << "-------------------------------------------------------------------------------------------------------\n";
        }
        cout << left << setw(25) << "CHILD 1" << setw(25) << "CHILD 2" << "CHILD 3" << endl;
        cout << "-----------------------------------------------------------------------" << endl;
        for (int i = 0; i < 9; i++) {
            cout << left << setw(12) << STRATEGY_NAME[i] << " = " << setw(6) << population[selected1].weight[i] << " | ";
            cout << left << setw(12) << STRATEGY_NAME[i] << " = " << setw(6) << population[selected2].weight[i] << " | ";
            cout << left << setw(12) << STRATEGY_NAME[i] << " = " << setw(6) << population[selected3].weight[i] << " | \n";
        }
        cout << "Fitness = " << population[best].fitness << "\n";
    }

    return getAIMove(board, population[best].weight);
}

#endif