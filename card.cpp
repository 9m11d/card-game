// Bryce Diedrich
// CS302 Program #2
// 2024-11-10
//
// This file implements the Card hierarchy

#include "card.h"
#include "game_components.h"
#include <cstring>

using namespace std;

/*
* Base Class: Card
*------------------------------------------------------------------------------------
*/

// default constructor
Card::Card()
  : type(nullptr), element(0), description("EMPTYCARD") {}

// constructor
Card::Card(const char* a_type, int a_element, const std::string& a_desc)
  : element(a_element), description(a_desc) {
  // call deepCopy to handle char* data members
  deepCopy(a_type);
}

// copy constructor
Card::Card(const Card& to_copy)
  : element(to_copy.element), description(to_copy.description) {
  // call deepCopy to handle char* data members
  deepCopy(to_copy.type);
}

// destructor
Card::~Card() {
  delete[] type;
}

// base class assignment operator
// args: Card reference
// return: Card reference
Card& Card::operator=(const Card& to_copy) {
  // self assignment check
  if (this == &to_copy) {
    throw InvalidCardData("Self-assignment detected in Card");
  }

  // delete existing memory for type and element as they will be copied
  delete[] type;

  // call deepCopy helper
  deepCopy(to_copy.type);

  element = to_copy.element;

  // set description string to match other
  description = to_copy.description;

  // return calling object
  return *this;
}

const char* Card::getElementName(int element) const {
  switch (element) {
    case 1: return "Lightning";
    case 2: return "Fire";
    case 3: return "Holy";
    default: return "Unknown";
  }
}

// helper method to ensure proper copying of char* data members
void Card::deepCopy(const char* a_type) {
  // allocate char* strings of proper length for type and element
  type = new char[strlen(a_type) + 1];
  // copy strings from args into data members
  strcpy(type, a_type);
}

/*
* Derived Class: AttackCard
*------------------------------------------------------------------------------------
*/

// default constructor
AttackCard::AttackCard() 
  : Card("Attack", 1, "Default Attack Card"), strength(10), attack_speed(10) {}

// constructor
AttackCard::AttackCard(int a_element, const string& a_desc, int a_strength, int a_speed)
  : Card("Attack Card", a_element, a_desc), strength(a_strength), attack_speed(a_speed) {}

// copy constructor
AttackCard::AttackCard(const AttackCard& to_copy)
  : Card(to_copy), strength(to_copy.strength), attack_speed(to_copy.attack_speed) {}

AttackCard::~AttackCard() {}

// applies the effect of attacking the opponent player based on AttackCard attributes
// args: Player reference
// return: n/a
void AttackCard::applyEffect(Player& player) const {
  // calls the applyAttack player method, passing the cards strength and element values
  player.applyAttack(strength, element);
}

// overrides == operator
// args: AttackCard reference
// return: bool
bool AttackCard::operator==(const AttackCard& other) const {
  // return true if attack_speed vaues are equal
  return attack_speed == other.attack_speed;
}

// overrides != operator
// args: AttackCard reference
// return: bool
bool AttackCard::operator!=(const AttackCard& other) const {
  // invert the return value of ==
  return !(*this == other);
}

// overrides < operator
// args: AttackCard reference
// return: bool
bool AttackCard::operator<(const AttackCard& other) const {
  return attack_speed < other.attack_speed;
}

// overrides > operator
// args: AttackCard reference
// return: bool
bool AttackCard::operator>(const AttackCard& other) const {
  return attack_speed > other.attack_speed;
}

// overrides <= operator
// args: AttackCard reference
// return: bool
bool AttackCard::operator<=(const AttackCard& other) const {
  return attack_speed <= other.attack_speed;
}

// overrides >= operator
// args: AttackCard reference
// return: bool
bool AttackCard::operator>=(const AttackCard& other) const {
  return attack_speed >= other.attack_speed;
}

// overrides >= operator
// args: AttackCard reference
// return: AttackCard reference
AttackCard& AttackCard::operator=(const AttackCard& to_copy) {
  // self assignment check
  if (this == &to_copy) {
    throw InvalidCardData("Self-assignment detected in AttackCard");
  }

  // call base class = operator
  Card::operator=(to_copy);

  // set AttackCard specific values
  strength = to_copy.strength;
  attack_speed = to_copy.attack_speed;

  return *this;
}

// overides +
// args: AttackCard ref
// return: AttackCard ref
AttackCard AttackCard::operator+(const AttackCard& other) {
  return AttackCard(this->element, 
                    this->description, 
                    this->strength + other.strength, 
                    this->attack_speed);
}

// overides +
// args: AttackCard ref
// return: AttackCard ref
AttackCard& AttackCard::operator+=(const AttackCard& other) {
  this->strength += other.strength;
  return *this;
}

// overides << operator
// args: ostream reference, AttackCard reference
// return: ostream reference
ostream& operator<<(ostream& os, const AttackCard& card) {
  // format os ouput
  os << "Element = " << card.getElementName(card.element) << ", "
     << "Strength = " << card.strength << ", "
     << "Speed = " << card.attack_speed << endl;

  return os;
}

// overides << operator
// args: ostream reference, AttackCard reference
// return: ostream reference
istream& operator>>(istream& is, AttackCard& card) {
  try {
    // declare placeholder variables
    int element;
    string description;
    int strength = 0;
    int attack_speed = 0;


    // get element value from user
    cout << "Enter Element: ";
    if(!(is >> element) || element < 1 || element > 3) {
      throw InvalidCardData("Invalid element value, must be an integer between 1 and 3");
    }
    cout << endl;

    // get element value from user
    cout << "Enter Description: ";
    is >> description;
    cout << endl;

    // get strength value from user
    cout << "Enter Strength: ";
    if(!(is >> strength) || strength <= 0) {
      throw InvalidCardData("Invalid strength value, must be an integer between greater than 0");
    }
    cout << endl;

    // get attack_speed value from user
    cout << "Enter Attack Speed: ";
    if(!(is >> attack_speed) || attack_speed <= 0) {
      throw InvalidCardData("Invalid attack speed value, must be an integer between greater than 0");
    }
    cout << endl;

    // create temporary AttackCard object and then set card equal to it
    AttackCard tmp(element, description, strength, attack_speed);
    card = tmp;
  }
  catch(const InvalidCardData& e) {
    cerr << "Error: " << e.msg << endl;
  }

  return is;
}

/*
* Derived Class: DefenseCard
*------------------------------------------------------------------------------------
*/

DefenseCard::DefenseCard() 
  : Card("Defense", 1, "Default Defense Card"), resistance_boost(0.0) {}


DefenseCard::DefenseCard(int a_element, const string& a_desc, double a_resistance)
  : Card("Defense", a_element, a_desc), resistance_boost(a_resistance) {}

DefenseCard::DefenseCard(const DefenseCard& to_copy)
  : Card(to_copy), resistance_boost(to_copy.resistance_boost) {}

DefenseCard::~DefenseCard() {}

void DefenseCard::applyEffect(Player &self) const {
  self.applyDefense(resistance_boost);
}

// overrides >= operator
// args: DefenseCard reference
// return: DefenseCard reference
DefenseCard& DefenseCard::operator=(const DefenseCard& to_copy) {
  // self assignment check
  if (this == &to_copy) {
    throw InvalidCardData("Self-assignment detected in DefenseCard");
  }

  // call base class = operator
  Card::operator=(to_copy);

  // set DefenseCard specific values
  resistance_boost = to_copy.resistance_boost;

  return *this;
}

// overides << operator
// args: ostream reference, DefenseCard reference
// return: ostream reference
ostream& operator<<(ostream& os, const DefenseCard& card) {
  os << "Element = " << card.getElementName(card.element) << ", "
     << "Resistance = : " << card.resistance_boost << "%" << endl;

  return os;
}

// overides << operator
// args: ostream reference, DefenseCard reference
// return: ostream reference
istream& operator>>(istream& is, DefenseCard& card) {
  try {
    int element;
    string description;
    double resistance_boost;


    // get element value from user
    cout << "Enter Element: ";
    if(!(is >> element) || element < 1 || element > 3) {
      throw InvalidCardData("Invalid resistance value, must be an integer between 1 and 3");
    }
    cout << endl;

    // get element value from user
    cout << "Enter Description: ";
    is >> description;
    cout << endl;

    // get strength value from user
    cout << "Enter Strength: ";
    if(!(is >> resistance_boost) || resistance_boost <= 0) {
      throw InvalidCardData("Invalid resistance value, must be an decimal value between greater than 0");
    }
    cout << endl;

    // create temporary AttackCard object and then set card equal to it
    DefenseCard tmp(element, description, resistance_boost);
    card = tmp;
  }
  catch(const InvalidCardData& e) {
    cerr << "Error: " << e.msg << endl;
  }

  return is;
}

/*
* Derived Class: MagicCard
*------------------------------------------------------------------------------------
*/

// default constructor
MagicCard::MagicCard() 
  : Card("Magic", 1, "Default Magic Card"), element_boost(0.0) {}

// constructor
MagicCard::MagicCard(int a_element, const string& a_desc, double a_boost)
  : Card("Magic", a_element, a_desc), element_boost(a_boost) {}

// copy constructor
MagicCard::MagicCard(const MagicCard& to_copy) 
  : Card(to_copy), element_boost(to_copy.element_boost) {}

MagicCard::~MagicCard() {}

void MagicCard::applyEffect(Player& self) const {
  self.applyMagic(element);
}

// overrides >= operator
// args: MagicCard reference
// return: MagicCard reference
MagicCard& MagicCard::operator=(const MagicCard& to_copy) {
  // self assignment check
  if (this == &to_copy) {
    throw InvalidCardData("Self-assignment detected in MagicCard");
  }

  // call base class = operator
  Card::operator=(to_copy);

  // set MagicCard specific values
  element_boost = to_copy.element_boost;

  return *this;
}

// overides << operator
// args: ostream reference, MagicCard reference
// return: ostream reference
ostream& operator<<(ostream& os, const MagicCard& card) {
  os << "Element = " << card.getElementName(card.element) << endl;

  return os;
}

// overides << operator
// args: ostream reference, MagicCard reference
// return: ostream reference
istream& operator>>(istream& is, MagicCard& card) {
  try {
    int element;
    string description;
    double element_boost = 0.0;


    // get element value from user
    cout << "Enter Element: ";
    if(!(is >> element) || element < 1 || element > 3) {
      throw InvalidCardData("Invalid element value, must be an integer between 1 and 3");
    }
    cout << endl;

    // get element value from user
    cout << "Enter Description: ";
    is >> description;
    cout << endl;

    // get element_boost value from user
    cout << "Enter Element Boost: ";
    if(!(is >> element_boost) || element_boost <= 0) {
      throw InvalidCardData("Invalid resistance value, must be a decimal value greater than 0");
    }
    cout << endl;

    // create temporary AttackCard object and then set card equal to it
    MagicCard tmp(element, description, element_boost);
    card = tmp;
  }
  catch(const InvalidCardData& e) {
    cerr << "Error: " << e.msg << endl;
  }

  return is;
}
