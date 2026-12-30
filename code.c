
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 15
#define MAX_SNAKE (WIDTH * HEIGHT)

int snakeX[MAX_SNAKE];
int snakeY[MAX_SNAKE];

int snakeLength;

int foodX;
int foodY;

int directionX;
int directionY;

int score;
int gameOver;

// Check whether a position is occupied by the snake.
int isSnakeAt(int x, int y)
{
    for (int i = 0; i < snakeLength; i++)
    {
        if (snakeX[i] == x && snakeY[i] == y)
        {
            return 1;
        }
    }

    return 0;
}

// Generate food at a random empty position.
void spawnFood(void)
{
    do
    {
        foodX = rand() % WIDTH;
        foodY = rand() % HEIGHT;
    }
    while (isSnakeAt(foodX, foodY));
}

// Start a new game.
void resetGame(void)
{
    snakeLength = 3;

    snakeX[0] = WIDTH / 2;
    snakeY[0] = HEIGHT / 2;

    snakeX[1] = snakeX[0] - 1;
    snakeY[1] = snakeY[0];

    snakeX[2] = snakeX[0] - 2;
    snakeY[2] = snakeY[0];

    directionX = 1;
    directionY = 0;

    score = 0;
    gameOver = 0;

    spawnFood();
}

// Read keyboard input.
void handleInput(void)
{
    if (_kbhit())
    {
        char key = _getch();

        if ((key == 'w' || key == 'W') && directionY != 1)
        {
            directionX = 0;
            directionY = -1;
        }
        else if ((key == 's' || key == 'S') && directionY != -1)
        {
            directionX = 0;
            directionY = 1;
        }
        else if ((key == 'a' || key == 'A') && directionX != 1)
        {
            directionX = -1;
            directionY = 0;
        }
        else if ((key == 'd' || key == 'D') && directionX != -1)
        {
            directionX = 1;
            directionY = 0;
        }
    }
}

// Move the snake.
void moveSnake(void)
{
    int newHeadX = snakeX[0] + directionX;
    int newHeadY = snakeY[0] + directionY;

    int eating = (newHeadX == foodX && newHeadY == foodY);

    // Check wall collision.
    if (newHeadX < 0 || newHeadX >= WIDTH ||
        newHeadY < 0 || newHeadY >= HEIGHT)
    {
        gameOver = 1;
        return;
    }

    // Check collision with snake body.
    int collisionLimit = eating ? snakeLength : snakeLength - 1;

    for (int i = 0; i < collisionLimit; i++)
    {
        if (snakeX[i] == newHeadX && snakeY[i] == newHeadY)
        {
            gameOver = 1;
            return;
        }
    }

    // Increase length if food is eaten.
    if (eating && snakeLength < MAX_SNAKE)
    {
        snakeLength++;
        score += 10;
    }

    // Move body segments forward.
    for (int i = snakeLength - 1; i > 0; i--)
    {
        snakeX[i] = snakeX[i - 1];
        snakeY[i] = snakeY[i - 1];
    }

    // Update snake head.
    snakeX[0] = newHeadX;
    snakeY[0] = newHeadY;

    // Generate new food.
    if (eating)
    {
        spawnFood();
    }
}

// Display the game.
void drawGame(void)
{
    char board[HEIGHT][WIDTH + 1];

    // Fill the board with empty spaces.
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            board[y][x] = ' ';
        }

        board[y][WIDTH] = '\0';
    }

    // Place food.
    board[foodY][foodX] = '*';

    // Place snake body.
    for (int i = 0; i < snakeLength; i++)
    {
        board[snakeY[i]][snakeX[i]] = (i == 0) ? 'O' : 'o';
    }

    // Return cursor to the top of the console.
    printf("\033[H");

    printf("========== SNAKE GAME ==========\n");
    printf("Score: %d\n", score);
    printf("Controls: W = Up | S = Down | A = Left | D = Right\n");
    printf("Press Q to quit\n\n");

    printf("+");
    for (int x = 0; x < WIDTH; x++)
    {
        printf("-");
    }
    printf("+\n");

    for (int y = 0; y < HEIGHT; y++)
    {
        printf("|%s|\n", board[y]);
    }

    printf("+");
    for (int x = 0; x < WIDTH; x++)
    {
        printf("-");
    }
    printf("+\n");

    fflush(stdout);
}

// Main function.
int main(void)
{
    srand((unsigned int)time(NULL));

    system("cls");

    // Hide the console cursor.
    printf("\033[?25l");

    resetGame();

    while (!gameOver)
    {
        drawGame();

        handleInput();

        moveSnake();

        Sleep(300);
    }

    drawGame();

    printf("\n       GAME OVER!\n");
    printf("       Final Score: %d\n", score);
    printf("\nPress R to restart or Q to quit.\n");

    // Wait for restart or quit.
    while (1)
    {
        char key = _getch();

        if (key == 'r' || key == 'R')
        {
            resetGame();

            while (!gameOver)
            {
                drawGame();
                handleInput();
                moveSnake();
                Sleep(300);
            }

            drawGame();

            printf("\n       GAME OVER!\n");
            printf("       Final Score: %d\n", score);
            printf("\nPress R to restart or Q to quit.\n");
        }
        else if (key == 'q' || key == 'Q')
        {
            break;
        }
    }

    // Show console cursor again.
    printf("\033[?25h");

    return 0;
}