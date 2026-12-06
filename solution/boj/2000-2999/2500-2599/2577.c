// BOJ 2577 - 숫자의 개수
// 난이도: Bronze II
// 푼 날짜: 2021-08-03
// https://www.acmicpc.net/problem/2577

#include <stdio.h>
#include <math.h>

int main(){
    int a,b,c;
    int n;
    int sum;
    int arr[100];
    int count1=0,count2=0;
    scanf("%d %d %d",&a,&b,&c);
    sum=a*b*c;
    
    //sum의 자릿수 구하기
    n=sum;
    while(n!=0){
        n=n/10;
        count1++;
    }
    
    //arr에 sum넣기
    for(int i=0;i<count1;i++){
        arr[i]=(sum%(int)pow(10,i+1))/(int)pow(10,i);
    }
        
    for(int j=0;j<10;j++){
        count2=0;
        for(int i=0;i<count1;i++){
            if(arr[i]==j){
               count2++;
            }
        }
        printf("%d\n",count2);
    }
    
    return 0;
}
