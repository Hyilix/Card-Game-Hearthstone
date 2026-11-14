#pragma once

#include "player/Player.h"
#include "heroes/Hero.h"
#include "cards/card_def.h"
#include "heroes/hero_def.h"
#include "cards/CardShapes.h"
#include "heroes/HeroShapes.h"
#include "heroes/HeroRegistry.h"
#include "ai/ai.h"

#include "tween_system/TweenSystem.h"

class GameplayHandler {
    public:
        static constexpr float TURN_DURATION = 15.0f;

        GameplayHandler();
        ~GameplayHandler();

        unsigned int get_turn();
        Player *get_player1();
        Player *get_player2();

        void update(int deltaTimeSeconds);

        // Kinda bad that I need texture generation here
        Hero *generate_random_hero(glm::ivec2 resolution);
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
        AI *get_ai();
        void update_ai(float dt);

    private:
        Player *player1 = nullptr;
        Player *player2 = nullptr;

        AI *ai = nullptr;

        float current_timer = 0.0f;

        // Gameplay values
        size_t cards_per_deck = 30;

        unsigned int turn;
        bool plr1_first = false;

        int starting_card_count = 5;

        bool ai_can_finish();
};
