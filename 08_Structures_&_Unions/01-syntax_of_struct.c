/* struct structure_name {
    data_type member1;
     data_type member2;
     data_type member3;
 };  */

#include<stdio.h>
#include<string.h>

// define the structure
 struct Student {
    char name;
    int age;
    int mob_no;
    char prog;
}s1;

int main(){
    s1.name ='S';
    s1.age = 19;
    s1.mob_no = 797430;
    s1.prog ='B';

    printf("Name : %c\n", s1.name);
    printf("Age : %d\n", s1.age);
    printf("Mobile No. : %d\n", s1.mob_no);
    printf("Program : %c\n", s1.prog);

    return 0;
}