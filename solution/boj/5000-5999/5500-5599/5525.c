// BOJ 5525 - IOIOI
// 난이도: Silver I
// 푼 날짜: 2021-06-19
// https://www.acmicpc.net/problem/5525

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/


int main(void) {
	int a, b, ans = 0;
	scanf("%d", &a);
	scanf("%d", &b);
	char* pn = (char*)malloc(2 * a + 2);
	char* str = (char*)malloc(b + 1);
	scanf("%s", str);

	pn[0] = 'I';
	pn[2 * a + 1] = 0;
	for (int i = 0; i < a; i++) {
		pn[2 * i + 1] = 'O';
		pn[2 * i + 2] = 'I';
	}

	str = strstr(str, pn);
	while (str) {
		ans++;
		if ((str[2 * a + 1] == 'O') && (str[2 * a + 2] == 'I')) {
			str = str + 2;
		}
		else str = strstr(str + 1, pn);
	}
	printf("%d", ans);

    free(pn);
	free(str);

	return 0;
}
