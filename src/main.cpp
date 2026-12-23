#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <cstdlib>
#include <random>
#include "Capsule.h"
#include "DynamicArray.h"
#include "DoublyLinkedList.h"
#include "AVLTree.h"
#include "Helpers.h"

using namespace std;
using namespace std::chrono;

int loadCSV(string path, Capsule* buf, int maxRows) {
    ifstream file(path);
    if (!file.is_open()) return 0;

    string line;
    getline(file, line); // skip header
    int n = 0;

    while (n < maxRows && getline(file, line)) {
        // catchphrase may contain commas: split off the id, then the last 5 fields
        size_t first = line.find(','), cut = line.size();
        for (int i = 0; i < 5 && cut != string::npos && cut > 0; i++) cut = line.rfind(',', cut - 1);
        if (first == string::npos || cut == string::npos || cut <= first) continue;

        buf[n].capsule_id = stoi(line.substr(0, first));
        string phrase = line.substr(first + 1, cut - first - 1);
        if (phrase.size() >= 2 && phrase.front() == '"' && phrase.back() == '"')
            phrase = phrase.substr(1, phrase.size() - 2);
        buf[n].catchphrase = phrase;

        stringstream ss(line.substr(cut + 1));
        string tok;
        getline(ss, buf[n].pokemon_card, ',');
        getline(ss, buf[n].badge_tier, ',');
        getline(ss, tok, ','); buf[n].mood_score = stoi(tok);
        getline(ss, buf[n].horizon_tag, ',');
        getline(ss, tok, ','); buf[n].unlock_timestamp = stol(tok);
        n++;
    }
    return n;
}

void runBenchmark(string csvPath) {
    int sizes[] = {10000, 25000, 50000, 100000};
    const int OPS = 10000;

    Capsule* data = new Capsule[100000];
    int total = loadCSV(csvPath, data, 100000);
    if (total < 100000) {
        cout << "Generate capsules_100k.csv first!\n";
        delete[] data;
        return;
    }

    ofstream out("../benchmarks/results.csv");
    out << "N,Structure,Load_ms,Ops_ms,Memory_MB\n";

    for (int s = 0; s < 4; s++) {
        int N = sizes[s];
        DynamicArray arr;
        DoublyLinkedList dll;
        AVLTree avl;

        // mt19937 covers all N (Windows rand() stops at 32767)
        mt19937 gen(42 + N);
        int* keys = new int[OPS];
        for (int i = 0; i < OPS; i++) keys[i] = data[gen() % N].capsule_id;

        long long sink = 0; // use results so work is not optimized away
        auto now = [] { return high_resolution_clock::now(); };
        auto ms = [&](high_resolution_clock::time_point t) { return duration<double, milli>(now() - t).count(); };
        auto ops = [&](auto& ds) {
            auto t = now();
            for (int i = 0; i < OPS; i++) {
                sink += ds.search(keys[i])->mood_score;
                if (i % 500 == 0) sink += ds.rangeQueryMood(20, 50);
            }
            return ms(t);
        };

        auto t = now();
        for (int i = 0; i < N; i++) arr.insert(data[i]);
        double arrLoad = ms(t);
        t = now();
        for (int i = 0; i < N; i++) dll.insertEnd(data[i]);
        double dllLoad = ms(t);
        t = now();
        for (int i = 0; i < N; i++) avl.insert(data[i]);
        double avlLoad = ms(t);

        double arrMs = ops(arr), dllMs = ops(dll), avlMs = ops(avl);
        delete[] keys;
        if (sink < 0) cout << sink;

        cout << "N=" << N << " | Array: " << arrMs << "ms (" << arr.memoryMB() << "MB)"
             << " | DLL: " << dllMs << "ms (" << dll.memoryMB() << "MB)"
             << " | AVL: " << avlMs << "ms (" << avl.memoryMB() << "MB)\n";

        out << N << ",DynamicArray," << arrLoad << "," << arrMs << "," << arr.memoryMB() << "\n";
        out << N << ",DoublyLinkedList," << dllLoad << "," << dllMs << "," << dll.memoryMB() << "\n";
        out << N << ",AVLTree," << avlLoad << "," << avlMs << "," << avl.memoryMB() << "\n";
    }

    out.close();
    delete[] data;
    cout << "Saved ../benchmarks/results.csv\n";
}

int main() {
    string csvPath = "../data_scripts/capsules_100k.csv";
    AVLTree vault;
    DueQueue due;
    UndoStack undo;

    int choice;
    bool loaded = false;
    while (true) {
        cout << "\n1.Load 10k  2.Search  3.Update Mood  4.Delete  5.Undo  6.Pop Due  7.Benchmark  0.Exit\n> ";
        cin >> choice;
        if (cin.eof()) break;
        if (cin.fail()) {
            cin.clear();               // clear error flag
            cin.ignore(10000, '\n');   // throw away bad input up to newline
            cout << "Please enter a number.\n";
            continue;
        }

        if (choice == 0) break;

        if (choice == 1) {
            if (loaded) { cout << "Already loaded.\n"; continue; }
            Capsule* buf = new Capsule[10000];
            int n = loadCSV(csvPath, buf, 10000);
            for (int i = 0; i < n; i++) {
                vault.insert(buf[i]);
                if (buf[i].horizon_tag == "NOW_OR_NEVER") due.enqueue(buf[i]);
            }
            delete[] buf;
            if (n == 0) { cout << "Could not load " << csvPath << " (run from src).\n"; continue; }
            loaded = true;
            cout << "Loaded " << n << " records.\n";
        } else if (choice >= 2 && choice <= 4) {
            int id, mood = 0;
            cin >> id;
            if (choice == 3) cin >> mood;
            if (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); cout << "Invalid input.\n"; continue; }
            Capsule* c = vault.search(id);
            if (c == NULL) cout << "Not found.\n";
            else if (choice == 2) cout << c->capsule_id << " | " << c->pokemon_card << " | Mood " << c->mood_score << "\n";
            else if (choice == 3) { undo.push(*c); vault.updateMood(id, mood); cout << "Updated.\n"; }
            else { undo.push(*c); vault.deleteById(id); cout << "Deleted.\n"; }
        } else if (choice == 5) {
            Capsule prev = undo.pop();
            if (prev.capsule_id == -1) { cout << "Nothing to undo.\n"; continue; }
            Capsule* c = vault.search(prev.capsule_id);
            if (c != NULL) *c = prev;   // undo an update
            else vault.insert(prev);    // undo a delete
            cout << "Restored ID " << prev.capsule_id << ".\n";
        } else if (choice == 6) {
            Capsule d = due.dequeue();
            while (d.capsule_id != -1 && vault.search(d.capsule_id) == NULL) d = due.dequeue(); // skip deleted
            if (d.capsule_id != -1) cout << "Popped: " << d.capsule_id << " " << d.catchphrase << "\n";
            else cout << "Queue is empty.\n";
        } else if (choice == 7) {
            runBenchmark(csvPath);
        }
    }
    return 0;
}
