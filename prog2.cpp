/******************************************************************************

	Title:			driver.cpp
	Author: 		Anissa Sollman
	Date Created: 	02/28/2025
	Last Updated: 	03/11/2024
	Purpose: 		UNO card game

*******************************************************************************/

// TODO: includes
#include "functions.h"


int main() { 

    // TODO: define variables
    int numPlayers = 0;   // number of players
    int turn = 0;  // turn counter
    // winner flag
    bool hasWinner = false;
    // winner index
    int winnerIndex = 0;
    // card selection
    int cardChoice = 0;
    // valid card flag
    int numCards = 0;

    // TODO: define variables for game logic
    stack <Card> drawingDeck; // a stack of cards for the deck
    stack <Card> playedCards; // a stack of cards for "played" cards
    vector <Player> playerVector = {}; // a vector of players
    vector <Card> *currentHand = {}; // a vector of cards for the current hand

    // TODO: more game logic
    // create variables for current player and top card of played cards (will set later)
    Player currentPlayer;
    Card topCard; 

    // create players  
    cout << "How many players are playing UNO? Enter (2-4): ";
    cin >> numPlayers;
    while(!cin || numPlayers > 4 || numPlayers < 2){
        cin.clear(); //clears the error state
		//line below ignores the rest of the current line, up to '\n' or EOF - whichever comes first
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nPlease enter a number 2-4: ";
        cin >> numPlayers;
    }
    createPlayers(playerVector, numPlayers);
    // load cards from file
    string fileName;
    cout << "\n\nLoad in UNO cards from a file: ";
    cin.ignore();
    getline(cin, fileName);
    loadCards(drawingDeck, fileName);
    // deal cards to players
    dealCards(playerVector, drawingDeck);
    // place top card of deck into played cards to start the game
    playedCards.push(drawingDeck.top());
    drawingDeck.pop();
    // NOTE: .pop does not return anything. You will need to call .top() first to get something out

    // game logic 
    // everyone knows how while loops work i'm leaving this in
    cout << "\n\nUNO begins!";
    while(!hasWinner) { 

        // get current player and their hand 
        // I used modulus to get the current player
        // turn%numPlayers will give you the index of the current player
        currentPlayer = playerVector.at(turn%numPlayers); 

        // get current top card
        topCard = playedCards.top();
        cout << "\n\n" << currentPlayer.getName() << "'s Turn!\n";
        cout << "The top card is: " << topCard.getColor() << " " << topCard.getNumber() << endl;
        currentCard(topCard); // Prints out the top card

        // print hand and check if they have a valid card
        // i used a for each loop when I did this
        // easier logic in my opinion
        // remember to reset validCard and i for each player's turn
        cout << " Current Hand Size: ";
        cout << currentPlayer.getHandSize();
        bool match = false; // True if the card at i matches the top card's color or number
        currentHand = currentPlayer.getHand();
        for(int i = 0; i < currentPlayer.getHandSize(); i++){ // iterating through current player's hand
            cout << endl << (i+1) << ". "; 
            currentHand->at(i).printCardDetails(); // Prints the color and number of card
        }
        
        for(int i = 0; i < currentPlayer.getHandSize(); i++){ // Checking they have a valid card
            if(cardCheck(currentHand->at(i), topCard)){ // If the card is playable
                match = true;
                break; // gets us out of the loop if we find a match
            }
        }
        // if they have a valid card, play it
        // remove card from their hand
        // add it to playedCards
        if(match){
            cout << "\nSelect a card: ";
            cin >> cardChoice;
            while((cardChoice > currentPlayer.getHandSize()) || (cardChoice <= 0)){
                cout << "\nThat card does not exist!";
                cout << "\nPlease select a card in your hand: ";
                cin >> cardChoice;
            }
            cardChoice--; // cardChoice is decremented to match the correct index
            cout << "The card you are playing is: " << currentHand->at(cardChoice).getColor() << " " << currentHand->at(cardChoice).getNumber() << endl;
            while(match){
                if(cardCheck(currentHand->at(cardChoice), topCard)){ // If the card is playable
                    playedCards.push(currentHand->at(cardChoice));
                    currentPlayer.removeCard(cardChoice);
                    break; // Player played a card that matched, break out of the loop
                }
                else{ //User played invalid card choice but has a valid card option
                    while(!(cardCheck(currentHand->at(cardChoice), topCard))){
                        cout << "\nPlease play a card that matches the top card's number or color!";
                        cout << "\nSelect a card: ";
                        cin >> cardChoice;
                        while((cardChoice > currentPlayer.getHandSize()) || (cardChoice <= 0)){ // User input validation
                            cout << "\nThat card does not exist!";
                            cout << "\nPlease select a card in your hand: ";
                            cin >> cardChoice;
                        }
                        cardChoice--;
                        cout << "The card you are playing is: " << currentHand->at(cardChoice).getColor() << " " << currentHand->at(cardChoice).getNumber();
                    }
                }
            }
        }
        // if they don't, draw until they do
        // check if deck needs shuffled back in (call shuffleDeckPrep)
        // draw card until you get a playable card.
        // play drawn card

        if(!match){ // While player has no matching card
            cout << endl << endl <<  currentPlayer.getName() << " has no matches!";
            cout << "\nYou will draw until you find a match.";
            int addedCards = 0; // Number of cards added to player's hand

            do{
                if(drawingDeck.empty()){
                    cout << "\nThe drawing deck is empty! Reshuffling...";
                    shuffleDeckPrep(drawingDeck, playedCards);
                }
                currentHand->push_back(drawingDeck.top());
                drawingDeck.pop();
                addedCards++;
                if(cardCheck(currentHand->back(), playedCards.top())){ // if a matching card is found play the card
                    cout << endl << addedCards << " card(s) were added to your hand!";
                    cout << "\nPlaying the last card drawn: " << currentHand->back().getColor() << " " << currentHand->back().getNumber();
                    playedCards.push(currentHand->back());
                    currentHand->pop_back();
                    match = true;
                }
                else{
                    match = false;
                }
            }while(!match && !drawingDeck.empty());
        }

        // logic for ending game 
        // if player has 0 cards in hand
        if((currentPlayer.getHandSize()) == 0){
            winnerIndex = (turn%numPlayers); // the winnerIndex is equal to the current player's index in the array
            hasWinner = true;
        }
        // got stuck on this for a hot minute, so i'm giving you this
        // logic being: would not update player between turns unless I reassign it into the vector. :(
        playerVector.at(turn % numPlayers) = currentPlayer; 

        // increment turn
        turn++;
    }

    cout << "\nCONGRATS TO " << playerVector.at(winnerIndex).getName() << "! YOU WIN! " << endl; 

    return 0;

}

