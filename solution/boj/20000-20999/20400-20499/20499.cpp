// BOJ 20499 - Darius님 한타 안 함?
// 난이도: Bronze IV
// 푼 날짜: 2021-07-04
// https://www.acmicpc.net/problem/20499

#include <cstdio>

int main(void) {
    int k, d, a;
    scanf("%d/%d/%d", &k, &d, &a);
    
    if (d == 0) printf("hasu");
    else if (k + a < d) printf("hasu");
    else printf("gosu");
  
    
}
