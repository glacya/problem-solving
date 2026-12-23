// BOJ 32750 - 익명M과 콜 사인
// 난이도: Silver I
// 푼 날짜: 2025-07-09
// https://www.acmicpc.net/problem/32750

#include <bits/stdc++.h>

#define ll long long
#define fastio ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

using namespace std;

ll mod = 1000000007;

unordered_map<string, char> lead_sign = {
    {"se", 'A'},
    {"mik-jjang", 'B'},
    {"Are", 'C'},
};

unordered_map<char, vector<string>> sets = {
    {'A', {"se", "no", "hai-", "hai-", "hai", "hai", "hai", "hai"}},
    {'B', {"mik-jjang", "kawaii!"}},
    {'C', {"Are", "you", "ready", "antena", "senku", "high!"}},
    {'D', {"u-", "hai"}},
    {'E', {"hai"}},
};

int main() {
    fastio;

    char running_set = 0;
    int leads = 0;
    int set_ended = 0;
    int set_index = 0;

    string word;
    while (cin >> word) {

        switch (running_set) {
            case 0: {
                // No set is running. Detect the first signs.
                set_index = 1;

                if (word == "se") {
                    running_set = 'A';
                    leads++;
                }
                else if (word == "mik-jjang") {
                    running_set = 'B';
                    leads++;
                }
                else if (word == "Are") {
                    running_set = 'C';
                    leads++;
                }
                else if (word == "u-") {
                    running_set = 'D';
                }
                else if (word == "hai") {
                    set_index = 0;
                    set_ended++;
                }
                else {
                    set_index = 0;
                }

                break;
            }
            case 'A': {
                // Set A is running
                if (set_index >= 8) {
                    if (word == "u-" && set_index % 2 == 0) {
                        set_index++;
                    }
                    else if (word == "hai") {
                        if (set_index % 2 == 0) {
                            // If "u- hai" is repeated, "hai" should not be here.
                            // It means set A has ended and set E just began.
                            set_ended += 2;
                            running_set = 0;
                            set_index = 0;
                        }
                        else {
                            set_index++;
                        }
                    }
                    else if (set_index % 2 == 0) {
                        if (lead_sign.find(word) != lead_sign.end()) {
                            running_set = lead_sign[word];
                            leads++;
                            set_index = 1;
                            set_ended++;
                        }
                    }
                }
                else if (word == sets[running_set][set_index]) {
                    set_index++;
                }

                break;
            }
            case 'B':
            case 'C':
            case 'D': {
                // Set B, C, D is running
                if (word == sets[running_set][set_index]) {
                    if (++set_index == sets[running_set].size()) {
                        set_ended++;
                        running_set = 0;
                        set_index = 0;
                    }
                }
                break;
            }
        }
    }

    if (running_set == 'A') {
        set_ended++;
    }

    cout << leads << " " << set_ended << "\n";
}
