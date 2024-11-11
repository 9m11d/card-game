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
#include "card.h"
#include <cstdlib>
#include <exception>
#include <stdexcept>

using namespace std;

// default constructor
Player::Player() 
  : name("NONAME"), hp(100), resistance(0.0), elemental_weakness(0.0) {}

// constructor
Player::Player(string& a_name, int a_hp, double a_resistance, int a_element)
  : name(a_name), hp(a_hp), resistance(a_resistance), elemental_weakness(a_element) {}

Player& Player::operator=(const Player& to_copy) {
  // self assignment check
  if(this == &to_copy) {
    return *this;
  }

  name = to_copy.name;
  hp = to_copy.hp;
  resistance = to_copy.resistance;
  elemental_weakness = to_copy.elemental_weakness;

  return *this;
}

void Player::applyAttack(int attack_strength, int element) {
  // if resistance exceeds 100%, just use 100% for effective resistance
  double effective_resistance = (resistance > 100) ? 100.0 : resistance;
  // calculate damage value
  // this multiplies attack_strength by a percentage between 0 and 100%
  double damage = attack_strength * ((100.0 - effective_resistance) / 100.0);

  // if element of attack card equals current elemental weakness is is increased by 20%
  if(element == elemental_weakness) {
    damage = damage + (damage * .50);
    cout << "Elemental Bonus of 50% applied to attack against " << name << "!" << endl;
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
  cout << "Player: " << name << endl;
  cout << "HP: " << hp << endl;
  cout << "Active Resistance: " << resistance << "%" << endl;
  switch (elemental_weakness) {
    case 1: 
      cout << "Active Weakness: Lightning"; 
      break;
    case 2: 
      cout << "Active Weakness: Fire"; 
      break;
    case 3: 
      cout << "Active Weakness: Holy"; 
      break;
    default:
      cout << "No Active weakness!";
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

Game::Game() 
  : turn_count(0) {
  try {
    string player1_name;
    string player2_name;

    cout << "Enter name for Player 1: ";
    getline(std::cin, player1_name);

    cout << "Enter name for Player 2: ";
    getline(std::cin, player2_name);

    // initiate players via constructor
    player1 = Player(player1_name, 100, 10.0, 1);  // 1 = Lightning
    player2 = Player(player2_name, 100, 10.0, 2);  // 2 = Fire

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
  }
  catch(const InvalidCardData& e) {
    cerr << "Error: " << e.msg << endl;
  }
  catch(const out_of_range& e) {
    cerr << "Error: " << e.what() << endl;
  }
  catch(...) {
    cerr << "Unknown Error!" << endl;
  }
}

void Game::startGame() {
  // holds user response
  char response = 'y';

  cout << "-----------------------------------------------------------------------------" << endl;
  cout << "                              BATTLE CARDS                                   " << endl;
  cout << "-----------------------------------------------------------------------------" << endl;
  cout << endl;
  cout << UNDERLINE("Rules:") << endl;
  cout << "1. Each Player has three decks (Defense, Magic, and Attack)" << endl;
  cout << "2. Defense Cards have a resistance value that sets your personal resistance stat for one turn" << endl;
  cout << "3. Magic Cards have an element type that sets your elemental weakness (Lightning, Fire, or Holy) for that turn" << endl;
  cout << "4. Attack Cards have an element type, an attack strength, and an attack speed" << endl;
  cout << "     - If element type matches your opponents active elemental weakness, you get a 50% boost to damage" << endl;
  cout << "     - Attack strength is used to calculate attack damage" << endl;
  cout << "     - Attack speed determines who attacks first (player with higher attack speed card attacks first)" << endl;
  cout << "5. At each turn you draw one card from each deck and apply your Defense and Magic cards for that turn" << endl;
  cout << "6. Once both players have applied their Defense and Magic cards you move to the attack phase of the turn" << endl;
  cout << "7. During the attack phase, players HP is depleted in the attack order (recall the Attack Speed)" << endl;
  cout << "8. Once cards are used they a returned to the bottom of your deck, and you draw again for the next turn" << endl;
  cout << "9. Turns repeat until a player has 0 HP left" << endl;
  cout << endl;
  cout << player1.getName() << ": Press Enter to start game...";
  cin.ignore();

  do {
    playTurn();
    ++turn_count;

    // check if any player won, and if anyone did, output win message and exit game loop
    if(!player1.isAlive()) {
      cout << player2.getName() << " Wins! Now exiting game..." << endl;
      break;
    }
    if(!player2.isAlive()) {
      cout << player1.getName() << " Wins! Now Exiting game..." << endl;
      break;
    }
    
    cout << "Enter 'y' to draw cards for next turn or any other letter to quit the game: ";
    cin >> response;
    cin.ignore();
  }while(response == 'y' || response == 'Y');

  cout << "Game over..." << endl;
}

void Game::updateScreen(DefenseCard defense_card1,
                  DefenseCard defense_card2,
                  MagicCard magic_card1,
                  MagicCard magic_card2,
                  AttackCard attack_card1,
                  AttackCard attack_card2) {
  // clear screen and print turn header
  system("clear");
  cout << "-----------------------------------------------------------------------------" << endl;
  cout << "                              TURN " << turn_count + 1 << "                  " << endl;
  cout << "-----------------------------------------------------------------------------" << endl;

  // display stats and cards for player 1
  cout << endl;
  player1.display();
  //cout << endl << UNDERLINE(player1.getName()) << UNDERLINE("'s Cards") << endl << endl;
  cout << UNDERLINE("Cards") << endl;
  cout << "Defense Card: ";
  cout << defense_card1;
  cout << "Magic Card: ";
  cout << magic_card1;
  cout << "Attack Card: ";
  cout << attack_card1;
  cout << endl;
  cout << "-----------------------------------------------------------------------------" << endl;
  cout << endl;

  // display stats and cards for player 1
  player2.display();
  //cout << endl << UNDERLINE(player2.getName()) << UNDERLINE("'s Cards") << endl << endl;
  cout << UNDERLINE("Cards") << endl;
  cout << "Defense Card: ";
  cout << defense_card2;
  cout << "Magic Card: ";
  cout << magic_card2;
  cout << "Attack Card: ";
  cout << attack_card2;
  cout << endl;
  cout << "-----------------------------------------------------------------------------" << endl;
  cout << endl;
  cout << "Game Events Summary" << endl;
}

void Game::playTurn() {
  try {
    // draw cards
    DefenseCard defense_card1 = defense_deck1.drawCard();
    DefenseCard defense_card2 = defense_deck2.drawCard();
    MagicCard magic_card1 = magic_deck1.drawCard();
    MagicCard magic_card2 = magic_deck2.drawCard();
    AttackCard attack_card1 = attack_deck1.drawCard();
    AttackCard attack_card2 = attack_deck2.drawCard();

    // clear screen and keep player stats and current cards at top of screen
    updateScreen(defense_card1, defense_card2, magic_card1, magic_card2, attack_card1, attack_card2);

    // ask player to continue before applying Magic and Defense card effects
    cout << player1.getName() << ": Press Enter to play Magic and Defense cards...";
    cin.ignore();

    // apply DefenseCard and MagicCard card effects for player 1
    defense_card1.applyEffect(player1);
    magic_card1.applyEffect(player1);
    cout << player1.getName() << ": Press Enter to update stats...";
    cin.ignore();
    updateScreen(defense_card1, defense_card2, magic_card1, magic_card2, attack_card1, attack_card2);

    // ask player to continue before applying Magic and Defense card effects
    cout << player2.getName() << ": Press Enter to play Magic and Defense cards...";
    cin.ignore();

    // apply DefenseCard and MagicCard card effects for player 2
    defense_card2.applyEffect(player2);
    magic_card2.applyEffect(player2);
    cout << player2.getName() << ": Press Enter to update stats...";
    cin.ignore();
    updateScreen(defense_card1, defense_card2, magic_card1, magic_card2, attack_card1, attack_card2);

    cout << "Either Player: Press Enter to move to attack phase...";
    cin.ignore();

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


    //cout << player1.getName() << ": Press Enter to update stats...";
    //cin.ignore();
    //updateScreen(defense_card1, defense_card2, magic_card1, magic_card2, attack_card1, attack_card2);
  } 
  catch (const InvalidCardData& e) {
    cerr << "Error: " << e.msg << endl;
  }
  catch (const out_of_range& e) {
    cerr << "Deck error: " << e.what() << endl;
  }
  catch (...) {
    cerr << "Unknown error!" << endl;
  }
}

bool Game::checkWinCondition() {
  if(player1.isAlive() == false) {
    cout << player2.getName() << " wins!" << endl;
  }
  else if(player2.isAlive() == false) {
    cout << player1.getName() << " wins!" << endl;
  }

  return true;
}
