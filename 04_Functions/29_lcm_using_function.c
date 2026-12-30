#include <stdio.h>
int gcd(int a,int b){ while(b){int r=a%b;a=b;b=r;} return a; }
int main(void){ int a,b; scanf("%d%d",&a,&b); if(a==0||b==0) puts("LCM = 0"); else printf("LCM = %d\\n",(a/gcd(a,b))*b); return 0; }
