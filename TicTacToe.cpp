// Tic-Tac-Toe (X-O) - console version.  Build: g++ -std=c++17 tictactoe.cpp -o ttt
// Run game: ./ttt      Run tests: ./ttt --test
#include <iostream>
#include <vector>
#include <memory>
#include <utility>
#include <algorithm>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// ---------------- Board ----------------
class Board {
    char cells[9];
public:
    Board() { reset(); }
    void reset() { for (char &c : cells) c = ' '; }
    bool isEmpty(int p) const { return p >= 0 && p < 9 && cells[p] == ' '; }
    bool place(int p, char mark) {          // validated move
        if (!isEmpty(p)) return false;
        cells[p] = mark;
        return true;
    }
    char winner() const {                   // 'X', 'O' or ' '
        static const int L[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
        for (auto &l : L)
            if (cells[l[0]] != ' ' && cells[l[0]] == cells[l[1]] && cells[l[1]] == cells[l[2]])
                return cells[l[0]];
        return ' ';
    }
    bool isFull() const { for (char c : cells) if (c == ' ') return false; return true; }
    vector<int> emptyCells() const {
        vector<int> v;
        for (int i = 0; i < 9; i++) if (cells[i] == ' ') v.push_back(i);
        return v;
    }
    void print() const {
        cout << "\n";
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                int i = r * 3 + c;
                cout << " " << (cells[i] == ' ' ? char('1' + i) : cells[i]) << " ";
                if (c < 2) cout << "|";
            }
            cout << "\n";
            if (r < 2) cout << "---+---+---\n";
        }
        cout << "\n";
    }
};

static char other(char m) { return m == 'X' ? 'O' : 'X'; }

// ---------------- Strategy ----------------
class Strategy {
public:
    virtual ~Strategy() {}
    virtual int pickMove(const Board &b, char me) = 0;
};

class RandomStrategy : public Strategy {            // Easy
public:
    int pickMove(const Board &b, char) override {
        vector<int> e = b.emptyCells();
        return e[rand() % e.size()];
    }
};

class BlockWinStrategy : public Strategy {          // Medium
    RandomStrategy fallback;
public:
    int pickMove(const Board &b, char me) override {
        vector<int> e = b.emptyCells();
        for (int p : e) { Board t = b; t.place(p, me); if (t.winner() == me) return p; }
        for (int p : e) { Board t = b; t.place(p, other(me)); if (t.winner() == other(me)) return p; }
        return fallback.pickMove(b, me);
    }
};

class MinimaxStrategy : public Strategy {           // Hard
    int minimax(const Board &b, char turn, char me, int depth) {
        char w = b.winner();
        if (w == me) return 10 - depth;
        if (w != ' ') return depth - 10;
        if (b.isFull()) return 0;
        int best = (turn == me) ? -100 : 100;
        for (int p : b.emptyCells()) {
            Board t = b; t.place(p, turn);
            int s = minimax(t, other(turn), me, depth + 1);
            best = (turn == me) ? max(best, s) : min(best, s);
        }
        return best;
    }
public:
    int pickMove(const Board &b, char me) override {
        int bestMove = -1, bestScore = -100;
        for (int p : b.emptyCells()) {
            Board t = b; t.place(p, me);
            int s = minimax(t, other(me), me, 1);
            if (s > bestScore) { bestScore = s; bestMove = p; }
        }
        return bestMove;
    }
};

// ---------------- Players ----------------
class Player {
protected:
    char symbol;
public:
    Player(char s) : symbol(s) {}
    virtual ~Player() {}
    char getSymbol() const { return symbol; }
    virtual int chooseMove(const Board &b) = 0;
};

class HumanPlayer : public Player {
public:
    HumanPlayer(char s) : Player(s) {}
    int chooseMove(const Board &b) override {
        int n;
        while (true) {
            cout << "Player " << symbol << ", enter cell (1-9): ";
            if (!(cin >> n)) {
                if (cin.eof()) exit(0);
                cin.clear(); cin.ignore(1000, '\n');
            } else if (b.isEmpty(n - 1)) return n - 1;
            cout << "Invalid move, try again.\n";
        }
    }
};

class ComputerPlayer : public Player {
    unique_ptr<Strategy> strategy;
public:
    ComputerPlayer(char s, unique_ptr<Strategy> st) : Player(s), strategy(move(st)) {}
    int chooseMove(const Board &b) override {
        int p = strategy->pickMove(b, symbol);
        cout << "Computer plays " << p + 1 << "\n";
        return p;
    }
};

// ---------------- Game ----------------
class Game {
    Board board;
    unique_ptr<Player> players[2];   // players[0] moves first
    string names[2];
    int scores[2] = {0, 0}, draws = 0;

    int askInt(const string &q, int lo, int hi) {
        int n;
        while (true) {
            cout << q;
            if (cin >> n && n >= lo && n <= hi) return n;
            if (cin.eof()) exit(0);
            cin.clear(); cin.ignore(1000, '\n');
        }
    }
    void setup() {
        int mode = askInt("Game mode: 1) Player vs Player  2) Player vs Computer : ", 1, 2);
        int m = askInt("Player 1 mark: 1) X  2) O : ", 1, 2);
        char mark1 = (m == 1) ? 'X' : 'O';
        int first = askInt("Who moves first: 1) Player 1  2) Player 2 : ", 1, 2);
        string n1 = "Player 1", n2 = "Player 2";
        unique_ptr<Player> p1(new HumanPlayer(mark1)), p2;
        if (mode == 1) {
            p2.reset(new HumanPlayer(other(mark1)));
        } else {
            int d = askInt("Difficulty: 1) Easy  2) Medium  3) Hard : ", 1, 3);
            unique_ptr<Strategy> st;
            if (d == 1) st.reset(new RandomStrategy());
            else if (d == 2) st.reset(new BlockWinStrategy());
            else st.reset(new MinimaxStrategy());
            p2.reset(new ComputerPlayer(other(mark1), move(st)));
            n1 = "You"; n2 = "Computer";
        }
        if (first == 1) { players[0] = move(p1); names[0] = n1; players[1] = move(p2); names[1] = n2; }
        else            { players[0] = move(p2); names[0] = n2; players[1] = move(p1); names[1] = n1; }
    }
    void playRound() {
        board.reset();
        int turn = 0;
        while (true) {
            board.print();
            cout << names[turn] << " (" << players[turn]->getSymbol() << ") to move.\n";
            int p = players[turn]->chooseMove(board);
            board.place(p, players[turn]->getSymbol());
            char w = board.winner();
            if (w != ' ') { board.print(); cout << names[turn] << " wins!\n"; scores[turn]++; return; }
            if (board.isFull()) { board.print(); cout << "Draw!\n"; draws++; return; }
            turn = 1 - turn;
        }
    }
    void printScore() const {
        cout << "Score - " << names[0] << ": " << scores[0] << "  " << names[1] << ": " << scores[1]
             << "  Draws: " << draws << "\n";
    }
public:
    void run() {
        setup();
        while (true) {
            playRound();
            printScore();
            int c = askInt("1) New Round  2) Reset Score  3) Quit : ", 1, 3);
            if (c == 3) break;
            if (c == 2) { scores[0] = scores[1] = draws = 0; }
        }
    }
};

// ---------------- Tests ----------------
static int passed = 0, failed = 0;
#define CHECK(cond) do { if (cond) passed++; else { failed++; cout << "FAIL line " << __LINE__ << ": " #cond "\n"; } } while (0)

static char simulate(Strategy &a, char am, Strategy &b) {   // X moves first
    Board bd; char turn = 'X';
    while (bd.winner() == ' ' && !bd.isFull()) {
        Strategy &s = (turn == am) ? a : b;
        bd.place(s.pickMove(bd, turn), turn);
        turn = other(turn);
    }
    return bd.winner();
}

static void runTests() {
    static const int L[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    for (char m : {'X', 'O'})
        for (auto &l : L) {                                  // all 8 win lines, both marks
            Board b;
            for (int i = 0; i < 3; i++) b.place(l[i], m);
            CHECK(b.winner() == m);
        }
    { Board b; CHECK(b.winner() == ' ' && !b.isFull()); }    // empty board
    { Board b;                                               // draw: X O X / X O O / O X X
      const char *d = "XOXXOOOXX";
      for (int i = 0; i < 9; i++) b.place(i, d[i]);
      CHECK(b.winner() == ' '); CHECK(b.isFull()); }
    { Board b; CHECK(b.place(4, 'X')); CHECK(!b.place(4, 'O')); CHECK(!b.place(9, 'O')); CHECK(!b.place(-1, 'O')); }
    { Board b; b.place(0,'X'); b.place(1,'X'); b.place(3,'O'); b.place(4,'O');   // Minimax takes win
      MinimaxStrategy m; CHECK(m.pickMove(b, 'X') == 2); }
    { Board b; b.place(0,'X'); b.place(1,'X'); b.place(4,'O');                   // Minimax/Medium block
      MinimaxStrategy m; BlockWinStrategy bw;
      CHECK(m.pickMove(b, 'O') == 2); CHECK(bw.pickMove(b, 'O') == 2); }
    { MinimaxStrategy m1, m2; CHECK(simulate(m1, 'X', m2) == ' '); }             // perfect vs perfect = draw
    { MinimaxStrategy m; RandomStrategy r;                                        // Hard never loses
      for (int i = 0; i < 100; i++) {
          CHECK(simulate(m, 'X', r) != 'O');
          CHECK(simulate(r, 'X', m) != 'X');
      } }
    cout << "Tests passed: " << passed << ", failed: " << failed << "\n";
}

int main(int argc, char **argv) {
    srand((unsigned)time(nullptr));
    if (argc > 1 && string(argv[1]) == "--test") { runTests(); return failed ? 1 : 0; }
    Game().run();
    return 0;
}
