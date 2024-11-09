// Bryce Diedrich
// CS302 Program #2
// 2024-11-10
//
// This file defines the player and game classes

#ifndef GAME_COMPONENTS_H
#define GAME_COMPONENTS_H

#include "card.h"

const int DECK_SIZE = 15;

// Class: PLayer
// this class is responsible for player stats, and modifying those
// stats based on cards each turn
class Player {
 public:
  Player(std::string& name, int hp, double resistance, int active_element);

  // methods for applying effects of each card
  void applyAttack(int strength, int element);
  void applyDefense(double resistance_boost);
  void applyMagic(int element);
  // displays player stats
  void display();
  // tells if hp reaches 0
  bool isAlive() const;
  // returns name
  const string& getName() const;

 private:
  // holds players name
  std::string name;
  // holds players health points
  int hp;
  // used to resist strength of opponents attack
  double resistance;
  // boost players attack (depending on magic card element)
  int elemental_weakness;
};

// Class: Game
// this class is responsible for deck and player data and for
// implementing the game logic
class Game {
 public:
  Game(const Player& p1, const Player& p2);

  // generates and shuffles deck, then starts game loop
  void startGame();
  // checks if any player won
  bool checkWinCondition();
 private:
  // player objects
  Player player1;
  Player player2;

  // deck objects
  Deck<AttackCard> attack_deck1;
  Deck<AttackCard> attack_deck2;
  Deck<DefenseCard> defense_deck1;
  Deck<DefenseCard> defense_deck2;
  Deck<MagicCard> magic_deck1;
  Deck<MagicCard> magic_deck2;

  // handles the logic of a single turn
  void playTurn();
};

#endif
