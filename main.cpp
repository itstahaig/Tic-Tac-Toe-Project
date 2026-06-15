#include <iostream>
#include <fstream>

using namespace std;

// PROBLEM 01
class ticTacToe {
private:
    char** board;
    int N;
    int movesCount;
    char currentPlayer;

    void allocateBoard() {
        board = new char*[N];
        for (int i = 0; i < N; i++) {
            board[i] = new char[N];
            for (int j = 0; j < N; j++) {
                board[i][j] = ' ';
            }
        }
    }

    void deallocateBoard() {
        if (board != nullptr) {
            for (int i = 0; i < N; i++) {
                delete[] board[i];
            }
            delete[] board;
            board = nullptr;
        }
    }

public:
    // 1. Default Constructor
    ticTacToe() : N(3), movesCount(0), currentPlayer('X') {
        allocateBoard();
    }

    // 2. Parameterized Constructor
    ticTacToe(int size) : movesCount(0), currentPlayer('X') {
        N = (size >= 3) ? size : 3;
        allocateBoard();
    }

    // 3. Copy Constructor
    ticTacToe(const ticTacToe& other) : N(other.N), movesCount(other.movesCount), currentPlayer(other.currentPlayer) {
        allocateBoard();
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                board[i][j] = other.board[i][j];
            }
        }
    }

    // 4. Destructor
    ~ticTacToe() {
        deallocateBoard();
    }

    // Accessor
    int getSize() const { return N; }
    char getCurrentPlayer() const { return currentPlayer; }
    void setCurrentPlayer(char p) { currentPlayer = p; }
    char getCell(int r, int c) const { return board[r][c]; }

    // Assignment Operator Overloading
    ticTacToe& operator=(const ticTacToe& other) {
        if (this != &other) {
            deallocateBoard();
            N = other.N;
            movesCount = other.movesCount;
            currentPlayer = other.currentPlayer;
            allocateBoard();
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < N; j++) {
                    board[i][j] = other.board[i][j];
                }
            }
        }
        return *this;
    }

    // 7. Check if a move is valid
    bool isValidMove(int r, int c) const {
        return (r >= 0 && r < N && c >= 0 && c < N && board[r][c] == ' ');
    }

    // 6. Making a Move and Updating State
    bool playMove(int r, int c) {
        if (!isValidMove(r, c)) return false;
        board[r][c] = currentPlayer;
        movesCount++;
        return true;
    }

    void switchPlayer() {
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    // 8. Determine Winner after each move
    char determineWinner() {
        // Check Rows and Columns
        for (int i = 0; i < N; i++) {
            bool rowWin = true, colWin = true;
            for (int j = 1; j < N; j++) {
                if (board[i][j] == ' ' || board[i][j] != board[i][0]) rowWin = false;
                if (board[j][i] == ' ' || board[j][i] != board[0][i]) colWin = false;
            }
            if (rowWin && board[i][0] != ' ') return board[i][0];
            if (colWin && board[0][i] != ' ') return board[0][i];
        }

        // Check Main Diagonal
        bool diag1 = true;
        for (int i = 1; i < N; i++) {
            if (board[i][i] == ' ' || board[i][i] != board[0][0]) diag1 = false;
        }
        if (diag1 && board[0][0] != ' ') return board[0][0];

        // Check Anti-Diagonal
        bool diag2 = true;
        for (int i = 1; i < N; i++) {
            if (board[i][N - 1 - i] == ' ' || board[i][N - 1 - i] != board[0][N - 1]) diag2 = false;
        }
        if (diag2 && board[0][N - 1] != ' ') return board[0][N - 1];

        if (movesCount == N * N) return 'D'; // 'D' Draw
        return 'P'; // 'P' Pending
    }

    // 5. Stream Output (Displaying  Board)
    friend ostream& operator<<(ostream& os, const ticTacToe& game) {
        os << "\n   ";
        for (int j = 0; j < game.N; j++) os << j << "   ";
        os << "\n";

        for (int i = 0; i < game.N; i++) {
            os << i << " ";
            for (int j = 0; j < game.N; j++) {
                os << " " << (game.board[i][j] == ' ' ? '-' : game.board[i][j]) << " ";
                if (j < game.N - 1) os << "|";
            }
            os << "\n  ";
            if (i < game.N - 1) {
                for (int k = 0; k < game.N; k++) {
                    os << "---";
                    if (k < game.N - 1) os << "+";
                }
                os << "\n";
            }
        }
        return os;
    }

    // 9. File Stream Output Operator Overloading
    friend ofstream& operator<<(ofstream& ofs, const ticTacToe& game) {
        ofs << game.N << " " << game.currentPlayer << " " << game.movesCount << "\n";
        for (int i = 0; i < game.N; i++) {
            for (int j = 0; j < game.N; j++) {
                ofs << (game.board[i][j] == ' ' ? '-' : game.board[i][j]) << " ";
            }
            ofs << "\n";
        }
        return ofs;
    }

    // 9. File Input Operator Overloading (Load Game )
    friend ifstream& operator>>(ifstream& ifs, ticTacToe& game) {
        game.deallocateBoard();
        ifs >> game.N >> game.currentPlayer >> game.movesCount;
        game.allocateBoard();
        char cell;
        for (int i = 0; i < game.N; i++) {
            for (int j = 0; j < game.N; j++) {
                ifs >> cell;
                game.board[i][j] = (cell == '-' ? ' ' : cell);
            }
        }
        return ifs;
    }
};

// PROBLEM 02: ULTIMATE TIC TAC TOE CLASS
class ultimateTicTacToe {
private:
    ticTacToe* boards;     // 1D array of 9 sub-boards
    char metaBoard[3][3];  // Overarching macro board tracking sub-board wins
    int nextBoardIdx;      // Mandatory target board index (-1 means free choice)
    char currPlayer;       // Global dynamic player turn tracker ('X' or 'O')

public:
    // 1. Constructor
    ultimateTicTacToe() : nextBoardIdx(-1), currPlayer('X') {
        boards = new ticTacToe[9]; // Invokes default constructors making nine 3x3 boards
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                metaBoard[i][j] = '-';
            }
        }
    }

    // 2. Copy Constructor
    ultimateTicTacToe(const ultimateTicTacToe& other) {
        nextBoardIdx = other.nextBoardIdx;
        currPlayer = other.currPlayer;
        boards = new ticTacToe[9];
        for (int i = 0; i < 9; i++) {
            boards[i] = other.boards[i];
        }
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                metaBoard[i][j] = other.metaBoard[i][j];
            }
        }
    }

    // 3. Destructor
    ~ultimateTicTacToe() {
        delete[] boards; // Clears dynamic 9-object cluster safely
    }

    // 6. Check if an ultimate move selection follows structural game layout rules
    bool isValidUltimateMove(int boardNum, int r, int c) {
        if (boardNum < 0 || boardNum >= 9) return false;
        if (nextBoardIdx != -1 && boardNum != nextBoardIdx) return false;
        if (metaBoard[boardNum / 3][boardNum % 3] != '-') return false;
        return boards[boardNum].isValidMove(r, c);
    }

    // 5 & 7. Get move logic, process sub-board rules, and track winners
    void getMove() {
        int boardNum, r, c;
        bool moveApplied = false;

        while (!moveApplied) {
            if (nextBoardIdx != -1) {
                cout << "\nYou MUST play in Sub-Board [" << nextBoardIdx << "]\n";
                boardNum = nextBoardIdx;
            } else {
                cout << "\nFree Choice! Enter any active board number (0-8): ";
                cin >> boardNum;
            }

            cout << "Player " << currPlayer << ", enter row (0-2) and col (0-2) separated by space: ";
            cin >> r >> c;

            if (!isValidUltimateMove(boardNum, r, c)) {
                cout << "Invalid choice! Cell taken or restricted. Try again.\n";
                continue;
            }

            // Route dynamic state update commands down to sub-board instances
            boards[boardNum].setCurrentPlayer(currPlayer);
            boards[boardNum].playMove(r, c);
            moveApplied = true;

            // Update global macro boards if a small sub-grid is conquered
            char status = boards[boardNum].determineWinner();
            if (status == 'X' || status == 'O') {
                metaBoard[boardNum / 3][boardNum % 3] = status;
                cout << "\n*** Sub-Board " << boardNum << " won by " << status << "! ***\n";
            } else if (status == 'D') {
                metaBoard[boardNum / 3][boardNum % 3] = 'D'; // Locked out draw marker
            }

            // Restrict next turn placement using square alignment constraints
            int targetIdx = r * 3 + c;
            if (metaBoard[targetIdx / 3][targetIdx % 3] == '-') {
                nextBoardIdx = targetIdx;
            } else {
                nextBoardIdx = -1; // Next target cell is occupied; player receives free board choice
            }
        }

        // Pass control turn token to next opposing player context
        currPlayer = (currPlayer == 'X') ? 'O' : 'X';
    }

    // 7. Determine ultimate macro winner profile parameters
    char determineMetaWinner() {
        // Rows & Columns
        for (int i = 0; i < 3; i++) {
            if (metaBoard[i][0] != '-' && metaBoard[i][0] != 'D' && metaBoard[i][0] == metaBoard[i][1] && metaBoard[i][1] == metaBoard[i][2]) return metaBoard[i][0];
            if (metaBoard[0][i] != '-' && metaBoard[0][i] != 'D' && metaBoard[0][i] == metaBoard[1][i] && metaBoard[1][i] == metaBoard[2][i]) return metaBoard[0][i];
        }
        // Diagonals
        if (metaBoard[0][0] != '-' && metaBoard[0][0] != 'D' && metaBoard[0][0] == metaBoard[1][1] && metaBoard[1][1] == metaBoard[2][2]) return metaBoard[0][0];
        if (metaBoard[0][2] != '-' && metaBoard[0][2] != 'D' && metaBoard[0][2] == metaBoard[1][1] && metaBoard[1][1] == metaBoard[2][0]) return metaBoard[0][2];

        // Draw Evaluator Logic Loop
        bool freeCellsExist = false;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (metaBoard[i][j] == '-') freeCellsExist = true;
            }
        }
        if (!freeCellsExist) return 'D';

        return 'P'; // Game continues
    }

    // 4. Print complex compilation grid layout safely utilizing standard stream outputs
    friend ostream& operator<<(ostream& os, const ultimateTicTacToe& ut) {
        os << "\n======= ULTIMATE TIC-TAC-TOE BOARD =======\n";
        for (int bRow = 0; bRow < 3; bRow++) {
            for (int iRow = 0; iRow < 3; iRow++) {
                for (int bCol = 0; bCol < 3; bCol++) {
                    int idx = bRow * 3 + bCol;

                    if (ut.metaBoard[bRow][bCol] != '-') {
                        os << " " << ut.metaBoard[bRow][bCol] << " " << ut.metaBoard[bRow][bCol] << " " << ut.metaBoard[bRow][bCol];
                    } else {
                        for (int iCol = 0; iCol < 3; iCol++) {
                            char c = ut.boards[idx].getCell(iRow, iCol);
                            os << " " << (c == ' ' ? '-' : c) << " ";
                        }
                    }
                    if (bCol < 2) os << " || ";
                }
                os << "\n";
            }
            if (bRow < 2) os << "=========================================\n";
        }
        os << "==========================================\n";
        return os;
    }

    // 8. Overloaded system file streaming storage routine
    friend ofstream& operator<<(ofstream& out, const ultimateTicTacToe& ut) {
        out << ut.nextBoardIdx << " " << ut.currPlayer << "\n";
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                out << ut.metaBoard[i][j] << " ";
            }
            out << "\n";
        }
        for (int i = 0; i < 9; i++) {
            out << ut.boards[i]; // Directly streams data objects via nested child operator dependency
        }
        return out;
    }

    // 8. Overloaded system file streaming extraction routine
    friend ifstream& operator>>(ifstream& in, ultimateTicTacToe& ut) {
        in >> ut.nextBoardIdx >> ut.currPlayer;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                in >> ut.metaBoard[i][j];
            }
        }
        for (int i = 0; i < 9; i++) {
            in >> ut.boards[i]; // Directly loads data objects via nested child operator dependency
        }
        return in;
    }
};

// ============================================================================
// MAIN SYSTEM CONTEXT CONTROL DRIVER
// ============================================================================
int main() {
    int modeChoice;
    cout << "===============================================\n";
    cout << "  AIR UNIVERSITY - OOP LAB SYSTEM MAIN CONTEXT\n";
    cout << "===============================================\n";
    cout << "Select Game Mode:\n1. Basic N x N Tic Tac Toe (Q1)\n2. Ultimate Tic Tac Toe (Q2)\nEnter Choice: ";
    cin >> modeChoice;

    if (modeChoice == 1) {
        int playOpt;
        cout << "\n1. Start New Game\n2. Load Saved Game\nChoice: ";
        cin >> playOpt;

        ticTacToe* game = nullptr;
        if (playOpt == 2) {
            game = new ticTacToe();
            ifstream inFile("BasicGame.txt");
            if (inFile.is_open()) {
                inFile >> *game; // File stream loading usage
                inFile.close();
                cout << "Saved state parameters loaded successfully.\n";
            } else {
                cout << "No saved game trace profile found. Starting fallback 3x3 layout initialization.\n";
                playOpt = 1;
            }
        }

        if (playOpt == 1) {
            int n;
            cout << "Enter custom size parameter N (N>=3): ";
            cin >> n;
            game = new ticTacToe(n);
        }

        char status = 'P';
        while (status == 'P') {
            cout << *game;
            int r, c;
            cout << "\nPlayer " << game->getCurrentPlayer() << "'s turn.";
            cout << "\nEnter row and col (or input '-1 -1' to Save & Exit): ";
            cin >> r >> c;

            if (r == -1 && c == -1) {
                ofstream outFile("BasicGame.txt");
                if (outFile.is_open()) {
                    outFile << *game; // File stream saving usage
                    outFile.close();
                    cout << "Game saved successfully to 'BasicGame.txt'.\n";
                }
                break;
            }

            if (game->playMove(r, c)) {
                status = game->determineWinner();
                if (status == 'P') game->switchPlayer();
            } else {
                cout << "Illegal layout position chosen! Try coordinates again.\n";
            }
        }

        if (status != 'P') {
            cout << *game;
            if (status == 'D') cout << "\nGame Over: Structural Equilibrium Draw reached!\n";
            else cout << "\nVictory Established! Player " << status << " Wins!\n";
        }
        delete game; // Clear dynamic pointer memory tracking context safely
    }
    else if (modeChoice == 2) {
        int playOpt;
        cout << "\n1. Start New Ultimate Game\n2. Load Saved Ultimate Game\nChoice: ";
        cin >> playOpt;

        ultimateTicTacToe game;
        if (playOpt == 2) {
            ifstream inFile("UltimateGame.txt");
            if (inFile.is_open()) {
                inFile >> game; // File stream loading usage
                inFile.close();
                cout << "Ultimate Game state loaded successfully.\n";
            } else {
                cout << "No matching save profiles found. Starting fresh layout configuration.\n";
            }
        }

        char status = 'P';
        while (status == 'P') {
            cout << game;
            cout << "\nActions available:\n1. Make Move\n2. Save & Quit Game\nChoice: ";
            int action;
            cin >> action;

            if (action == 2) {
                ofstream outFile("UltimateGame.txt");
                if (outFile.is_open()) {
                    outFile << game; // File stream saving usage
                    outFile.close();
                    cout << "Ultimate Game saved successfully to 'UltimateGame.txt'.\n";
                }
                break;
            }

            game.getMove();
            status = game.determineMetaWinner();
        }

        if (status != 'P') {
            cout << game;
            if (status == 'D') cout << "\nThe Ultimate game ended in a Macro Draw!\n";
            else cout << "\nVictory Accomplished! Player " << status << " wins the Ultimate match!\n";
        }
    }

    cout << "\nSystem application safely closed down.\n";
    return 0;
}