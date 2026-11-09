#pragma once

#include "player/Player.h"
#include "cards/card_def.h"
#include "cards/CardShapes.h"

class GameplayHandler {
    public:
        static constexpr float TURN_DURATION = 20.0f;

        GameplayHandler();
        ~GameplayHandler();

        unsigned int get_turn();
        Player *get_player1();
        Player *get_player2();

        void update(int deltaTimeSeconds);

        std::vector<Card *> generate_random_pile(glm::ivec2 resolution);
        void assign_pile_to_players(glm::ivec2 resolution);

        void deal_starting_cards();

        Player *current_player_turn();
        Player *opposite_player_turn();

        bool is_player1_turn();
        bool is_player2_turn();

        bool add_time(float time);
        float get_time();

        void advance_turn();

    private:
        Player *player1 = nullptr;
        Player *player2 = nullptr;

        float current_timer = 0.0f;

        // Gameplay values
        size_t cards_per_deck = 30;

        unsigned int turn;
        bool plr1_first = false;

        int starting_card_count = 5;
};
