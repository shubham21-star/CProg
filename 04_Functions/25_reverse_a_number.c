#include <stdio.h>
int reverse(int n){ int r=0; while(n){r=r*10+n%10;n/=10;} return r; }
int main(void){ int n; scanf("%d",&n); printf("Reverse = %d\\n",reverse(n)); return 0; }
