#include <stdio.h>
long long fact(int n){ long long f=1; for(int i=1;i<=n;i++)f*=i; return f; }
int main(void){ int n; scanf("%d",&n); if(n<0) puts("Invalid input"); else printf("%lld\\n",fact(n)); return 0; }
