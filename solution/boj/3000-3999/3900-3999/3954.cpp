// BOJ 3954 - Brainf**k 인터프리터
// 난이도: Gold I
// 푼 날짜: 2023-09-25
// https://www.acmicpc.net/problem/3954

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
int main() {
    fastio;
    
    int t;
    cin >> t;
    
    while (t--) {
        int mem_size, code_size, input_size;
        cin >> mem_size >> code_size >> input_size;
        
        vector<unsigned char> memory(mem_size);
        string code;
        string input;
        vector<int> paren_pair(code_size);
        
        cin >> code;
        cin >> input;
        
        stack<int> parens;
        for (int i = 0; i < code_size; i++) {
            if (code[i] == '[') parens.push(i);
            else if (code[i] == ']') {
                int st = parens.top();
                parens.pop();
                
                paren_pair[i] = st;
                paren_pair[st] = i;
            }
        }
        
        int operations = 0;
        int code_ptr = 0;
        int mem_ptr = 0;
        int input_ptr = 0;
        int inf_reachable = 0;
        while (operations < 100000000 && code_ptr < code_size) {
            switch (code[code_ptr]) {
                case '+': {
                    memory[mem_ptr] += (unsigned char) 1;
                    break;
                }
                case '-': {
                    memory[mem_ptr] -= (unsigned char) 1;
                    break;
                }
                case '[': {
                    if (memory[mem_ptr] == 0) {
                        code_ptr = paren_pair[code_ptr];
                    }
                    break;
                }
                case ']': {
                    if (memory[mem_ptr] != 0) {
                        if (operations > 50000000) {
                            inf_reachable = max(inf_reachable, code_ptr);
                        }
                        code_ptr = paren_pair[code_ptr];
                    }
                    break;
                }
                case '<': {
                    mem_ptr = (mem_ptr + mem_size - 1) % mem_size;
                    break;
                }
                case '>': {
                    mem_ptr = (mem_ptr + 1) % mem_size;
                    break;
                }
                case '.': {
                    break;
                }
                case ',': {
                    if (input_ptr == input_size) {
                        memory[mem_ptr] = 255;
                    }
                    else {
                        memory[mem_ptr] = input[input_ptr++];
                    }
                    break;
                }
            }
            
            code_ptr++;
            operations++;
        }
        
        if (code_ptr < code_size) {
            cout << "Loops " << paren_pair[inf_reachable] << " " << inf_reachable << "\n";
        }
        else {
            cout << "Terminates\n";
        }
    }
}
