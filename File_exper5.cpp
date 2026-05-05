/*AIM:
Company maintains employee information as employee ID, name, designation and salary.
Allow user to add, delete information of employee. 
Display information of particular employee.
If employee does not exist an appropriate message is displayed.
If it is, then the system displays the employee details. 
Use sequential file to maintain the data.

1. Create File
2. Open File
3. Read File
4. Write in File
5. Update in File
6. Search in File
7. Display File

INPUT: Employee Information

OUTPUT: Employee Information in Sequential File  */
#include<iostream>
#include<limits>
#include<cstring>
#include<fstream>
#include<iomanip>
using namespace std;

typedef struct Employee{
    int EID;
    char name[30];
    char designation[30];
    float salary;
}EMP;

class SequentialFile{
    EMP obj;

public:
    void readData(){
        cout<<"\nEnter Employee ID: ";
        cin>>obj.EID;
        cin.ignore();

        cout<<"Enter Employee Name: ";
        cin.getline(obj.name,30);

        cout<<"Enter Employee Designation: ";
        cin.getline(obj.designation,30);

        cout<<"Enter Employee Salary: ";
        cin>>obj.salary;
    }

    void displayRecords(){
        fstream in; //print the file
        in.open("employee.dat",ios::in|ios::binary);

        cout<<"\n\nEID"<<setw(15)<<"Name"<<setw(20)<<"Designation"<<setw(15)<<"Salary\n";

        while(in.read((char*)&obj,sizeof(obj))){
            cout<<"\n"<<obj.EID<<setw(15)<<obj.name<<setw(20)<<obj.designation<<setw(15)<<obj.salary;
        }
        cout<<"\n";
        in.close();
    }

    void insertRecord(){
        fstream out; //write in file
        out.open("employee.dat",ios::app|ios::binary);
        readData();
        out.write((char*)&obj,sizeof(obj));
        out.close();
    }

    void searchRecord(char name[]){
        fstream in;
        in.open("employee.dat",ios::in|ios::binary);

        while(in.read((char*)&obj,sizeof(obj))){
            if(strcmp(obj.name,name)==0){
                cout<<"\nRecord Found";
                cout<<"\n"<<obj.EID<<setw(15)<<obj.name<<setw(20)<<obj.designation<<setw(15)<<obj.salary;
                in.close();
                return;
            }
        }
        cout<<"\nRecord Not Found";
        in.close();
    }

    void updateRecord(char name[]){
        fstream file;
        file.open("employee.dat",ios::in|ios::out|ios::binary);

        while(file.read((char*)&obj,sizeof(obj))){
            if(strcmp(obj.name,name)==0){
                cout<<"\nRecord Found";
                cout<<"\n"<<obj.EID<<setw(15)<<obj.name<<setw(20)<<obj.designation<<setw(15)<<obj.salary;

                readData();

                int pos = -1 * sizeof(obj);
                file.seekp(pos,ios::cur);
                file.write((char*)&obj,sizeof(obj));

                file.close();
                return;
            }
        }
        cout<<"\nRecord Not Found";
        file.close();
    }

    void deleteRecord(char name[]){
        fstream in,out;

        in.open("employee.dat",ios::in|ios::binary);
        out.open("temp.dat",ios::out|ios::binary);

        while(in.read((char*)&obj,sizeof(obj))){
            if(strcmp(obj.name,name)!=0){
                out.write((char*)&obj,sizeof(obj));
            }
        }

        in.close();
        out.close();

        remove("employee.dat");
        rename("temp.dat","employee.dat");
    }
};

int main(){
    SequentialFile s;
    int ch=0;
    char name[30];

    while(ch!=6){
        cout<<"\n******* SEQUENTIAL FILE PROGRAM ********";
        cout<<"\n1. Insert Record";
        cout<<"\n2. Display Records";
        cout<<"\n3. Search Record";
        cout<<"\n4. Update Record";
        cout<<"\n5. Delete Record";
        cout<<"\n6. Exit";
        cout<<"\nEnter choice:: ";
        cin>>ch;
        cin.ignore();

        switch(ch){
            case 1:
                s.insertRecord();
                break;

            case 2:
                s.displayRecords();
                break;

            case 3:
                cout<<"\nEnter name to search:: ";
                cin.getline(name,30);
                s.searchRecord(name);
                break;

            case 4:
                cout<<"\nEnter name to update:: ";
                cin.getline(name,30);
                s.updateRecord(name);
                break;

            case 5:
                cout<<"\nEnter name to delete:: ";
                cin.getline(name,30);
                s.deleteRecord(name);
                break;

            case 6:
                cout<<"\nThank You!";
                break;

            default:
                cout<<"\nInvalid Choice!";
        }
    }
    return 0;
}