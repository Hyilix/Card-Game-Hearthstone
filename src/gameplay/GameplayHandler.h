#pragma once

#include "player/Player.h"
#include "cards/card_def.h"
#include "cards/CardShapes.h"

class GameplayHandler {
    public:
        GameplayHandler();
        ~GameplayHandler();

        unsigned int get_turn();
        Player *get_player1();
        Player *get_player2();

        void update(int deltaTimeSeconds);

        std::vector<Card *> generate_random_pile(glm::ivec2 resolution);
        void assign_pile_to_players(glm::ivec2 resolution);

        void deal_starting_cards();

    private:
        Player *player1 = nullptr;
        Player *player2 = nullptr;

        // Gameplay values
        size_t cards_per_deck = 30;

        unsigned int turn;
        bool plr1_first = false;

        int starting_card_count = 5;

        Player *current_player_turn();
        void advance_turn();
};
