// HOTEL MANAGEMENT SYSTEM
#include<iostream>
#include<cstring>
#include<fstream>
#include<iomanip>
//FUNCTION PROTOTYPES
void Bookrooms();
void Availableroom();
void Customerdetail();
void Generatebill();
using namespace std;
//STRUCURE FOR CUSTOMER DETAILS AND BILLING SECTION
struct customer{
    string name;
    long long phone;
    string address;
    string check_in_date;
    string check_out_date;
};
struct bill{
    int room_no;
    int total_rooms;
    string room_type;
    float room_price=0;
    float price_per_day=0;
    float total_price=0;
};
struct customer c[20];
struct bill b[20];
//INITIATING NUMBER OF ROOMS AS 0
int single_room=0,double_room=0,deluxe_room=0,suite_room=0;
//RENTED ROOMS
int r_sroom=0,r_droom=0,r_delroom=0,r_suitroom=0;
int i=0;
//BOOKING ROOM
void Bookroom(){

    cout<<"====BOOK ROOM===="<<endl;
    cout<<"Enter Customer Name: ";
    cin.ignore();
    getline(cin,c[i].name);
    cout<<"\nEnter Phone Number: ";
    cin>>c[i].phone;

    cin.ignore();
    cout<<"\nEnter Address: ";
    getline(cin,c[i].address);

    cout<<"\nEnter Check-In-Date (DD/MM/YYYY): ";
    getline(cin,c[i].check_in_date);
    cout<<"\nEnter Check-Out-Date (DD/MM/YYYY): ";
    getline(cin,c[i].check_out_date);

    cout<<"\nEnter Room Number: ";
    cin>>b[i].room_no;
{
    cout<<"\nEnter Room Type: ";
    cin>>b[i].room_type;

    if(b[i].room_type=="single"||b[i].room_type=="SINGLE")
    {
        b[i].room_price=2000;
    }
    else if(b[i].room_type=="double"||b[i].room_type=="DOUBLE")
    {
        b[i].room_price=4000;
    }
    else if(b[i].room_type=="deluxe"||b[i].room_type=="DELUXE")
    {
        b[i].room_price=6000;
    }
    else if(b[i].room_type=="suite"||b[i].room_type=="SUITE")
    {
        b[i].room_price=8000;
    }
    else
    {
        cout<<"Invalid Room Type.";
    }
}
b[i].total_price=0;
    cout<<"\nEnter Number of Rooms: ";
    cin>>b[i].total_rooms;
{
    if(b[i].room_type=="single"||b[i].room_type=="SINGLE"){
        if(b[i].total_rooms<=(single_room-r_sroom))
        {
                r_sroom+=b[i].total_rooms;
                b[i].total_price+=b[i].total_rooms*b[i].room_price;
        }
        else{
            cout<<"Only "<< single_room - r_sroom<<" Rooms are available "<<endl;
            Availableroom();
        }
    }
    else if(b[i].room_type=="double"||b[i].room_type=="DOUBLE"){
            if(b[i].total_rooms<=(double_room-r_droom))
        {
                r_droom+=b[i].total_rooms;
                b[i].total_price+=b[i].total_rooms*b[i].room_price;
        }
        else{
            cout<<"Only "<< double_room - r_droom<<" Rooms are available "<<endl;
            Availableroom();
        }
    }
    else if(b[i].room_type=="deluxe"||b[i].room_type=="DELUXE"){
            if(b[i].total_rooms<=(deluxe_room-r_delroom))
        {
                r_delroom+=b[i].total_rooms;
                b[i].total_price+=b[i].total_rooms*b[i].room_price;
        }
        else{
            cout<<"Only "<< double_room - r_droom<<" Rooms are available "<<endl;
            Availableroom();
        }

    }
    else if(b[i].room_type=="suite"||b[i].room_type=="SUITE"){
        if(b[i].total_rooms<=(suite_room-r_suitroom))
        {
                r_suitroom+=b[i].total_rooms;
                b[i].total_price+=b[i].total_rooms*b[i].room_price;
    }
    else{
            cout<<"Only "<<suite_room - r_suitroom<<" Rooms are available "<<endl;
            Availableroom();
        }
        }
    else
    {
            Availableroom();
            cout<<"-----Try Again.-----"<<endl;
            exit(0);
    }
}
//TOTAL AMOUNT FOR BOOKED ROOMS
    cout<<"\nTotal Bill for "<<b[i].total_rooms<< " is "<<b[i].total_price<<endl;

    //WRITING CUSTOMER DETAILS TO EXTERNAL FILE CUSTOMERDETAILS
    cout<<"Writing to file..."<<endl;
    ofstream file("Customerdetails.txt",ios::app);
    file<<"\nCustomer Name: "<<c[i].name;
    file<<"\nPhone Number: "<<c[i].phone;
    file<<"\nAddress: "<<c[i].address;
    file<<"\nRoom number: "<<b[i].room_no;
    file<<"\nCheck-In-Date: "<<c[i].check_in_date;
    file<<"\nCheck-Out-Date: "<<c[i].check_out_date;
    file<<"\n------------------------------\n";
    file.close();
    cout<<"\nRoom Booked Successfully.Enjoy!!\n";

    i++;
}
//ROOMS AVAILABLE
void Availableroom(){
cout<<"\nAvailable Number of rooms :"<< "\nSingle : "<<single_room - r_sroom<<"\nDouble : "
<<double_room - r_droom<<"\nDeluxe : "<<deluxe_room - r_delroom<<"\nSuite : "<<suite_room - r_suitroom;

}
//CUSTOMER DETAILS READING SECTION
void Customerdetail(){
  ifstream fin("Customerdetails.txt");
  string name,room_type;
  float total_price;
  int room_no;
  string line;
  while(getline(fin,line)){
        cout<<line<<endl;
  }
  fin.close();
}
//AMOUNT CALCULATION
void GenerateBill(){
    int search_room;
    cout<<"Enter Room number o generate bill : ";
    cin>>search_room;
    bool found = false;
    for(int j=0;j<i;j++){
        if(b[j].room_no == search_room){
            cout<<"\n----BILL DETAILS----\n";
            cout<<"Room Type : "<<b[j].room_type<<endl;
            cout<<"Total rooms booked :"<<b[j].total_rooms<<endl;
            cout<<"Total Amount : "<<b[j].total_price<<endl;
            found=true;
            break;
        }
        if(!found){
            cout<<"No booking found for room number"<<search_room<<endl;
        }
    }
}
//MAIN
int main(){
    int choice;
//READING NUMBER OF AVAILABLE ROOMS IN HOTEL,SO THAT BOOKING IS EASY
    cout<<"\tNumber of single rooms: ";
    cin>>single_room;
    cout<<"\tNumber of double rooms: ";
    cin>>double_room;
    cout<<"\tNumber of deluxe rooms: ";
    cin>>deluxe_room;
    cout<<"\tNumber of suite rooms: ";
    cin>>suite_room;
//RUN THE REQUIRED FUNCTION
    do{
            //MENU DISPLAY
        cout<<"\n\n===MAIN MENU===\n";
        cout<<"1.Book Room.\n";
        cout<<"2.Check Available Room.\n";
        cout<<"3.Customer Details.\n";
        cout<<"4.Generate Bill.\n";
        cout<<"5.Exit.\n";
        cout<<"\nEnter your Choice(1-5):";
        cin>>choice;

        switch(choice){

        case 1:
            Bookroom();break;
        case 2:
            Availableroom();break;
        case 3:
            Customerdetail();break;
        case 4:
            GenerateBill();break;
        case 5:
            cout<<"Exiting...";break;
        default:
            cout<<"Oops..Invalid Choice Try Again.";break;
        }
    }while(choice!=5);
    return 0;
}
