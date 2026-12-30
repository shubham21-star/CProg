#include <stdio.h>
int length(char s[]){ int i=0; while(s[i])i++; return i; }
int main(void){ char s[100]; scanf("%99s",s); printf("Length = %d\\n",length(s)); return 0; }
