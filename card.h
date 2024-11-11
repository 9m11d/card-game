// Bryce Diedrich
// CS302 Program #2
// 2024-11-10
//
// This file defines the classes for the card objects

#ifndef CARD_H
#define CARD_H

#include <iostream>
#include <string>
#include <vector>

// forward declaration (used as arg in applyEffect methods)
class Player;

// class for exceptions related to invalid user input for cards
class InvalidCardData {
 public:
  std::string msg;
  InvalidCardData(const std::string& a_msg) : msg(a_msg) {}

};

// Base class: Card
// the card hierarchy will be responsible for three card types, their properties
// and actions
class Card {
public:
  // constructors/destructors, includes copy constructor to handle dyanamic memory
  Card();
  Card(const char* type, int element, const std::string& desc);
  Card(const Card& to_copy);
  ~Card();

  // returns a const cstring based on the element number
  const char* getElementName(int element) const;

  // assignment operator
  Card& operator=(const Card& other);

protected:
  // holds string for type of card
  char* type;
  // holds element type: 1 - "Lightning", 2 - "Fire", 3 - "Holy"
  int element;
  // string of card type description
  std::string description;

private:
  // helper function to ensure proper copying of char* data members
  void deepCopy(const char* type);
};

// Derived Class: AttackCard
// this class handles card objects of attack type
class AttackCard : public Card {
public:
  // contructors/destructors
  AttackCard();
  AttackCard(int element, const std::string& desc, int a_strength, int a_speed);
  AttackCard(const AttackCard& to_copy);
  ~AttackCard();

  // applies the attack effect on opponent player
  void applyEffect(Player& player) const;

  // operators for comparing attack cards
  // this comparison operates on the attack_speed attribute in order to tell
  // which attack card is "faster"
  bool operator==(const AttackCard& other) const;
  bool operator!=(const AttackCard& other) const;
  bool operator<(const AttackCard& other) const;
  bool operator>(const AttackCard& other) const;
  bool operator<=(const AttackCard& other) const;
  bool operator>=(const AttackCard& other) const;

  // addition operators
  AttackCard operator+(const AttackCard& other);
  AttackCard& operator+=(const AttackCard& other);

  // assignment operator
  AttackCard& operator=(const AttackCard& to_copy);

  // stream operators
  friend std::ostream& operator<<(std::ostream& os, const AttackCard& card);
  friend std::istream& operator>>(std::istream& is, AttackCard& card);

private:
  // indicates power of attack
  int strength;
  // indicates speed of attack (used to determine who attacks first)
  int attack_speed;
};

// Derived Class: DefenseCard
// this class handles card objects of defense type
class DefenseCard : public Card {
public:
  // constructors/destructors
  DefenseCard();
  DefenseCard(int element, const std::string& desc, double a_resistance);
  DefenseCard(const DefenseCard& to_copy);
  ~DefenseCard();

  // applies the defense effect on owning player
  void applyEffect(Player& player) const;

  // assignment operator
  DefenseCard& operator=(const DefenseCard& to_copy);

  // stream operators
  friend std::ostream& operator<<(std::ostream& os, const DefenseCard& card);
  friend std::istream& operator>>(std::istream& is, DefenseCard& card);

private:
  // percentage boost to resist attack (diminishes incoming attack strength)
  double resistance_boost;
};

// Derived Class: MagicCard
// this class handles card objects of magic type
class MagicCard : public Card {
public:
  // constructors/destructors
  MagicCard();
  MagicCard(int element, const std::string& desc, double a_resistance);
  MagicCard(const MagicCard& to_copy);
  ~MagicCard();

  // applies the magic effect on owning player
  void applyEffect(Player& player) const;

  // assignment operator
  MagicCard& operator=(const MagicCard& to_copy);
  
  // stream operators
  friend std::ostream& operator<<(std::ostream& os, const MagicCard& card);
  friend std::istream& operator>>(std::istream& is, MagicCard& card);

private:
  // provides percentage boosts to attack values (if element char* matches)
  double element_boost;
};

/*
*------------------------------------------------------------------------------------
*/

// Class: Node
// this class will be responsible for providing a node structure for card objects
// we will use template so that any of the derived card types can serve as the type
template <typename T>
class Node {
 public:
  // constructor
  Node(const T& data);
  // destructor
  ~Node();

  // template object
  T data;
  // next and prev pointers
  // note: instead of making these private members and creating corresponding getters/setters
  // we instead make these pointers public, as only the Deck class will have access to Node
  // objects. And so fr as encapsulation is concerned, private data with public geters/setters
  // is functionally equivalent to making the data public
  Node<T>* next;
  Node<T>* prev;
};

// Class: Deck
// this class will be responsible for providing a DLL of Node<T> objects via it's head and tail
// pointers. it will provide an interface for front and back queueing of Node's that will simulate
// the act of drawing cards on the top of a deck and returning them to the bottom once finished
template<typename T>
class Deck {
 public:
  // default constructor
  Deck();
  // destructor
  ~Deck();

  // add card to front of deck (head)
  void push_front(const T& card);
  // add card to back of deck (tail)
  void push_back(const T& card);
  // remove card from front of deck
  T pop_front();
  // remove card from back of deck
  T& pop_back();
  // shuffle the deck
  void shuffle();
  // boolean of if deck DLL is empty
  bool isEmpty();
  // draw card from front of deck
  T drawCard();
  // randomly generate a deck of cards
  void generateDeck(int deck_size);
  //
  void display() const;

 private:
  // head and tail pointers
  Node<T>* head;
  Node<T>* tail;

  // recursive helper for filling a vector of nodes
  void fillVectorWithNodes_rec(Node<T>* node, std::vector<Node<T>*>& nodes);
  // recursive helper for deallocating DLL
  void deAllocate_rec(Node<T>* node);
  // recursive helper to display deck
  void display_rec(Node<T>* node) const;
};

// include implementation of template classes (i.e. Node and Deck)
#include "card.tpp"

#endif
