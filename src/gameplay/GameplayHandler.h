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
        Player *player1 = nullptr;
        Player *player2 = nullptr;

        unsigned int turn;
        bool plr1_first = false;

        Player *current_player_turn();
        void advance_turn();
};

// // random deck of 30
// std::vector<Card *> deck;
// for (int i = 0; i < 30; i++) {
//     deck.push_back(new Card((CardId)(rand() % (int)CardId::Count)));
// }
