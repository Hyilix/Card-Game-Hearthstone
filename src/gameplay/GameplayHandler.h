#pragma once

#include "player/Player.h"
#include "field/Field.h"

class GameplayHandler {
    public:
        GameplayHandler();
        ~GameplayHandler();

        unsigned int get_turn();
        Player *get_player1();
        Player *get_player2();

        void update(int deltaTimeSeconds);

    private:
        Player *player1;
        Player *player2;

        unsigned int turn;

        Player *current_player_turn();
        void advance_turn();
};
