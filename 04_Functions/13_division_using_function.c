#include <stdio.h>
float divide(int a,int b){ return (float)a/b; }
int main(void){ int a,b; printf("Enter dividend and divisor: "); scanf("%d%d",&a,&b); if(b==0) puts("Cannot divide by zero."); else printf("Result = %.2f\\n",divide(a,b)); return 0; }
