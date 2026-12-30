#include <stdio.h>
int sumDigits(int n){ int s=0; if(n<0)n=-n; while(n){s+=n%10;n/=10;} return s; }
int main(void){ int n; scanf("%d",&n); printf("Sum = %d\\n",sumDigits(n)); return 0; }
