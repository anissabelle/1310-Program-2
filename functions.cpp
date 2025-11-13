/******************************************************************************

	Title:			prog2.cpp
	Author: 		Anissa Sollman
	Date Created: 	02/28/2025
	Last Updated: 	03/11/2024
	Purpose: 		functions definitions for the UNO card game
*******************************************************************************/

#include "functions.h"
/* TODO: 
    - createPlayers
    - loadCards
    - dealCards
    - cardCheck
*/ 

//CREATE PLAYERS NOTES 
// read strings in from user for name
// create a Player object (NOT DYNAMICALLY ALLOCATED)
// and push it to your players vector
void createPlayers(vector<Player> &x, int numPlayers){

    string name;

    for(int i = 0; i < numPlayers; i++){
        cout << "\nWhat is Player " << (i+1) << "'s name? ";
        cin >> name;
        Player a;
        a.setName(name);
        x.push_back(a);
        cout << x.at(i).getName() << " was added to the player vector!";
    }
   
}

// LOADCARDS NOTES
// getting it to shuffle was a pain so giving that code to you
void loadCards(stack<Card>& x, string y) { 

    // TODO: add cards from file into deck stack
    ifstream inFile;
    string input1;
    string input2;
    vector <Card> unshuffled_vec;
    inFile.open(y);
    // read in from file, and push a Card (NOT DMA) to the vector
    int i = 0;
    while(getline(inFile, input1, '|')){ // Capturing color of card
        getline(inFile, input2, '\n'); // Capturing number of card
        unshuffled_vec.push_back(Card(input2, input1));
    }
    
    cout << "\nYour cards have been added from your file!";
    // given code to shuffle the "deck" 
    // shoutout to stack overflow! 
    // https://stackoverflow.com/questions/6926433/how-to-shuffle-a-stdvector
    shuffleDeck(x, unshuffled_vec); 

    inFile.close();
}

// DEALCARDS NOTES
// while players do not have 7 cards, take a card from the top of the deck
// and push it to their hand vector. 
// you will need to piecemeal quite a bit, so i'll start you off: 
// players_vector.at(index).addCard(temp); 
void dealCards(vector<Player>&players, stack<Card>&deck){

    cout << "\nDealing the cards...";
    for(int i = 0; i < players.size(); i++){ // For the number of players
        while(players.at(i).getHandSize() < 7){
            players.at(i).addCard(deck.top()); // Placing the top card into the player i's hand
            deck.pop(); // Remoce top element/card from stack
        }
    }
}


// cardCheck NOTES
// easiest function you'll write. 
// return true if the card is valid to play, false otherwise
// it is valid if it matches the color or the number of the top card. 
bool cardCheck(Card x, Card y){

    if(x.getColor() == y.getColor()){ // If the card matches top card's color
        return true;
    }
    else if(x.getNumber() == y.getNumber()){ // Or if the card matches the top card's number
        return true;
    }
    else{
        return false; // The card doesn't match either
    }

}


// GIVEN
// turn playedCards into a vector to pass to shuffleDeck
void shuffleDeckPrep(stack<Card>& deck, stack<Card>& played) { 
    vector<Card> unshuffled; 

    while(!played.empty()){
        unshuffled.push_back(played.top());
        played.pop(); 
    }
    shuffleDeck(deck, unshuffled); 

}

// GIVEN
// shuffle the deck 
void shuffleDeck(stack<Card>& deck, vector<Card>& unshuffled) { 

    while(!deck.empty()) { 
        unshuffled.push_back(deck.top());
        deck.pop(); 
    }
    auto rng = default_random_engine {};
    
    shuffle(begin(unshuffled), end(unshuffled), rng); 

    for (Card card : unshuffled) { 
        deck.push(card);
    }

    unshuffled.clear();
    
}


// GIVEN function to print currentCard with color :D 
// TESTED ON: 
// - WSL w Ubuntu Distro
// - Windows Terminal
// Does not work with default CMD / Powershell, need windows terminal womp womp
void currentCard(Card c) { 
    string outputColor;
    if(c.getColor() == "Red")
        outputColor = BRED; 
    else if (c.getColor() == "Blue")
        outputColor = BBLU; 
    else if (c.getColor() == "Yellow")
        outputColor = BYEL; 
    else 
        outputColor = BGRN; 

    cout << outputColor; 
    cout << setfill('-') << setw(9) << ""<< endl;
    cout << "|\t|" << endl;
    cout << "|   " << c.getColor().at(0) << c.getNumber() << "  |" << endl;
    cout << "|\t|" << endl;
    cout << setfill('-') << setw(9) << ""<< endl;


    cout << resetColor; 


}

// Player function definitions
void Player::setName(string name){
    this->name = name;
}

int Player::getHandSize(){
    return this->hand.size();
}

string Player::getName(){
    return this->name;
}

vector<Card>* Player::getHand(){
    return &hand;
}

void Player::removeCard(int index){
    
    this->hand.erase(hand.begin() +(index)); 

}


void Player::addCard(Card c){ 
    this->hand.push_back(c);
}