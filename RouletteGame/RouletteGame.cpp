#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <iomanip>
#include <windows.h>

using namespace std;

// Funktion som låter spelaren välja insats
int chooseBet() {
    int bet;

    while (true) {
        cout << "Choose your bet: 100, 300, or 500: ";
        cin >> bet;

        // Hanterar fel input (t.ex. bokstäver)
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        // Kontrollerar att insatsen är ett giltigt val
        if (bet == 100 || bet == 300 || bet == 500) {
            return bet;
        }

        cout << "Wrong bet. Try again.\n";
    }
}
// Funktion som låter spelaren välja speltyp
char chooseBetType() {
    char choice;

    while (true) {
        cout << "Bet on color or number? (c/n): ";
        cin >> choice;
        // c = color, n = number

        // Hanterar fel input (t.ex. om användaren skriver något konstigt)
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (choice == 'c' || choice == 'n') {
            return choice;
        }

        cout << "Wrong choice. Try again.\n";
    }
}

// Funktion för färgspel
// Returnerar vinstsumman, eller 0 om spelaren förlorar
int playColorBet(int bet) {
    char color;
    int winningColor = rand() % 2; // 0 = red, 1 = black

    while (true) {
        cout << "Choose color red or black (r/b): ";
        cin >> color;

        // Hanterar fel input
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        // Kontrollerar att spelaren väljer r eller b
        if (color == 'r' || color == 'b') {
            break;
        }

        cout << "Wrong color. Try again.\n";
    }

    cout << "Winning color: ";
    cout << (winningColor == 0 ? "red\n" : "black\n");

    // Kontrollerar om spelarens färg matchar vinnande färg
    if ((color == 'r' && winningColor == 0) ||
        (color == 'b' && winningColor == 1)) {
        return bet * 2;
    }

    return 0;
}

// Funktion för nummerspel
// Returnerar vinstsumman, eller 0 om spelaren förlorar
int playNumberBet(int bet) {
    int number;
    int winningNumber = rand() % 36 + 1; // Slumpar tal mellan 1 och 36

    while (true) {
        cout << "Choose number 1-36: ";
        cin >> number;

        // Hanterar fel input (t.ex. bokstäver)
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        // Kontrollerar att numret är inom rätt intervall
        if (number >= 1 && number <= 36) {
            break;
        }

        cout << "Wrong number. Try again.\n";
    }

    cout << "Winning number: " << winningNumber << endl;

    // Kontrollerar om spelarens nummer är samma som vinnarnumret
    if (number == winningNumber) {
        return bet * 10;
    }

    return 0;
}

void printLine() {
    cout << "========================================\n";
}

void printTitle(string title) {
    cout << "\n";
    printLine();
    cout << title << endl;
    printLine();
}

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void resetColor() {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
}
 // Funktion som visar huvudmenyn
 int showMenu() {
     int choice;
     
     while (true) {

         setColor(14); // Gul
         printTitle("ROULETTE MENU");
         cout << "1. Play game\n";
         cout << "2. Rules\n";
         cout << "3. Exit\n";
         resetColor();

         cout << "Choose option: ";
         cin >> choice;

         if (cin.fail()) {
             cin.clear();
             cin.ignore(1000, '\n');
             cout << "Invalid input. Try again.\n";
             continue;
         }

         if (choice >= 1 && choice <= 3) {
             return choice;
         }

         cout << "Wrong choice. Try again.\n";
     }
 }

 // Funktion som kör hela spelet inklusive saldo, statistik och restart
 void playGame() {
     char restart = 'j';

     while (restart == 'j') {  // 🔁 restart-loop

         int saldo = 1000; // Spelarens startsaldo
         char playAgain = 'j'; // Styr om spelet ska fortsätta
         int wins = 0;
         int losses = 0;
         int totalBet = 0;
         int totalWon = 0;

         // 🎮 Spel-loop
         while (playAgain == 'j' && saldo > 0) {

             setColor(11); // Cyan
             printTitle("WELCOME TO ROULETTE");
             resetColor();

             if (saldo > 700) {
                 setColor(10); // grön
             }
             else if (saldo > 300) {
                 setColor(14); // gul
             }
             else {
                 setColor(12); // röd
             }
             cout << "Your saldo: " << saldo << " kr\n";
             resetColor();
             

             int bet = chooseBet();

             if (bet > saldo) {
                 cout << "You don't have enough money.\n";
                 continue;
             }

             saldo -= bet;
             totalBet += bet;

             cout << "You placed a bet of " << bet << " kr\n";
             cout << "Saldo after bet: " << saldo << " kr\n";

             char betType = chooseBetType();
             int winnings = 0;

             if (betType == 'c') {
                 winnings = playColorBet(bet);
             }
             else {
                 winnings = playNumberBet(bet);
             }

             if (winnings > 0) {
                 setColor(10); // Grön
                 cout << "You won " << winnings << " kr!\n";
                 resetColor();

                 wins++;
                 totalWon += winnings;
             }
             else {
                 setColor(12); // Röd
                 cout << "You lost " << bet << " kr.\n";
                 resetColor();

                 losses++;
             }

             saldo += winnings;

             cout << "New saldo: " << saldo << " kr\n";
             cout << "Stats -> Wins: " << wins << " | Losses: " << losses << endl;

             cout << "\nPlay again? (j/n): ";
             cin >> playAgain;
         }

         if (saldo <= 0) {
             cout << "You are out of money!\n";
         }

         setColor(12); // röd
         printTitle("GAME OVER");
         resetColor();

         printTitle("GAME STATS");

         setColor(11); // cyan/blå
         cout << "Wins: " << wins << endl;
         cout << "Losses: " << losses << endl;
         cout << "Total bet: " << totalBet << " kr\n";
         cout << "Total won: " << totalWon << " kr\n";
         resetColor();

         int net = totalWon - totalBet;

         // Färg + utskrift i samma block
         if (net >= 0) {
             setColor(10); // grön
             cout << "Net result: +" << net << " kr\n";
         }
         else {
             setColor(12); // röd
             cout << "Net result: " << net << " kr\n";
         }

         resetColor();

         // Beräknar och visar vinstprocent
         int totalGames = wins + losses;

         if (totalGames > 0) {
             double winRate = (double)wins / totalGames * 100;

             setColor(11); // cyan/blå
             cout << "Win rate: " << fixed << setprecision(1) << winRate << " %\n";
             resetColor();
         }

         cout << "Restart game? (j/n): ";
         cin >> restart;
     }
 }

 int main() {
     srand(time(0));

     bool running = true;

     while (running) {
         int menuChoice = showMenu();

         if (menuChoice == 1) { // Menyval 1: Spela
             playGame();
         }
         else if (menuChoice == 2) { // Menyval 2: Regler
             setColor(13); // Magenta
             printTitle("RULES");
             resetColor();

             cout << "Start saldo: 1000 kr\n";
             cout << "You can bet 100, 300 or 500 kr.\n";
             cout << "Color bet gives x2.\n";
             cout << "Number bet gives x10.\n";
             cout << "If saldo reaches 0, game over.\n";
             cout << endl;
             
         }
         else if (menuChoice == 3) { // Menyval 3: Avsluta
             running = false;
         }
     }

     cout << "Thanks for playing!\n";
     return 0;
 }