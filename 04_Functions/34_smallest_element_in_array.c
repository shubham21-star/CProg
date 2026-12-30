#include <stdio.h>
int smallest(int a[],int n){ int m=a[0]; for(int i=1;i<n;i++)if(a[i]<m)m=a[i]; return m; }
int main(void){ int a[5]; for(int i=0;i<5;i++)scanf("%d",&a[i]); printf("Smallest = %d\\n",smallest(a,5)); return 0; }
