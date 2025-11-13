// Player class for prog2.cpp

#ifndef Player_h
#define Player_h

#include"Card.h"
#include<string>
#include<vector>
#include <algorithm>

using namespace std;

class Player{ // Player class holds their name and card hand

    private:
        string name;
        vector <Card> hand;

    public:
        Player(){ // Constructor
            this->hand = {};
            this->name = "";
        }
        void setName(string);
        int getHandSize();
        string getName();
        vector<Card>* getHand();
        void removeCard(int);
        void addCard(Card);

};
#endif