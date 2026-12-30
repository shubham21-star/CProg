#include <stdio.h>
void check(int n){ if(n>0) puts("Positive"); else if(n<0) puts("Negative"); else puts("Zero"); }
int main(void){ int n; scanf("%d",&n); check(n); return 0; }
