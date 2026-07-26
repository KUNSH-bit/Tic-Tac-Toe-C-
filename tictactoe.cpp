#include <cstdlib>
#include <ctime>
#include <iostream>

using namespace std;

void OnePlayer();
void TwoPlayer();

class player {
private:
  string name;
  char marker;

public:
  player(string name, char marker) : name(name), marker(marker) {}
  string getName() const { return name; }
  char getMarker() const { return marker; }
};

class Board {
private:
  char grid[3][3];

public:
  Board() {
    char count = '1';
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        grid[i][j] = count++;
      }
    }
  }

  void Display() const {
    cout << "\n";
    cout << " " << grid[0][0] << " | " << grid[0][1] << " | " << grid[0][2] << "\n";
    cout << "---|---|---\n";
    cout << " " << grid[1][0] << " | " << grid[1][1] << " | " << grid[1][2] << "\n";
    cout << "---|---|---\n";
    cout << " " << grid[2][0] << " | " << grid[2][1] << " | " << grid[2][2] << "\n";
  }

  bool placemaker(int slot, char marker) {
    int row = (slot - 1) / 3;
    int col = (slot - 1) % 3;

    if (grid[row][col] != 'X' && grid[row][col] != 'O') {
      grid[row][col] = marker;
      return true;
    }
    return false;
  }

  bool CheckWin() {
    for (int i = 0; i < 3; i++) {
      if (grid[i][0] == grid[i][1] && grid[i][1] == grid[i][2]) {
        return true;
      }
    }

    for (int i = 0; i < 3; i++) {
      if (grid[0][1] == grid[1][i] && grid[1][i] == grid[2][i]) {
        return true;
      }
    }

    if (grid[0][0] == grid[1][1] && grid[1][1] == grid[2][2]) {
      return true;
    }

    if (grid[0][2] == grid[1][1] && grid[1][1] == grid[2][0]) {
      return true;
    }

    return false;
  }
};

int main() {
  int replay = 1;

  do {
    int Type;

    cout << "\n===============================" << endl;
    cout << "      TIC-TAC-TOE GAME        " << endl;
    cout << "===============================" << endl;
    cout << "Choose a gamemode:" << endl;
    cout << "1) Play against Computer" << endl;
    cout << "2) Play against another Player" << endl;
    cout << "Enter Choice (1-2): ";
    cin >> Type;

    if (Type == 1) {
      OnePlayer();
    } else {
      TwoPlayer();
    }

    cout << "\n-------------------------------" << endl;
    cout << "Do you want to play again?" << endl;
    cout << "1) Yes" << endl;
    cout << "2) No (Exit)" << endl;
    cout << "Enter Choice: ";
    cin >> replay;

  } while (replay == 1);

  cout << "\nThanks for playing! Goodbye!" << endl;
  return 0;
}

void OnePlayer() {
  // Seed the random number generator so each game plays differently
  srand(time(0));

  Board gameBoard;
  string playerName;
  char playerMarker, aiMarker;

  cin.ignore();
  cout << "\nEnter your name: ";
  getline(cin, playerName);

  cout << "Choose your marker (X or O): ";
  cin >> playerMarker;

  playerMarker = toupper(playerMarker);

  if (playerMarker == 'X') {
    aiMarker = 'O';
  } else {
    playerMarker = 'X';
    aiMarker = 'O';
  }

  player human(playerName, playerMarker);
  player ai("Computer AI", aiMarker);

  player currentPlayer = human;

  for (int turn = 0; turn < 9; turn++) {
    gameBoard.Display();

    if (currentPlayer.getMarker() == human.getMarker()) {

      int Move;
      cout << "\n"
           << human.getName() << " (" << human.getMarker() << ")'s turn. Enter spot (1-9): ";
      cin >> Move;

      bool success = gameBoard.placemaker(Move, human.getMarker());

      if (!success) {
        cout << "Invalid move or spot already taken! Try again." << endl;
        turn--; // Repeat this turn
        continue;
      }

    } else {
      // --- COMPUTER (AI) TURN ---
      cout << "\nComputer AI is thinking..." << endl;

      int aiMove;
      bool success = false;

      // Keep picking a random spot until placemaker returns true
      do {
        aiMove = (rand() % 9) + 1; // Generates random number from 1 to 9
        success = gameBoard.placemaker(aiMove, ai.getMarker());
      } while (!success);

      cout << "Computer AI picked spot " << aiMove << "!" << endl;
    }

    // --- CHECK WIN CONDITION ---
    if (gameBoard.CheckWin()) {
      gameBoard.Display();
      if (currentPlayer.getMarker() == human.getMarker()) {
        cout << "\n Congratulations " << human.getName() << "! You beat the Computer! " << endl;
      } else {
        cout << "\n The Computer AI won! Better luck next time! " << endl;
      }
      return;
    }

    // --- SWITCH TURNS ---
    if (currentPlayer.getMarker() == human.getMarker()) {
      currentPlayer = ai;
    } else {
      currentPlayer = human;
    }
  }

  // If 9 turns end with no winner
  gameBoard.Display();
  cout << "\nIt's a tie!" << endl;
}

void TwoPlayer() {
  Board gameBoard;

  string P1;
  string P2;
  char markerX = 'X';
  char markerO = 'O';
  int Move;

  cin.ignore();

  cout << "Enter the name of the first player (X):\n";
  getline(cin, P1);
  cout << "Enter the name of the second player (O):\n";
  getline(cin, P2);

  player player1(P1, 'X');
  player player2(P2, 'O');

  player currentPlayer = player1;

  for (int turn = 0; turn < 9; turn++) {

    gameBoard.Display();

    cout << currentPlayer.getName() << " " << currentPlayer.getMarker() << " Enter your move:";
    cin >> Move;

    bool success = gameBoard.placemaker(Move, currentPlayer.getMarker());

    if (!success) {
      cout << "Invalid move or spot already taken! Try again." << endl;
      turn--;
      continue;
    }

    if (gameBoard.CheckWin()) {
      gameBoard.Display();
      cout << "Congratulations  " << currentPlayer.getName() << " has won the game" << endl;
      return;
    }

    if (currentPlayer.getMarker() == 'X') {
      currentPlayer = player2;
    } else {
      currentPlayer = player1;
    }
  }
  gameBoard.Display();
  cout << "Its a tie lol!! You both are terrible" << endl;
  return;
}
