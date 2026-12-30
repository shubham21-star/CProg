#include <stdio.h>
int search(int a[],int n,int k){ int l=0,h=n-1; while(l<=h){int m=l+(h-l)/2; if(a[m]==k)return m; if(a[m]<k)l=m+1; else h=m-1;} return -1; }
int main(void){ int a[5],k; puts("Enter 5 sorted numbers:"); for(int i=0;i<5;i++)scanf("%d",&a[i]); scanf("%d",&k); int p=search(a,5,k); if(p<0)puts("Not found"); else printf("Found at position %d\\n",p+1); return 0; }
