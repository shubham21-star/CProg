#include <stdio.h>
void sort(int a[],int n){ for(int i=0;i<n-1;i++)for(int j=0;j<n-i-1;j++)if(a[j]>a[j+1]){int t=a[j];a[j]=a[j+1];a[j+1]=t;} }
int main(void){ int a[5]; for(int i=0;i<5;i++)scanf("%d",&a[i]); sort(a,5); for(int i=0;i<5;i++)printf("%d ",a[i]); puts(""); return 0; }
