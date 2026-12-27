#include <stdio.h>
int main()
{
    int arr[4]={1,2,3,4};

    for(int i=1; i<5;i++){
        for(int j=0;j<i;j++){
            printf(arr[j]);
        }
    }

    return 0;
}