// BOJ 9086 - 문자열
// 난이도: Bronze V
// 푼 날짜: 2023-03-04
// https://www.acmicpc.net/problem/9086

#include <cstdio>
#include <cstring>

int main() {
    int T;
    scanf("%d", &T);
    
    for (int i = 0; i < T; i++) {
        char string[1000];
        scanf("%s", string);
        
        printf("%c%c\n", string[0], string[strlen(string) - 1]);
    }
    
    return 0;
}
