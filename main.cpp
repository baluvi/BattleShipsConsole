#include <QCoreApplication>
#include <QDebug>
#include <QTextStream>
#include <QThread>
#include <QTime>
#include <cstdlib>
#include <iostream>
#include <string>
#include "game.h"
#include "player.h"

// ANSI color codes
#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN    "\033[36m"
#define COLOR_WHITE   "\033[37m"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    // Initialize random number generator
    QTime time = QTime::currentTime();
    srand((uint)time.msec());

    // Use standard C++ streams for I/O
    using namespace std;

    cout << COLOR_CYAN << "=== BATTLESHIP GAME ===" << COLOR_RESET << endl;
    cout << "Rules: Get an extra turn if you hit a ship!" << endl;
    cout << "1. Play vs Computer" << endl;
    cout << "2. Computer vs Computer" << endl;
    cout << "3. Exit" << endl << endl;

    int choice = 0;
    bool validChoice = false;

    while (!validChoice) {
        cout << "Select game mode (1-3): ";
        cout.flush();

        string input;
        getline(cin, input);

        if (input == "1") {
            choice = 1;
            validChoice = true;
        } else if (input == "2") {
            choice = 2;
            validChoice = true;
        } else if (input == "3") {
            choice = 3;
            validChoice = true;
        } else {
            cout << COLOR_RED << "Invalid input. Please enter 1, 2 or 3." << COLOR_RESET << endl;
        }
    }

    if (choice == 3) {
        cout << "Exiting game." << endl;
        return 0;
    }

    // Game settings
    GameSettings settings;
    settings.setBoardSize(10);
    settings.setShipCount(4, 1);
    settings.setShipCount(3, 2);
    settings.setShipCount(2, 3);
    settings.setShipCount(1, 4);

    // Create game
    Game game(settings);

    if (choice == 1) {
        cout << "\n" << COLOR_CYAN << "=== Player vs Computer ===" << COLOR_RESET << endl;
    } else {
        cout << "\n" << COLOR_CYAN << "=== Computer vs Computer ===" << COLOR_RESET << endl;
    }

    cout << "Placing ships..." << endl;

    // Auto-place ships
    game.getPlayer1()->autoPlaceShips();
    game.getPlayer2()->autoPlaceShips();

    cout << "Ships placed! Starting game." << endl << endl;

    // Main game loop
    int turn = 0;
    while (!game.isGameOver()) {
        turn++;
        cout << "\n" << COLOR_YELLOW << "=== Turn " << turn << " ===" << COLOR_RESET << endl;

        Player* currentPlayer = game.getCurrentPlayer();
        Player* otherPlayer = (currentPlayer == game.getPlayer1()) ?
                                  game.getPlayer2() : game.getPlayer1();

        Board* currentBoard = currentPlayer->getBoard();
        Board* enemyBoard = otherPlayer->getBoard();

        bool extraTurn = false;
        bool hitThisTurn = false;

        do {
            if (currentPlayer->isHumanPlayer()) {
                // Human player's turn
                if (hitThisTurn) {
                    cout << COLOR_GREEN << "Extra turn! (You hit a ship)" << COLOR_RESET << endl;
                }

                cout << COLOR_GREEN << "Your turn." << COLOR_RESET << " Enter coordinates (e.g., A5): ";
                cout.flush();

                bool validInput = false;
                while (!validInput) {
                    string inputStr;
                    getline(cin, inputStr);

                    QString input = QString::fromStdString(inputStr).trimmed().toUpper();

                    if (input.length() < 2 || input.length() > 3) {
                        cout << COLOR_RED << "Invalid format. Enter coordinates (e.g., A5): " << COLOR_RESET;
                        cout.flush();
                        continue;
                    }

                    QChar colChar = input[0];
                    QString rowStr = input.mid(1);
                    bool ok;
                    int row = rowStr.toInt(&ok);

                    if (!ok || colChar < 'A' || colChar > 'J' || row < 1 || row > 10) {
                        cout << COLOR_RED << "Invalid coordinates. Range: A1-J10" << COLOR_RESET << endl;
                        cout << "Try again: ";
                        cout.flush();
                        continue;
                    }

                    int x = colChar.toLatin1() - 'A';
                    int y = row - 1;

                    if (enemyBoard->getCellState(x, y) == CellState::Hit ||
                        enemyBoard->getCellState(x, y) == CellState::Miss) {
                        cout << COLOR_YELLOW << "You already shot here. Choose another cell: " << COLOR_RESET;
                        cout.flush();
                        continue;
                    }

                    bool shipSunk = false;
                    bool hit = enemyBoard->attack(QPoint(x, y), shipSunk);

                    if (hit) {
                        cout << COLOR_GREEN << "Hit!" << COLOR_RESET;
                        if (shipSunk) {
                            cout << COLOR_GREEN << " Ship sunk!" << COLOR_RESET;
                        }
                        cout << endl;

                        hitThisTurn = true;

                        if (enemyBoard->isAllSunk()) {
                            cout << COLOR_GREEN << "You sank all enemy ships!" << COLOR_RESET << endl;
                        }
                    } else {
                        cout << COLOR_BLUE << "Miss!" << COLOR_RESET << endl;
                        hitThisTurn = false;
                    }

                    validInput = true;
                }
            } else {
                // AI player's turn
                if (hitThisTurn) {
                    cout << COLOR_MAGENTA << "Computer gets extra turn! (Hit a ship)" << COLOR_RESET << endl;
                }

                cout << COLOR_MAGENTA << "Computer's turn..." << COLOR_RESET << endl;

                int x, y;
                do {
                    x = rand() % 10;
                    y = rand() % 10;
                } while (enemyBoard->getCellState(x, y) == CellState::Hit ||
                         enemyBoard->getCellState(x, y) == CellState::Miss);

                bool shipSunk = false;
                bool hit = enemyBoard->attack(QPoint(x, y), shipSunk);

                char colChar = 'A' + x;
                int row = y + 1;

                if (hit) {
                    cout << "Computer shot at " << COLOR_RED << colChar << row << COLOR_RESET
                         << " - " << COLOR_GREEN << "Hit!" << COLOR_RESET;
                    if (shipSunk) {
                        cout << COLOR_GREEN << " Ship sunk!" << COLOR_RESET;
                    }
                    cout << endl;

                    hitThisTurn = true;
                } else {
                    cout << "Computer shot at " << COLOR_RED << colChar << row << COLOR_RESET
                         << " - " << COLOR_BLUE << "Miss!" << COLOR_RESET << endl;
                    hitThisTurn = false;
                }
            }

            // Check if extra turn should be granted
            if (hitThisTurn && !enemyBoard->isAllSunk()) {
                extraTurn = true;
                cout << COLOR_YELLOW << "Player gets an extra turn for hitting a ship!" << COLOR_RESET << endl;
            } else {
                extraTurn = false;
            }

        } while (extraTurn && !game.isGameOver());

        // Show board states with colors
        cout << "\n" << COLOR_BLUE << "=== YOUR BOARD ===" << COLOR_RESET << endl;
        currentBoard->print(true, COLOR_BLUE);

        cout << "\n" << COLOR_RED << "=== ENEMY BOARD ===" << COLOR_RESET << endl;
        enemyBoard->print(false, COLOR_RED);

        // Switch turns (player doesn't change if extra turn was used)
        if (!extraTurn) {
            game.switchPlayer();
        }

        // Small pause for readability
        QThread::msleep(500);
    }

    // Determine winner
    cout << "\n" << COLOR_YELLOW << "=== GAME OVER! ===" << COLOR_RESET << endl;
    if (game.getPlayer1()->getBoard()->isAllSunk()) {
        cout << COLOR_RED << "Player 2 (Computer) wins!" << COLOR_RESET << endl;
    } else {
        cout << COLOR_GREEN << "Player 1 wins!" << COLOR_RESET << endl;
    }

    return 0;
}
