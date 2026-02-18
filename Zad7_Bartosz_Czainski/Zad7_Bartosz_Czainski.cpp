// Zad7_Bartosz_Czainski.cpp : Ten plik zawiera funkcję „main”. W nim rozpoczyna się i kończy wykonywanie programu.
//

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

int deposit = 1;
int stake = 1;

class Card {
public:
    Card() {

    }
    Card(char c, int v, bool i) : color(c), valueOfCard(v), isHidden(i) {

    }

    char color;
    int valueOfCard;
    bool isHidden = true;

};

class Player {
public:

    Player() {

    }
    
    Player(int ch, int ca, bool f, int n, Card c) : choice(ch), cash(ca), isFold(f), number(n), cards(c) {
        
    }

    void Call() {
        deposit += stake;
        cash -= stake;
    }

    void Fold() {
        isFold = true;
    }

    void Raise(int extra) {
        stake += extra;
        deposit += stake;
        cash -= stake;
    }


    int choice;
    int cash = 1000;
    bool isFold = false;
    int number;
    Card cards[2];
    bool isWon = false;

};


char colors[2] = { 'R', 'B' };
int playerNumber = 1;
vector <Card> cards;
Card fiveCards[5];
bool isFinished = false;
Player player1;
Player player2;
int randomNumber;
int amountOfCards = 52;
int extraTwo;
int lineofFiveCards = 0;

void Initialization();
void Input();
void Update();
void Render();
void Shutdown();

int main()
{
    Initialization();
    while (isFinished == false) {
        Input();
        Update();
        Render();
    }
    Shutdown();
}

void Initialization() {
    cout << "Poker: One Pair" << endl;
    srand((unsigned) time(NULL));
    for (int i = 0; i < 13; i++) {
        cards.push_back(Card(colors[0], i + 1, true));
    }
    for (int i = 0; i < 13; i++) {
        cards.push_back(Card(colors[1], i + 1, true));
    }
    for (int i = 0; i < 13; i++) {
        cards.push_back(Card(colors[0], i + 1, true));
    }
    for (int i = 0; i < 13; i++) {
        cards.push_back(Card(colors[1], i + 1, true));
    }
    randomNumber = rand() % amountOfCards;
    player1.cards[0] = cards[randomNumber];
    cards.erase(cards.begin() + randomNumber);
    amountOfCards--;
    randomNumber = rand() % amountOfCards;
    player1.cards[1] = cards[randomNumber];
    cards.erase(cards.begin() + randomNumber);
    amountOfCards--;
    randomNumber = rand() % amountOfCards;
    player2.cards[0] = cards[randomNumber];
    cards.erase(cards.begin() + randomNumber);
    amountOfCards--;
    randomNumber = rand() % amountOfCards;
    player2.cards[1] = cards[randomNumber];
    cards.erase(cards.begin() + randomNumber);
    amountOfCards--;
}
void Input() {

    if (player1.isFold == false) {
        cout << "Player 1" << endl;
        cout << "1. Fold, 2. Check, 3. Call, 4. Raise" << endl;
        do {
            cout << "Choose: ";
            cin >> player1.choice;
        } while (player1.choice < 1 || player1.choice > 4);
        if (player1.choice == 1) {
            player1.isFold = true;
        }
        else if (player1.choice == 3) {
            player1.Call();
        }
        else if (player1.choice == 4) {
            do {
                cout << "Raise: ";
                cin >> extraTwo;
            } while (extraTwo <= 0 || extraTwo >= 101);
            player1.Raise(extraTwo);
        }
        else {

        }
    }
    if (player2.isFold == false) {
        cout << "Player 2" << endl;
        cout << "1. Fold, 2. Check, 3. Call, 4. Raise" << endl;
        player2.choice = rand() % 3 + 1;
        cout << "Choice: " << player2.choice << endl;
        if (player2.choice == 1) {
            player2.isFold = true;
        }
        else if (player2.choice == 3) {
            player2.Call();
        }
        else if (player2.choice == 4) {
            
            cout << "Raise: ";
            extraTwo = rand() % 100 + 1;
            cout << extraTwo << endl;
            player2.Raise(extraTwo);
        }
        else {

        }
    }
    
}
void Update() {
    if (lineofFiveCards != 5) {
        if (lineofFiveCards < 3) {
            for (int i = 0; i < 3; i++) {
                randomNumber = rand() % amountOfCards;
                fiveCards[i] = cards[randomNumber];
                fiveCards[i].isHidden = false;
                cards.erase(cards.begin() + randomNumber);
                amountOfCards--;
                lineofFiveCards++;
            }
        }
        else if (lineofFiveCards >= 3) {
            randomNumber = rand() % amountOfCards;
            fiveCards[lineofFiveCards] = cards[randomNumber];
            fiveCards[lineofFiveCards].isHidden = false;
            cards.erase(cards.begin() + randomNumber);
            amountOfCards--;
            lineofFiveCards++;
        }
    }
    else if (player1.isFold == true) {
        player2.isWon = true;
        isFinished = true;

    }
    else if (player2.isFold == true) {
        player1.isWon = true;
        isFinished = true;

    }
    else {
        player1.cards[0].isHidden = false;
        player1.cards[1].isHidden = false;
        player2.cards[0].isHidden = false;
        player2.cards[1].isHidden = false;
        if (player1.isFold == false) {
            for (int i = 0; i < 5; i++) {
                if (player1.cards[0].valueOfCard == fiveCards[i].valueOfCard) {
                    player1.isWon = true;
                    break;
                }
            }
        }
        if (player2.isFold == false) {
            for (int i = 0; i < 5; i++) {
                if (player2.cards[0].valueOfCard == fiveCards[i].valueOfCard) {
                    player2.isWon = true;
                }
            }
        }
        isFinished = true;
    }

}
void Render() {

    cout << "Deposit: " << deposit << endl;
    cout << "Amount of cards: " << cards.size() << endl;
    cout << "Cards: " << endl;
    for (int i = 0; i < lineofFiveCards; i++) {
        cout << fiveCards[i].color << endl;
        cout << fiveCards[i].valueOfCard << endl;
        cout << fiveCards[i].isHidden << endl;
        cout << "--------------------" << endl;
    }
    cout << "Player 1 Cash: " << player1.cash << endl;
    cout << "Player 1 Cards: " << endl;
    for (int i = 0; i < 2; i++) {
        cout << player1.cards[i].color << endl;
        cout << player1.cards[i].valueOfCard << endl;
        cout << player1.cards[i].isHidden << endl;
        cout << "--------------------" << endl;
    }
    cout << "Player 2 Cash: " << player2.cash << endl;
    cout << "Player 2 Cards: " << endl;
    for (int i = 0; i < 2; i++) {
        cout << player2.cards[i].color << endl;
        cout << player2.cards[i].valueOfCard << endl;
        cout << player2.cards[i].isHidden << endl;
        cout << "----------------------" << endl;
    }

    


    if (player1.isWon == true) {
        cout << "Player 1 is won!" << endl;

    }
    if (player2.isWon == true) {
        cout << "Player 2 is won!" << endl;

    }

}
void Shutdown() {
    exit(0);
}

// Uruchomienie programu: Ctrl + F5 lub menu Debugowanie > Uruchom bez debugowania
// Debugowanie programu: F5 lub menu Debugowanie > Rozpocznij debugowanie

// Porady dotyczące rozpoczynania pracy:
//   1. Użyj okna Eksploratora rozwiązań, aby dodać pliki i zarządzać nimi
//   2. Użyj okna programu Team Explorer, aby nawiązać połączenie z kontrolą źródła
//   3. Użyj okna Dane wyjściowe, aby sprawdzić dane wyjściowe kompilacji i inne komunikaty
//   4. Użyj okna Lista błędów, aby zobaczyć błędy
//   5. Wybierz pozycję Projekt > Dodaj nowy element, aby utworzyć nowe pliki kodu, lub wybierz pozycję Projekt > Dodaj istniejący element, aby dodać istniejące pliku kodu do projektu
//   6. Aby w przyszłości ponownie otworzyć ten projekt, przejdź do pozycji Plik > Otwórz > Projekt i wybierz plik sln
