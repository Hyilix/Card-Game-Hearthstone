#pragma once

#include <vector>
#include <utility>

#include "cards/Card.h"
#include "units/Unit.h"
#include "heroes/Hero.h"

enum class AIState {
    DrawCard,
    PlayDeck,
    PlanAttack,
    Attack,
    Done,

    NO_STATES
};

class AI {
    public:
        static constexpr float AI_ACTION_TIME = 0.4f;

        struct Target {
            Unit *unit;
            bool is_hero;
            int score;
        };

        AI();
        ~AI();

        std::vector<int> choose_cards_to_play(const std::vector <Card *> &hand, int mana, int free_slots);
        int score_attack(Unit *me, Unit *foe, bool is_foe_hero);

        void place_cards();
        void attack();

        float get_timer();
        void set_timer(float val);
        void add_timer(float val);
        void reset_timer();

        void set_cards_to_play(std::vector<int> cards);
        int get_next_card_to_play();

        void set_units_to_play(std::vector<Unit *> units);
        Unit *get_next_unit_to_play();

        AIState current_action();
        void next_action();

        bool can_kill_hero = false;

    private:
        float ai_timer = AI_ACTION_TIME;

        std::vector<int> cards_to_play;
        int card_index = 0;

        std::vector<Unit *> units_to_play;
        int unit_index = 0;

        AIState state = AIState::DrawCard;
};
