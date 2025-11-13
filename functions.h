//function prototypes for prog2

#pragma once
// USER DEFINED INCLUDES
#include "Player.h"
#include "ANSI_color-codes.h"

// C++ INCLUDES 
// giving these bc who knows lol 
#include<iomanip>
#include<stack>
#include<queue>
#include<vector>
#include<fstream>
#include<algorithm>
#include<random>
#include<cstdlib>
#include<string>
#include<iostream>

using namespace std; 

// GIVEN FUNCTION PROTOTYPES 
void shuffleDeck(stack<Card>& deck, vector<Card>& unshuffled);
void shuffleDeckPrep(stack<Card>& deck, stack<Card>& played);
void currentCard(Card c);

// TODO : FUNCTION PROTOTYPES
bool cardCheck(Card, Card);
void loadCards(stack<Card>&, string);
void dealCards(vector<Player>&, stack<Card>&);
void createPlayers(vector<Player>&, int);