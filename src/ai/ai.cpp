#include "ai.h"

AI::AI() {

}

AI::~AI() {

}

std::vector<int> AI::choose_cards_to_play(const std::vector<Card *> &hand, int mana, int free_slots) {
    int best_score = -1;
    unsigned best_mask = 0;
    size_t n = hand.size();

    for (unsigned mask = 1; mask < (1u << n); mask++) {
        int cost = 0;
        int value = 0;
        int count = 0;

        for (int i = 0; i < n; i++) {
            if (!(mask & (1u << i))) {
                continue;
            }
            cost += hand[i]->get_def()->mana_cost;
            value += hand[i]->card_value();
            count++;
        }
        if (cost > mana || count > free_slots) {
            continue;
        }

        int score = cost * 10 + value;
        if (score > best_score) {
            best_score = score;
            best_mask = mask;
        }
    }

    std::vector<int> out;
    for (int i = 0; i < n; i++) {
        if (best_mask & (1u << i)) {
            out.push_back(i);
        }
    }
    return out;
}

int AI::score_attack(Unit *me, Unit *foe, bool is_foe_hero) {
    // Take into account lifesteal
    bool kills = foe->get_hp() + foe->get_shield() + ((foe->is_lifesteal_active() ? foe->get_damage() : 0)) <= me->get_damage();
    bool dies = me->get_hp() + foe->get_shield() + ((me->is_lifesteal_active() ? me->get_damage() : 0)) <= foe->get_damage();

    // Prevent cheap hits on activated Queen
    if (is_foe_hero && foe->get_damage() == 0) {
        return me->get_damage() * 2;
    }

    int foe_value = foe->unit_value();
    int my_value = me->unit_value();

    if (kills && !dies) {
        return 100 + foe_value;
    }
    if (kills && dies) {
        return 50 + foe_value - my_value;
    }
    if (!kills && !dies) {
        return me->get_damage();
    }
    return -50;
}

float AI::get_timer() {
    return ai_timer;
}

void AI::set_timer(float val) {
    ai_timer = val;
}

void AI::add_timer(float val) {
    ai_timer += val;
}

void AI::reset_timer() {
    ai_timer = AI_ACTION_TIME;
}

void AI::set_cards_to_play(std::vector<int> cards) {
    cards_to_play = std::move(cards);
    card_index = 0;
}

int AI::get_next_card_to_play() {
    if (card_index >= cards_to_play.size()) {
        return -1;
    }
    return cards_to_play[card_index];
}

void AI::set_units_to_play(std::vector<Unit *> units) {
    units_to_play = std::move(units);
    unit_index = 0;
}

Unit *AI::get_next_unit_to_play() {
    if (unit_index >= units_to_play.size()) {
        return nullptr;
    }
    return units_to_play[unit_index];
}

AIState AI::current_action() {
    return state;
}

void AI::next_action() {
    // Finished drawing cards
    switch (state) {
        case AIState::DrawCard:
            state = AIState::PlayDeck;
            break;

        case AIState::PlayDeck:
            if (card_index < cards_to_play.size()) {
                card_index++;
            } else {
                state = AIState::PlanAttack;
            }
            break;

        case AIState::PlanAttack:
            state = AIState::Attack;
            break;

        case AIState::Attack:
            if (unit_index < units_to_play.size()) {
                unit_index++;
            } else {
                state = AIState::Done;
            }
            break;

        case AIState::Done:
            state = AIState::DrawCard;
            break;

        default:
            state = AIState::Done;
    }
}
