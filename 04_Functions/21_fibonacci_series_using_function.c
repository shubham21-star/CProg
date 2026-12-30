#include <stdio.h>
void fib(int n){ int a=0,b=1; for(int i=0;i<n;i++){ printf("%d ",a); int c=a+b; a=b; b=c; } puts(""); }
int main(void){ int n; scanf("%d",&n); fib(n); return 0; }
