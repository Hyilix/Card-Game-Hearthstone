#include "GameplayHandler.h"
#include "ai/ai.h"
#include "heroes/HeroShapes.h"
#include "player/Player.h"
#include "tween_system/TweenSystem.h"

GameplayHandler::GameplayHandler() {
    player1 = new Player();
    player2 = new Player();
    ai = new AI();

    turn = 0;
}

GameplayHandler::~GameplayHandler() {
    delete player1;
    delete player2;

    delete ai;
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

Hero *GameplayHandler::generate_random_hero(glm::ivec2 resolution) {
    HeroID id = (HeroID)(rand() % (int)HeroID::NO_HEROES);
    return new Hero(heroes::get(id), hero_shapes::build(resolution, id));

    // Force one
    // return new Hero(heroes::get(HeroID::Snowman), hero_shapes::build(resolution, HeroID::Snowman));
}

std::vector<Card *> GameplayHandler::generate_random_pile(glm::ivec2 resolution) {
    std::vector<Card *> pile;

    // Generate a random deck of cards
    for (size_t i = 0; i < cards_per_deck; i++) {
        CardID id = (CardID)(rand() % (int)CardID::NO_CARDS);
        pile.push_back(new Card((id), card_shapes::build(resolution, id)));
    }

    return pile;
}

void GameplayHandler::assign_pile_to_players(glm::ivec2 resolution) {
    std::vector<Card *> pile1 = generate_random_pile(resolution);
    std::vector<Card *> pile2 = generate_random_pile(resolution);

    player1->assign_pile(pile1);
    player2->assign_pile(pile2);

    player1->assign_hero(generate_random_hero(resolution));
    player2->assign_hero(generate_random_hero(resolution));

    for (auto c : pile1) {
        delete c;
    }
}

void GameplayHandler::deal_starting_cards() {
    for (int i = 0; i < starting_card_count; i++) {
        player1->take_new_card(true);
        player2->take_new_card(true);
    }
}

Player *GameplayHandler::current_player_turn() {
    return (turn & 1) ? player2 : player1;
}

Player *GameplayHandler::opposite_player_turn() {
    return (turn & 1) ? player1 : player2;
}

bool GameplayHandler::is_player1_turn() {
    return !(turn % 2);
}

bool GameplayHandler::is_player2_turn() {
    return turn & 1;
}

bool GameplayHandler::add_time(float time) {
    current_timer += time;

    // Your time is up, my time is now
    if (current_timer > TURN_DURATION) {
        current_timer = TURN_DURATION;
        return true;
    }

    return false;
}

float GameplayHandler::get_time() {
    return current_timer;
}

void GameplayHandler::advance_turn() {
    turn++;
    current_timer = 0;
    // Since all players start with 1 mana, don't add for the first time player 2 plays

    Player *current = current_player_turn();

    if (turn != 1) {
        current->add_mana();
    }
    current->set_to_take();
    current->activate_units();

    // Activate snowman special
    Hero *hero = current->get_hero();
    hero->update_hero_local_ability();
    if (hero->get_do_shield_gain()) {
        current->get_field()->add_shield((hero->get_max_hp() - hero->get_hp()) / hero->get_hp_trigger());
    }

    // Skip player2 turn for now
    // if (is_player2_turn()) {
    //     advance_turn();
    // }
}

AI *GameplayHandler::get_ai() {
    return ai;
}

void GameplayHandler::update_ai(float dt) {
    ai->add_timer(-dt);

    if (ai->get_timer() > 0 || TweenSystem::instance().busy()) {
        return;
    }

    AIState state = ai->current_action();

    int card_index;
    Unit *unit_to_play;
    std::vector<Unit *> legal_targets;

    Unit *unit_to_attack = nullptr;
    int best_score = -100000;
    int temp_score = -1;

    switch (state) {
        case AIState::DrawCard:
            printf("DrawCard\n");
            // Attempt to take new card
            if (player2->get_to_take() > 0 && player2->get_hand().size() < Player::MAX_DECK_SIZE) {
                player2->take_new_card();
            }

            // Prepare all cards to play
            ai->set_cards_to_play(ai->choose_cards_to_play(
                player2->get_hand(),
                player2->get_mana(),
                Player::MAX_DECK_SIZE - player2->get_field()->get_units().size()
            ));
            break;

        case AIState::PlayDeck:
            printf("PlayDeck\n");
            card_index = ai->get_next_card_to_play();
            if (card_index != -1) {
                player2->add_to_field(card_index);
            }
            break;

        case AIState::PlanAttack:
            printf("PlanAttack\n");
            ai->can_kill_hero = ai_can_finish();
            ai->set_units_to_play(player2->get_ready_units());
            break;

        case AIState::Attack:
            printf("Attack\n");
            unit_to_play = ai->get_next_unit_to_play();

            // No unit available to play
            if (unit_to_play == nullptr) {
                break;
            }

            // Attack the enemy hero straight up
            if (ai->can_kill_hero) {
                unit_to_play->combat(player1->get_hero());
                break;
            }

            // Get which target to attack with current unit
            legal_targets = player1->get_legal_targets();
            for (Unit *target : legal_targets) {
                temp_score = ai->score_attack(unit_to_play, target, target->is_hero());
                if (best_score < temp_score) {
                    best_score = temp_score;
                    unit_to_attack = target;
                }
            }

            // unit_to_attack should not be nullptr if there is a best_score > 0
            if (best_score > 0 && unit_to_attack != nullptr) {
                unit_to_play->combat(unit_to_attack);
            }

            break;

        case AIState::Done:
            printf("AdvanceTurn\n");
            advance_turn();
            break;

        default:
            printf("Hey, how'd I get here?\n");
    }

    ai->next_action();
    ai->reset_timer();
}

bool GameplayHandler::ai_can_finish() {
    int total = 0;
    for (Unit *u : player2->get_ready_units()) {
        total += u->get_damage();
    }

    return (!player1->get_field()->has_tank() && total >= player1->get_hero()->get_hp());
}
