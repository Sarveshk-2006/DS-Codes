#include<iostream>
using namespace std;

struct student{
    char name[20];
    int marks;
    int rollNo;

};
int main(){
     
    struct student s[5];
    int marks[5];
    // enter in struct

    for (int i = 0; i < 5; i++)
    {
        cout << "Enter Name for student " << i+1 << ":\n";
        cin >>  s[i].name;
        cout << "Enter Marks for student " << i+1 << ":\n";
        cin >> s[i].marks;
        cout << endl;
    }
    // Taking marks from struct

    for (int i = 0; i < 5; i++)
    {
        marks[i] = s[i].marks;
    }
    
    // bubble sort
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4-i; j++)
        {
            if (marks[j]>marks[j+1])
            {
                int temp = marks[j];
                marks[j] = marks[j+1];
                marks[j+1] = temp;
            }
            
        }    
    }
    // print array
    for (int i = 0; i < 5; i++)
    {
        cout<< marks[i]<< " ";
    }
    cout << endl;
    
    // map rollno

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (s[i].marks == marks[j])
            {
                s[i].rollNo = 5 - j ;
            }
            
        }
        
    }

    // print struct
    int n=1;
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (s[j].rollNo == n)
        {
            cout << "Roll NO : "<< n  << "  Name : " << s[j].name << "   Marks :"<< s[j].marks << endl;  
        }
    }
    
    n++;
        
    }
    
return 0;
}
