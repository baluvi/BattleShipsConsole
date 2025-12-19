#include "game.h"
#include <QDebug>

Game::Game(const GameSettings& settings, QObject* parent)
    : QObject(parent), settings(settings)
{
    player1 = new Player(true);
    player2 = new AIPlayer(DifficultyLevel::Medium);

    currentPlayer = player1;
    otherPlayer = player2;
}

Game::~Game()
{
    delete player1;
    delete player2;
}

void Game::start()
{
    qDebug() << "Game started!";
}

bool Game::isGameOver() const
{
    return player1->getBoard()->isAllSunk() || player2->getBoard()->isAllSunk();
}

void Game::switchPlayer()
{
    Player* temp = currentPlayer;
    currentPlayer = otherPlayer;
    otherPlayer = temp;
}
