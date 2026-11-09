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
    return !(turn & 0);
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
    if (turn != 1) {
        current_player_turn()->add_mana();
    }
    current_player_turn()->set_to_take();
    current_player_turn()->activate_units();

    // Skip player2 turn for now
    if (is_player2_turn()) {
        advance_turn();
    }
}

