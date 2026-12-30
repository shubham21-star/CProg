#include <stdio.h>
int even(int n){ return n%2==0; }
int main(void){ int n; printf("Enter number: "); scanf("%d",&n); puts(even(n)?"Even":"Odd"); return 0; }
