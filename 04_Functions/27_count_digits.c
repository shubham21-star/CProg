#include <stdio.h>
int countDigits(int n){ int c=0; if(n==0)return 1; if(n<0)n=-n; while(n){c++;n/=10;} return c; }
int main(void){ int n; scanf("%d",&n); printf("Digits = %d\\n",countDigits(n)); return 0; }
