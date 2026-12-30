#include <stdio.h>
int palindrome(int n){ int x=n,r=0; if(n<0)return 0; while(n){r=r*10+n%10;n/=10;} return x==r; }
int main(void){ int n; scanf("%d",&n); puts(palindrome(n)?"Palindrome":"Not palindrome"); return 0; }
