// Bryce Diedrich
//
// This file defines the classes for the card objects

#include <string>

class Card {
public:
  Card(const std::string& name, int card_rank);
  Card(const Card& other);
  ~Card();

  bool operator==(const Card& other) const;
  bool operator!=(const Card& other) const;
  bool operator<(const Card& other) const;
  bool operator>(const Card& other) const;
  bool operator<=(const Card& other) const;
  bool operator>=(const Card& other) const;

  void displayInfo() const;

private:
  std::string name;
  int card_rank;
};

class AttackCard : public Card {
public:
  AttackCard(const std::string& name, int card_rank, int attack_rating);
  AttackCard(const AttackCard& other);
  ~AttackCard();

  void attack();
  void displayInfo() const;

private:
  int attack_rating;
};

class DefenseCard : public Card {
public:
  DefenseCard(const std::string& name, int card_rank, int defense_rating);
  DefenseCard(const DefenseCard& other);
  ~DefenseCard();

  void defend();
  void displayInfo() const;

private:
  int defense_rating;
};

class BuffCard : public Card {
public:
  BuffCard(const std::string& name, int card_rank, float percentage_buff);
  BuffCard(const BuffCard& other);
  ~BuffCard();

  void buff();
  void displayInfo() const;

private:
  float percentage_buff;
};
