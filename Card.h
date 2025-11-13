// Card class for prog2

#ifndef Card_h
#define Card_h

#include <string>
#include<iostream>

using namespace std;

class Card{ // Card class holds a single card's number and color

    private:
        string number, color;

    public:
        Card(){ // Default constructor
            this->number = "";
            this->color = "";
        }

        Card(string x, string y){ // Overloaded constructor
            this->number = x;
            this->color = y;
        }
        string getColor(){
            return this->color;
        }
        string getNumber(){
            return this->number;
        }
        void printCardDetails(){
            cout << getColor() << " - " << getNumber();
        }
};

#endif