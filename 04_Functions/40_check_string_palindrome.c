#include <stdio.h>
#include <string.h>
int palindrome(char s[]){ int i=0,j=(int)strlen(s)-1; while(i<j){if(s[i++]!=s[j--])return 0;} return 1; }
int main(void){ char s[100]; scanf("%99s",s); puts(palindrome(s)?"Palindrome":"Not palindrome"); return 0; }
