#include <stdio.h>
int sum(int a[],int n){ int s=0; for(int i=0;i<n;i++)s+=a[i]; return s; }
int main(void){ int a[5]; for(int i=0;i<5;i++)scanf("%d",&a[i]); printf("Sum = %d\\n",sum(a,5)); return 0; }
