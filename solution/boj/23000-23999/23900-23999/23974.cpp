// BOJ 23974 - 짝수 게임
// 난이도: Gold II
// 푼 날짜: 2023-09-29
// https://www.acmicpc.net/problem/23974

#include <iostream>
int main(){int n,k;std::cin >> n >> k;if(n==1&&(k-1)%6<4||n==0&&(k-1)%6>0)std::cout<<"YG";else std::cout<<"HS";}
