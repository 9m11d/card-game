// Bryce Diedrich
// CS302 Program #2
// 2024-11-10
//
// This file implements the Player and Game classes

/*
* Class: Player
*------------------------------------------------------------------------------------
*/

#include "game_components.h"

using namespace std;

// default constructor
Player::Player(string& a_name, int a_hp, double a_resistance, int a_element)
  : name(a_name), hp(a_hp), resistance(a_resistance), elemental_weakness(a_element) {}

void Player::applyAttack(int attack_strength, int element) {
  // if resistance exceeds 100%, just use 100% for effective resistance
  double effective_resistance = (resistance > 100) ? 100.0 : resistance;
  // calculate damage value
  // this multiplies attack_strength by a percentage between 0 and 100%
  double damage = attack_strength * ((100.0 - effective_resistance) / 100.0);

  // if element of attack card equals current elemental weakness is is increased by 20%
  if(element == elemental_weakness) {
    damage *= 0.20;
    cout << "Elemental Bonus of 20% applied to attack!" << endl;
  }

  // deplete hp by damage
  hp -= (int)damage;

  // make sure hp does not go below 0
  if(hp < 0) {
    hp = 0;
  }
  
  cout << name << " takes " << (int)damage << " damage!" << endl;
}

void Player::applyDefense(double resistance_boost) {
  // set resistance based on resistance_boost
  resistance = resistance_boost;

  cout << "Set " << name << "'s resistance to " << resistance << "!" << endl;
}

void Player::applyMagic(int element) {
  // set players elemental weakness 
  elemental_weakness = element;

  switch (elemental_weakness) {
    case 1: 
      cout << "Set " << name << "'s weakness to Lightning!"; 
      break;
    case 2: 
      cout << "Set " << name << "'s weakness to Fire!"; 
      break;
    case 3: 
      cout << "Set " << name << "'s weakness to Holy!"; 
      break;
  }
  cout << endl;
}

void Player::display() {
  cout << name << endl;
  cout << "HP: " << hp << endl;
  cout << "Active Resistance: " << resistance << "%" << endl;
  cout << "Weakness (num): " << elemental_weakness << endl;
  switch (elemental_weakness) {
    case 1: 
      cout << "Current Weakness: Lightning"; 
      break;
    case 2: 
      cout << "Current Weakness: Fire"; 
      break;
    case 3: 
      cout << "Current Weakness: Fire"; 
      break;
    default:
      cout << "No weakness!";
  }
  cout << endl;
}

bool Player::isAlive() const {
  return hp > 0;
}

const string& Player::getName() const {
  return name;
}
/*
* Class: Game
*------------------------------------------------------------------------------------
*/

Game::Game(const Player& p1, const Player& p2)
  : player1(p1), player2(p2) {}

void Game::startGame() {
  cout << "Initializing game between " << player1.getName() << " and " << player2.getName() << "..." << endl;

  // hold the turn count
  int turn_count = 0;

  // generate and shuffle the decks
  attack_deck1.generateDeck(DECK_SIZE);
  attack_deck2.generateDeck(DECK_SIZE);
  defense_deck1.generateDeck(DECK_SIZE);
  defense_deck2.generateDeck(DECK_SIZE);
  magic_deck1.generateDeck(DECK_SIZE);
  magic_deck2.generateDeck(DECK_SIZE);

  attack_deck1.shuffle();
  attack_deck2.shuffle();
  defense_deck1.shuffle();
  defense_deck2.shuffle();
  magic_deck1.shuffle();
  magic_deck2.shuffle();

  cout << "Magic Deck 1 " << endl << endl;
  magic_deck1.display();
  cout << "Magic Deck 2 " << endl << endl;
  magic_deck2.display();


  while(checkWinCondition()) {
    cout << "--------Turn " << turn_count + 1 << " Start--------" << endl;
    playTurn();
    ++turn_count;
  }
}

void Game::playTurn() {
  // apply DefenseCard and MagicCard
  cout << "Applying Defense and Magic card effects..." << endl;
  defense_deck1.drawCard().applyEffect(player1);
  magic_deck1.drawCard().applyEffect(player1);
  defense_deck2.drawCard().applyEffect(player2);
  magic_deck2.drawCard().applyEffect(player2);

  cout << "After applying Defense and Magic Cards, player stats are as follows..." << endl;
  player1.display();
  player2.display();

  AttackCard& attack_card1 = attack_deck1.drawCard();
  AttackCard& attack_card2 = attack_deck2.drawCard();

  if(attack_card1 > attack_card2) {
    cout << player1.getName() << " attacks first!" << endl;
    attack_card1.applyEffect(player2);
    if(player2.isAlive()) {
      attack_card2.applyEffect(player1);
    }
  }
  else {
    cout << player2.getName() << " attacks first!" << endl;
    attack_card2.applyEffect(player1);
    if(player1.isAlive()) {
      attack_card1.applyEffect(player2);
    }
  }

  cout << "Press Enter to move to the next turn...";
  cin.ignore();
}

bool Game::checkWinCondition() {
  if(!player1.isAlive()) {
    cout << player2.getName() << " wins!" << endl;
  }
  else if(!player2.isAlive()) {
    cout << player1.getName() << " wins!" << endl;
  }

  return true;
}
