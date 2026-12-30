#include <stdio.h>
int largest(int a,int b){ return a>b?a:b; }
int main(void){ int a,b; scanf("%d%d",&a,&b); printf("Largest = %d\\n",largest(a,b)); return 0; }
