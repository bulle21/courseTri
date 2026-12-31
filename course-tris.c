/*******************************************************************************************
*
*   raylib [shapes] example - sorting algorithms
*
*   Example complexity rating: [★★☆☆] 2/4
*
*   Example originally created with raylib 6.5, last time updated with raylib 6.5
*
*   Written by bulle21 (@bulle21), in the style of the raylib examples
*
*   Example licensed under an unmodified zlib/libpng license, which is an OSI-certified,
*   BSD-like license that allows static linking with closed source software
*
*   Copyright (c) 2026 bulle21 (@bulle21)
*
********************************************************************************************/

#include "raylib.h"

#define BAR_COUNT          50       // Number of values to sort
#define MAX_SORT_STEPS   4000       // Enough for the worst case of every algorithm
#define SORT_COUNT          3       // Number of algorithms racing

//----------------------------------------------------------------------------------
// Types and Structures Definition
//----------------------------------------------------------------------------------
// One recorded operation: two positions compared or swapped
typedef struct SortStep {
    int first;
    int second;
    bool swap;
} SortStep;

typedef struct Sort {
    const char *name;
    int values[BAR_COUNT];              // Values as currently displayed
    SortStep steps[MAX_SORT_STEPS];     // All the operations required to sort the values
    int stepCount;
    int currentStep;
    int compareCount;
    int swapCount;
} Sort;

//------------------------------------------------------------------------------------
// Module Functions Declaration
//------------------------------------------------------------------------------------
static bool IsGreater(Sort *sort, int first, int second);   // Compare two values and record the operation
static void SwapValues(Sort *sort, int first, int second);  // Swap two values and record the operation

static void BubbleSort(Sort *sort);
static void InsertionSort(Sort *sort);
static void QuickSort(Sort *sort, int left, int right);     // Hoare partition scheme

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 450;

    SetConfigFlags(FLAG_WINDOW_HIGHDPI);   // Full window on HiDPI/Retina displays
    InitWindow(screenWidth, screenHeight, "raylib [shapes] example - sorting algorithms");

    static Sort sorts[SORT_COUNT] = { 0 };
    sorts[0].name = "BUBBLE SORT";
    sorts[1].name = "INSERTION SORT";
    sorts[2].name = "QUICKSORT (HOARE)";

    const char *orderNames[3] = { "RANDOM", "NEARLY SORTED", "REVERSED" };
    int order = 0;              // Initial order of the values: 0-Random, 1-Nearly sorted, 2-Reversed
    int stepsPerFrame = 4;
    bool pause = false;
    bool restart = true;

    SetTargetFPS(60);
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------
        for (int i = 0; i < 3; i++)
        {
            if (IsKeyPressed(KEY_ONE + i))
            {
                order = i;
                restart = true;
            }
        }

        if (IsKeyPressed(KEY_SPACE)) pause = !pause;
        if (IsKeyPressed(KEY_UP) && (stepsPerFrame < 16)) stepsPerFrame *= 2;
        if (IsKeyPressed(KEY_DOWN) && (stepsPerFrame > 1)) stepsPerFrame /= 2;

        if (restart)
        {
            // Get every value between 1 and BAR_COUNT once, in random order
            int *values = LoadRandomSequence(BAR_COUNT, 1, BAR_COUNT);

            if (order == 1)
            {
                // Start from sorted values and move a few of them, not too far
                for (int i = 0; i < BAR_COUNT; i++) values[i] = i + 1;
                for (int i = 0; i < BAR_COUNT - 6; i += 6)
                {
                    int other = i + GetRandomValue(1, 6);
                    int value = values[i];
                    values[i] = values[other];
                    values[other] = value;
                }
            }
            else if (order == 2)
            {
                for (int i = 0; i < BAR_COUNT; i++) values[i] = BAR_COUNT - i;
            }

            // Sort the values at once, only recording the operations
            for (int i = 0; i < SORT_COUNT; i++)
            {
                sorts[i].stepCount = 0;
                for (int j = 0; j < BAR_COUNT; j++) sorts[i].values[j] = values[j];
            }

            BubbleSort(&sorts[0]);
            InsertionSort(&sorts[1]);
            QuickSort(&sorts[2], 0, BAR_COUNT - 1);

            // Go back to the initial values, operations will be replayed on screen
            for (int i = 0; i < SORT_COUNT; i++)
            {
                sorts[i].currentStep = 0;
                sorts[i].compareCount = 0;
                sorts[i].swapCount = 0;
                for (int j = 0; j < BAR_COUNT; j++) sorts[i].values[j] = values[j];
            }

            UnloadRandomSequence(values);
            pause = false;
            restart = false;
        }

        // Replay the same number of operations for every algorithm
        for (int i = 0; (i < SORT_COUNT) && !pause; i++)
        {
            Sort *sort = &sorts[i];

            for (int j = 0; (j < stepsPerFrame) && (sort->currentStep < sort->stepCount); j++)
            {
                SortStep step = sort->steps[sort->currentStep];

                if (step.swap)
                {
                    int value = sort->values[step.first];
                    sort->values[step.first] = sort->values[step.second];
                    sort->values[step.second] = value;
                    sort->swapCount++;
                }
                else sort->compareCount++;

                sort->currentStep++;
            }
        }
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(RAYWHITE);

            for (int i = 0; i < SORT_COUNT; i++)
            {
                Sort *sort = &sorts[i];
                bool finished = (sort->currentStep == sort->stepCount);
                int posX = 13 + i*262;

                DrawText(sort->name, posX, 60, 20, finished? DARKGREEN : DARKGRAY);

                for (int j = 0; j < BAR_COUNT; j++)
                {
                    int height = sort->values[j]*5;
                    Color color = ColorFromHSV(sort->values[j]*300.0f/BAR_COUNT, 0.75f, 0.9f);

                    // Highlight the two values of the last operation
                    if (!finished && (sort->currentStep > 0))
                    {
                        SortStep step = sort->steps[sort->currentStep - 1];
                        if ((j == step.first) || (j == step.second)) color = BLACK;
                    }

                    DrawRectangle(posX + j*5, 350 - height, 4, height, color);
                }

                DrawText(TextFormat("compares: %i", sort->compareCount), posX, 360, 20, GRAY);
                DrawText(TextFormat("swaps: %i", sort->swapCount), posX, 385, 20, GRAY);
                if (finished) DrawText("SORTED!", posX + 157, 385, 20, DARKGREEN);
            }

            DrawText(TextFormat("VALUES: %s", orderNames[order]), 13, 15, 20, MAROON);
            DrawText(TextFormat("SPEED: x%i", stepsPerFrame), 330, 15, 20, MAROON);
            if (pause) DrawText("PAUSED", 600, 15, 20, MAROON);

            DrawText("[1] RANDOM  [2] NEARLY SORTED  [3] REVERSED  [UP/DOWN] SPEED  [SPACE] PAUSE", 13, 425, 10, DARKGRAY);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}

//------------------------------------------------------------------------------------
// Module Functions Definition
//------------------------------------------------------------------------------------
// Compare two values and record the operation
static bool IsGreater(Sort *sort, int first, int second)
{
    sort->steps[sort->stepCount] = (SortStep){ first, second, false };
    sort->stepCount++;

    return (sort->values[first] > sort->values[second]);
}

// Swap two values and record the operation
static void SwapValues(Sort *sort, int first, int second)
{
    int value = sort->values[first];
    sort->values[first] = sort->values[second];
    sort->values[second] = value;

    sort->steps[sort->stepCount] = (SortStep){ first, second, true };
    sort->stepCount++;
}

// Push the greatest value to the end, again and again, until nothing moves
static void BubbleSort(Sort *sort)
{
    bool swapped = true;

    for (int last = BAR_COUNT - 1; (last > 0) && swapped; last--)
    {
        swapped = false;

        for (int i = 0; i < last; i++)
        {
            if (IsGreater(sort, i, i + 1))
            {
                SwapValues(sort, i, i + 1);
                swapped = true;
            }
        }
    }
}

// Move every value back to its place among the previous ones, already sorted
static void InsertionSort(Sort *sort)
{
    for (int i = 1; i < BAR_COUNT; i++)
    {
        for (int j = i; (j > 0) && IsGreater(sort, j - 1, j); j--) SwapValues(sort, j - 1, j);
    }
}

// Move values lower than the pivot to the left and greater ones to the right, then sort both sides
static void QuickSort(Sort *sort, int left, int right)
{
    int i = left;
    int j = right;
    int pivot = (left + right)/2;

    if (left >= right) return;

    while (i <= j)
    {
        while (IsGreater(sort, pivot, i)) i++;
        while (IsGreater(sort, j, pivot)) j--;

        if (i <= j)
        {
            if (i != j) SwapValues(sort, i, j);

            // Pivot value could have been moved
            if (pivot == i) pivot = j;
            else if (pivot == j) pivot = i;

            i++;
            j--;
        }
    }

    QuickSort(sort, left, j);
    QuickSort(sort, i, right);
}
