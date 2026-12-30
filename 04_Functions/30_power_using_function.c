#include <stdio.h>
long long power(int b,int e){ long long r=1; for(int i=0;i<e;i++)r*=b; return r; }
int main(void){ int b,e; scanf("%d%d",&b,&e); if(e<0) puts("Use non-negative exponent"); else printf("Power = %lld\\n",power(b,e)); return 0; }
