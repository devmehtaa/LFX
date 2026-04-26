#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <chrono>

using namespace std;

struct GameState {
    vector<int> pegs[3];
    int totalDisks;
};

void display(const GameState& state) {
    cout << "\033[2J\033[1;1H"; 

    // Iteration: Drawing the towers row by row
    for (int i = state.totalDisks - 1; i >= 0; --i) {
        for (int p = 0; p < 3; ++p) {
            if (i < state.pegs[p].size()) {
                string disk(state.pegs[p][i] * 2, '=');
                printf("  %10s  ", disk.c_str());
            } else {
                printf("  %10s  ", "|");
            }
        }
        cout << endl;
    }
    cout << "    Peg A        Peg B        Peg C" << endl;
    this_thread::sleep_for(chrono::milliseconds(500));
}

// Recursion: Divide and conquer logic
void solve(int n, int src, int dest, int aux, GameState& state) {
    if (n == 0) return;

    solve(n - 1, src, aux, dest, state);

    int disk = state.pegs[src].back();
    state.pegs[src].pop_back();
    state.pegs[dest].push_back(disk);
    display(state);

    solve(n - 1, aux, dest, src, state);
}

int main() {
    int n = 4;
    GameState state;
    state.totalDisks = n;

    for (int i = n; i > 0; --i) {
        state.pegs[0].push_back(i);
    }

    display(state);
    solve(n, 0, 2, 1, state);

    cout << "\n[Success] Task Complete." << endl;
    return 0;
}