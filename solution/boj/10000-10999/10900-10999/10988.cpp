// BOJ 10988 - 팰린드롬인지 확인하기
// 난이도: Bronze III
// 푼 날짜: 2023-03-10
// https://www.acmicpc.net/problem/10988

#include <cstdio>
#include <cstring>

int main() {
    char string[1001];
    scanf("%s", string);
    
    int length = strlen(string);
    int palindrome = 1;
    
    for (int i = 0; i < length / 2; i++) {
        if (string[i] != string[length - 1 - i]) {
            palindrome = 0;
        }
    }
    
    printf("%d", palindrome);
    return 0;
}
