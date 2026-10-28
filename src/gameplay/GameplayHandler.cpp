#include "GameplayHandler.h"

GameplayHandler::GameplayHandler() {
    player1 = new Player();
    player2 = new Player();

    turn = 0;
}

GameplayHandler::~GameplayHandler() {
    delete player1;
    delete player2;
}

unsigned int GameplayHandler::get_turn() {
    return turn;
}

Player *GameplayHandler::get_player1() {
    return player1;
}

Player *GameplayHandler::get_player2() {
    return player2;
}

void GameplayHandler::update(int deltaTimeSeconds) {

}

Player *GameplayHandler::current_player_turn() {
    return (turn & 1) ? player2 : player1;
}

void GameplayHandler::advance_turn() {
    turn++;
}

