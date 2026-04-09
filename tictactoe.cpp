#include <iostream>

using namespace std;

// Using global variables to keep the logic easy to follow
char grid[3][3];
char activePlayer;

// Sets up the board with numbers 1-9
void setupBoard() {
    char count = '1';
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            grid[r][c] = count++;
        }
    }
}

// Renders the board in a clean, professional format
void renderBoard() {
    cout << "\n    Current Board" << endl;
    cout << "     1   2   3" << endl; // Column headers for extra clarity
    for (int r = 0; r < 3; r++) {
        cout << " " << r + 1 << "  "; // Row headers
        for (int c = 0; c < 3; c++) {
            cout << " " << grid[r][c] << " ";
            if (c < 2) cout << "|";
        }
        cout << endl;
        if (r < 2) cout << "    ---|---|---" << endl;
    }
    cout << endl;
}

// Checks if someone managed to get three in a row
bool hasWinner() {
    for (int i = 0; i < 3; i++) {
        // Checking Rows and Columns using the loop index
        if (grid[i][0] == grid[i][1] && grid[i][1] == grid[i][2]) return true;
        if (grid[0][i] == grid[1][i] && grid[1][i] == grid[2][i]) return true;
    }
    // Checking Diagonals
    if (grid[0][0] == grid[1][1] && grid[1][1] == grid[2][2]) return true;
    if (grid[0][2] == grid[1][1] && grid[1][1] == grid[2][0]) return true;

    return false;
}

// Checks if the grid is full with no winner
bool isDraw() {
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (grid[r][c] != 'X' && grid[r][c] != 'O') return false;
        }
    }
    return true;
}

void startNewGame() {
    setupBoard();
    activePlayer = 'X';
    bool sessionActive = true;

    while (sessionActive) {
        renderBoard();
        int input;
        cout << ">> Player " << activePlayer << ", pick a spot (1-9): ";
        cin >> input;

        // Smart mapping: translates 1-9 into 2D coordinates (row/col)
        int r = (input - 1) / 3;
        int c = (input - 1) % 3;

        if (input < 1 || input > 9 || grid[r][c] == 'X' || grid[r][c] == 'O') {
            cout << "Invalid move. That spot is either taken or out of bounds. Try again." << endl;
            continue;
        }

        grid[r][c] = activePlayer;

        if (hasWinner()) {
            renderBoard();
            cout << "Congratulations! Player " << activePlayer << " dominates the board!" << endl;
            sessionActive = false;
        } else if (isDraw()) {
            renderBoard();
            cout << "It's a tie! Neither player could get the edge." << endl;
            sessionActive = false;
        } else {
            // Swap player turn
            activePlayer = (activePlayer == 'X') ? 'O' : 'X';
        }
    }
}

int main() {
    int menuChoice;

    while (true) {
        cout << "\n===============================" << endl;
        cout << "       TIC-TAC-TOE ELITE       " << endl;
        cout << "===============================" << endl;
        cout << " 1. Start New Match" << endl;
        cout << " 2. Game Instructions" << endl;
        cout << " 3. Quit" << endl;
        cout << "-------------------------------" << endl;
        cout << "Selection: ";
        cin >> menuChoice;

        if (menuChoice == 1) {
            startNewGame();
        } else if (menuChoice == 2) {
            cout << "\nINSTRUCTIONS:" << endl;
            cout << "Input the number shown on the grid to claim that spot." << endl;
            cout << "Get three marks in a row (vertical, horizontal, or diagonal) to win." << endl;
        } else if (menuChoice == 3) {
            cout << "Closing game... See you next time!" << endl;
            break;
        } else {
            cout << "Not a valid option. Please choose 1-3." << endl;
        }
    }

    return 0;
}
