#include <stdio.h>
long long fact(int n){ if(n<=1)return 1; return n*fact(n-1); }
int main(void){ int n; scanf("%d",&n); if(n<0||n>20)puts("Enter 0 to 20"); else printf("Factorial = %lld\\n",fact(n)); return 0; }
