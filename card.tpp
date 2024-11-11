// Bryce Diedrich
// CS302 Program #2
// 2024-11-10
//
// This file implements the Node and Deck classes

#ifndef CARD_TPP
#define CARD_TPP

#include <iterator>
#include <stdexcept>
#include <vector>
#include <random>
#include <algorithm>

using namespace std;

/*
* Class: Node
*------------------------------------------------------------------------------------
*/

template <typename T>
Node<T>::Node(const T& data) 
  : data(data), next(nullptr), prev(nullptr) {}

template <typename T>
Node<T>::~Node() {}

/*
* Class: Deck
*------------------------------------------------------------------------------------
*/

// default Constructor
template <typename T>
Deck<T>::Deck()
  : head(nullptr), tail(nullptr) {}

// default destructor
template <typename T>
Deck<T>::~Deck() {
  deAllocate_rec(head);
}

// adds card to front of the deck
// args: T&
// return: n/a
template <typename T>
void Deck<T>::push_front(const T& card) {
  // allocate node with card as the data
  Node<T>* new_node = new Node<T>(card);

  // point new_node's next ptr to front of list
  // note: in the case of an empty list, this set new_node's next ptr to null
  new_node->next = head;

  // if list was not empty before new_node, adjust previous head node's prev ptr
  if(head != nullptr) {
    head->prev = new_node;
  }

  // adjust head ptr to point to new_node
  head = new_node;

  // if list was empty before new_node, we need to set tail ptr to new_node as well
  if(tail == nullptr) {
    tail = head;
  }
}

// adds card to the back of the deck
// args: T&
// return: n/a
template <typename T>
void Deck<T>::push_back(const T& card) {
  // allocate node with card as the data
  Node<T>* new_node = new Node<T>(card);

  // point new_node's prev ptr to back of list
  // note: in the case of an empty list, this set new_node's prev ptr to null
  new_node->prev = tail;

  // if list was not empty before new_node, adjust previous tails next ptr
  if(tail != nullptr) {
    tail->next = new_node;
  }

  // adjust tail ptr to point to new_node
  tail = new_node;

  // if list was empty before new_node, we need to set head ptr to new_node as well
  if(head == nullptr) {
    head = tail;
  }
}

// removes card from front of list
// args: n/a
// return: T&
template <typename T>
T Deck<T>::pop_front() {
  // throw exception for an empty deck
  if (head == nullptr) {
    throw std::out_of_range("Deck is empty");
  }

  // declare a tmp ptr 
  Node<T>* tmp = head;

  // declare generic data type and assign it the data of the head node
  // this is possible, due to = operator overloading in Card hierarchy
  T data = tmp->data;

  // move head ptr up one node
  head = head->next;

  // if list after pop is NONEMPTY, adjust prev ptr of new head node to null
  // as head nodes have no prev to point to
  if(head != nullptr) {
    head->prev = nullptr;
  }
  // otherwise, list is empty after pop, adjust tail accordingly
  else {
    tail = nullptr;
  }

  // deallocate previous head node
  delete tmp;
  return data;
}

// removes card from back of list
// args: n/a
// return: T&
template <typename T>
T& Deck<T>::pop_back() {
  // throw exception for an empty deck
  if (tail == nullptr) {
    throw std::out_of_range("Deck is empty");
  }

  // declare a tmp ptr to tail node
  Node<T>* tmp = tail;

  // declare generic data type and assign it the data of the tail node
  // this is possible, due to = operator overloading in Card hierarchy
  T& data = tmp->data;

  // move tail ptr back one node
  tail = tail->prev;

  // if list after pop is NONEMPTY, adjust next ptr of new tail node to null
  // as tail nodes have no next to point to
  if(tail != nullptr) {
    tail->next = nullptr;
  }
  // otherwise, list is empty after pop, adjust head accordingly
  else {
    head = nullptr;
  }

  // deallocate previous tail node
  delete tmp;
  return data;
}

// shuffles the deck
// args: n/a
// return: n/a
template <typename T>
void Deck<T>::shuffle() {
  // declare vector and fill it with node pointers from our deck
  vector<Node<T>*> nodes;
  fillVectorWithNodes_rec(head, nodes);

  // shuffle nodes vector with random device
  random_device rd;
  default_random_engine rng(rd());
  std::shuffle(nodes.begin(), nodes.end(), rng);

  // after shuffling, we rebuild the deck
  head = nullptr;
  tail = nullptr;
  // loop through nodes, push, and then delete at each element
  for(auto* node : nodes) {
    push_back(node->data);
    delete node;
  }
}

// tells if deck is empty
// args: n/a
// return: bool
template <typename T>
bool Deck<T>::isEmpty() {
  return head == nullptr;
}

// pops card from the front and adds it to the back
// args: n/a
// return: T&
template <typename T>
T Deck<T>::drawCard() {
  // throw exception if empty deck
  if(isEmpty()) {
    throw out_of_range("Deck is Empty");
  }

  // move head node to back of deck, then pop front node and return it's data
  push_back(head->data);
  //return pop_front();
  T card = pop_front();

  return card;
  
}

// generates a random deck
// args: deck size (int)
// return: n/a
template <typename T>
void Deck<T>::generateDeck(int deck_size) {
  // base case: ran deck_size number of times
  if(deck_size <= 0) {
    return;
  }

  // add randomly generated card to deck (uses base card constructor)
  // in most cases this should not be the version of generateDeck that you want
  push_back(T("NOTYPE", rand() % 3 + 1, "NOTYPE"));
  generateDeck(deck_size - 1);
}

// generates a random deck (specialized for AttackCard type)
// args: deck size (int)
// return: n/a
template <>
inline void Deck<AttackCard>::generateDeck(int deck_size) {
  // base case: ran deck_size number of times
  if(deck_size <= 0) {
    return;
  }

  // add randomly generated card to deck (using AttackCard constructor)
  // AttackCard(int element, string& description, int strength, int attack_speed)
  int strength = rand() % 20 + 5;
  int speed = rand() % 20 + 1;
  //cout << "In generateDeck for AttackCard, calling push_back with strength/speed = " << 
  push_back(AttackCard(rand() % 3 + 1, "Attack Cards are used to attack your opponent", strength, speed));

  // recursive call
  generateDeck(deck_size - 1);
}

// generates a random deck (specialized for DefenseCard type)
// args: deck size (int)
// return: n/a
template <>
inline void Deck<DefenseCard>::generateDeck(int deck_size) {
  // base case: ran deck_size number of times
  if(deck_size <= 0) {
    return;
  }

  // randomly generate a percentage boost
  double boost = (rand() / (double)RAND_MAX) * 20.0;

  // add randomly generated card to deck (using DefenseCard constructor)
  // DefenseCard(int element, string& description, double resistance_boost)
  push_back(DefenseCard(rand() % 3 + 1, "Defense cards are boost your resistance stat for one turn", boost));

  // recursive call
  generateDeck(deck_size - 1);
}

// generates a random deck (specialized for MagicCard type)
// args: deck size (int)
// return: n/a
template <>
inline void Deck<MagicCard>::generateDeck(int deck_size) {
  // base case: ran deck_size number of times
  if(deck_size <= 0) {
    return;
  }

  // randomly generate a percentage boost
  double boost = (rand() / (double)RAND_MAX) * 100.0;
  int element = rand() % 3 + 1;

  // add randomly generated card to deck (using DefenseCard constructor)
  // DefenseCard(int element, string& description, double resistance_boost)
  push_back(MagicCard(element, "Magic Cards can boost attack strength for one turn if the cards element matches the element of you attack card", boost));

  // recursive call
  generateDeck(deck_size - 1);
}

template <typename T>
void Deck<T>::display() const {
  display_rec(head);
}

template <typename T>
void Deck<T>::fillVectorWithNodes_rec(Node<T>* node, vector<Node<T>*>& nodes) {
  // base case: reached end of list, return
  if(node == nullptr) {
    return;
  }

  // add curent node to nodes vector
  nodes.push_back(node);

  // recursive step
  fillVectorWithNodes_rec(node->next, nodes);
}

// recursive helper to deallocate dynamic memory
template <typename T>
void Deck<T>::deAllocate_rec(Node<T>* node) {
  // keep calling recursive step until end of list, and delete node of return from call stack
  if(node != nullptr) {
    deAllocate_rec(node->next);
    delete node;
  }
}

template <typename T>
void Deck<T>::display_rec(Node<T>* node) const {
  if(node == nullptr) {
    return;
  }

  cout << node->data << endl;
  display_rec(node->next);
}
#endif
