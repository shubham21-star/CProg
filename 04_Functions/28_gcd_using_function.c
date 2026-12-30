#include <stdio.h>
int gcd(int a,int b){ while(b){int r=a%b;a=b;b=r;} return a; }
int main(void){ int a,b; scanf("%d%d",&a,&b); if(a<0)a=-a; if(b<0)b=-b; printf("GCD = %d\\n",gcd(a,b)); return 0; }
