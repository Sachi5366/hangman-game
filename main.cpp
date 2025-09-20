#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

// Function to choose a random word from a list
string getRandomWord() {
    vector<string> words = {"computer", "hangman", "programming", "cplusplus", "github"};
    srand(time(0));
    int index = rand() % words.size();
    return words[index];
}

// Function to display the current state of the word
void displayWord(const string &word, const vector<bool> &guessed) {
    for (size_t i = 0; i < word.length(); i++) {
        if (guessed[i])
            cout << word[i] << " ";
        else
            cout << "_ ";
    }
    cout << endl;
}

// Function to check if the word is fully guessed
bool isWordGuessed(const vector<bool> &guessed) {
    for (bool b : guessed) {
        if (!b) return false;
    }
    return true;
}

int main() {
    string word = getRandomWord();
    vector<bool> guessed(word.length(), false);
    vector<char> triedLetters;
    int attempts = 6;
    char guess;

    cout << "Welcome to Hangman!" << endl;

    while (attempts > 0) {
        cout << "\nWord: ";
        displayWord(word, guessed);
        cout << "Tried letters: ";
        for (char c : triedLetters) cout << c << " ";
        cout << "\nAttempts left: " << attempts << endl;

        cout << "Enter your guess: ";
        cin >> guess;

        // Convert to lowercase if needed
        if (guess >= 'A' && guess <= 'Z') guess += 32;

        // Check if already tried
        bool alreadyTried = false;
        for (char c : triedLetters) {
            if (c == guess) {
                alreadyTried = true;
                break;
            }
        }

        if (alreadyTried) {
            cout << "You already tried '" << guess << "'. Try another letter." << endl;
            continue;
        }

        triedLetters.push_back(guess);

        // Check if guess is correct
        bool correct = false;
        for (size_t i = 0; i < word.length(); i++) {
            if (word[i] == guess) {
                guessed[i] = true;
                correct = true;
            }
        }

        if (!correct) {
            cout << "Wrong guess!" << endl;
            attempts--;
        }

        if (isWordGuessed(guessed)) {
            cout << "\nCongratulations! You guessed the word: " << word << endl;
            break;
        }
    }

    if (!isWordGuessed(guessed)) {
        cout << "\nGame Over! The word was: " << word << endl;
    }

    return 0;
}
