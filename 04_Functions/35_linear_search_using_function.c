#include <stdio.h>
int search(int a[],int n,int key){ for(int i=0;i<n;i++)if(a[i]==key)return i; return -1; }
int main(void){ int a[5],k; for(int i=0;i<5;i++)scanf("%d",&a[i]); scanf("%d",&k); int p=search(a,5,k); if(p<0)puts("Not found"); else printf("Found at position %d\\n",p+1); return 0; }
