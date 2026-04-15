#include <iostream>
#include <array>
#include <limits>

// ─────────────────────────────────────────────
//  Constants
// ─────────────────────────────────────────────
constexpr char EMPTY = ' ';
constexpr char PLAYER = 'X';
constexpr char AI = 'O';

// ─────────────────────────────────────────────
//  Board
// ─────────────────────────────────────────────
using Board = std::array<char, 9>;

void printBoard(const Board &board)
{
    std::cout << "\n";
    for (int i = 0; i < 9; ++i)
    {
        if (board[i] == EMPTY)
            std::cout << " " << (i + 1) << " ";
        else
            std::cout << " " << board[i] << " ";

        if (i % 3 != 2)
            std::cout << "|";
        else if (i != 8)
            std::cout << "\n---+---+---\n";
    }
    std::cout << "\n\n";
}

// ─────────────────────────────────────────────
//  Win / Draw detection
// ─────────────────────────────────────────────
constexpr int WIN_LINES[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // rows
    {0, 3, 6},
    {1, 4, 7},
    {2, 5, 8}, // cols
    {0, 4, 8},
    {2, 4, 6} // diagonals
};

bool checkWin(const Board &board, char mark)
{
    for (auto &line : WIN_LINES)
        if (board[line[0]] == mark &&
            board[line[1]] == mark &&
            board[line[2]] == mark)
            return true;
    return false;
}

bool isDraw(const Board &board)
{
    for (char c : board)
        if (c == EMPTY)
            return false;
    return true;
}

// ─────────────────────────────────────────────
//  Minimax  (AI never loses)
// ─────────────────────────────────────────────
int minimax(Board board, bool isMaximizing)
{
    if (checkWin(board, AI))
        return 10;
    if (checkWin(board, PLAYER))
        return -10;
    if (isDraw(board))
        return 0;

    int best = isMaximizing ? std::numeric_limits<int>::min()
                            : std::numeric_limits<int>::max();

    for (int i = 0; i < 9; ++i)
    {
        if (board[i] != EMPTY)
            continue;
        board[i] = isMaximizing ? AI : PLAYER;
        int score = minimax(board, !isMaximizing);
        board[i] = EMPTY;
        best = isMaximizing ? std::max(best, score)
                            : std::min(best, score);
    }
    return best;
}

int bestMove(const Board &board)
{
    int bestScore = std::numeric_limits<int>::min();
    int move = -1;

    for (int i = 0; i < 9; ++i)
    {
        if (board[i] != EMPTY)
            continue;
        Board tmp = board;
        tmp[i] = AI;
        int score = minimax(tmp, false);
        if (score > bestScore)
        {
            bestScore = score;
            move = i;
        }
    }
    return move;
}

// ─────────────────────────────────────────────
//  Player input
// ─────────────────────────────────────────────
int getPlayerMove(const Board &board)
{
    int cell;
    while (true)
    {
        std::cout << "Your move (1-9): ";
        if (!(std::cin >> cell))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "  Invalid input. Try again.\n";
            continue;
        }
        --cell; // convert to 0-based index
        if (cell < 0 || cell > 8 || board[cell] != EMPTY)
        {
            std::cout << "  Cell unavailable. Try again.\n";
            continue;
        }
        return cell;
    }
}

// ─────────────────────────────────────────────
//  Game loop
// ─────────────────────────────────────────────
void playGame()
{
    Board board;
    board.fill(EMPTY);

    std::cout << "==============================\n";
    std::cout << "      TIC  TAC  TOE  (C++)    \n";
    std::cout << "==============================\n";
    std::cout << "  You = X    |    AI  = O\n";
    std::cout << "  Enter the cell number (1-9)\n";
    std::cout << "  to place your mark.\n";

    // Coin toss – player always goes first
    bool playerTurn = true;

    while (true)
    {
        printBoard(board);

        if (playerTurn)
        {
            // ── Human move ──────────────────
            int move = getPlayerMove(board);
            board[move] = PLAYER;

            if (checkWin(board, PLAYER))
            {
                printBoard(board);
                std::cout << "  🎉  Congratulations — YOU WIN!\n\n";
                return;
            }
        }
        else
        {
            // ── AI move ─────────────────────
            std::cout << "  AI is thinking...\n";
            int move = bestMove(board);
            board[move] = AI;
            std::cout << "  AI played at cell " << (move + 1) << ".\n";

            if (checkWin(board, AI))
            {
                printBoard(board);
                std::cout << "  🤖  AI WINS!  Better luck next time.\n\n";
                return;
            }
        }

        if (isDraw(board))
        {
            printBoard(board);
            std::cout << "  🤝  It's a DRAW!\n\n";
            return;
        }

        playerTurn = !playerTurn;
    }
}

// ─────────────────────────────────────────────
//  Main
// ─────────────────────────────────────────────
int main()
{
    char again = 'y';
    while (again == 'y' || again == 'Y')
    {
        playGame();
        std::cout << "  Play again? (y/n): ";
        std::cin >> again;
        std::cout << "\n";
    }
    std::cout << "  Thanks for playing! Goodbye.\n";
    return 0;
}