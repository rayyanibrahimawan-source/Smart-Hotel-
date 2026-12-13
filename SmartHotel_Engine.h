#pragma once
// CSC-113: procedural C++ business logic. No custom classes or STL containers.
#include <string>
#include <fstream>
#include <sstream>
using namespace std;
const int ROOM_COUNT=15, MAX_BOOKINGS=500;
struct Room { int number; string type; int rate; };
struct Booking { int id, room, nights, rate, status; string guest; }; // 1 reserved, 2 occupied, 3 completed, 4 cancelled
Room rooms[ROOM_COUNT];
Booking bookings[MAX_BOOKINGS];
int bookingCount=0;
void initRooms(){
    string types[3]={"Standard","Deluxe","Suite"}; int rates[3]={3000,5000,8000};
    for(int i=0;i<ROOM_COUNT;i++){int floor=i/5; rooms[i]={ (floor+1)*100+i%5+1,types[floor],rates[floor]};}
}
Room* findRoom(int number){for(int i=0;i<ROOM_COUNT;i++)if(rooms[i].number==number)return &rooms[i];return nullptr;}
Booking* findBooking(int id){for(int i=0;i<bookingCount;i++)if(bookings[i].id==id)return &bookings[i];return nullptr;}
Booking* activeBooking(int room){for(int i=0;i<bookingCount;i++)if(bookings[i].room==room&&(bookings[i].status==1||bookings[i].status==2))return &bookings[i];return nullptr;}
string statusText(int s){switch(s){case 1:return "Reserved";case 2:return "Occupied";case 3:return "Completed";case 4:return "Cancelled";default:return "Available";}}
long long totalBill(const Booking &b){return (long long)b.nights*b.rate;}
bool login(const string &u,const string &p){return u=="admin"&&p=="1234";}
bool validGuest(const string &s){return !s.empty()&&s.size()<=60&&s.find('|')==string::npos&&s.find('\n')==string::npos&&s.find('\r')==string::npos&&s.find_first_not_of(' ')!=string::npos;}
bool saveBookings(const char* path="bookings.txt"){
    ofstream out(path); if(!out)return false;
    for(int i=0;i<bookingCount;i++){Booking &b=bookings[i];out<<b.id<<'|'<<b.room<<'|'<<b.nights<<'|'<<b.rate<<'|'<<b.status<<'|'<<b.guest<<'\n';}
    out.close();return !out.fail();
}
bool loadBookings(const char* path="bookings.txt"){
    bookingCount=0; ifstream in(path); if(!in)return false;
    string line; while(getline(in,line)){
        if(line.empty())continue;
        if(bookingCount>=MAX_BOOKINGS)return false;
        istringstream row(line); Booking b; char sep[5];
        if(!(row>>b.id>>sep[0]>>b.room>>sep[1]>>b.nights>>sep[2]>>b.rate>>sep[3]>>b.status>>sep[4]))return false;
        for(int i=0;i<5;i++)if(sep[i]!='|')return false;
        getline(row,b.guest); Room* r=findRoom(b.room);
        if(!r||!validGuest(b.guest)||b.id<=0||b.nights<1||b.nights>30||b.rate<1||b.rate>1000000||b.status<1||b.status>4||findBooking(b.id)||((b.status==1||b.status==2)&&activeBooking(b.room)))return false;
        bookings[bookingCount++]=b;
    }return !in.bad();
}
bool reserveRoom(int room,const string &guest,int nights,int &newId,string &msg,const char* path="bookings.txt"){
    Room* r=findRoom(room);if(!r){msg="Room not found.";return false;}
    if(activeBooking(room)){msg="Room already reserved or occupied.";return false;}
    if(!validGuest(guest)||nights<1||nights>30){msg="Enter guest name and 1 to 30 nights.";return false;}
    if(bookingCount>=MAX_BOOKINGS){msg="Booking limit reached.";return false;}
    newId=1;for(int i=0;i<bookingCount;i++)if(bookings[i].id>=newId)newId=bookings[i].id+1;
    bookings[bookingCount++]={newId,room,nights,r->rate,1,guest};
    if(!saveBookings(path)){bookingCount--;msg="Cannot save bookings. Check folder permissions.";return false;}
    msg="Reservation created. Booking ID: "+to_string(newId);return true;
}
bool changeStatus(int id,int target,string &msg,const char* path="bookings.txt"){
    Booking* b=findBooking(id);if(!b){msg="Booking not found.";return false;}
    int old=b->status;
    if(!((old==1&&(target==2||target==4))||(old==2&&target==3))){msg="Invalid action for this booking status.";return false;}
    b->status=target;if(!saveBookings(path)){b->status=old;msg="Cannot save booking.";return false;}
    msg="Booking "+to_string(id)+": "+statusText(target);return true;
}
void dashboard(int &available,int &reserved,int &occupied,int &completed,long long &revenue){
    available=reserved=occupied=completed=0;revenue=0;
    for(int i=0;i<ROOM_COUNT;i++){Booking* b=activeBooking(rooms[i].number);if(!b)available++;else if(b->status==1)reserved++;else occupied++;}
    for(int i=0;i<bookingCount;i++)if(bookings[i].status==3){completed++;revenue+=totalBill(bookings[i]);}
}
string invoice(const Booking &b){return "SmartHotel | Booking summary\r\nBooking ID: "+to_string(b.id)+"\r\nGuest: "+b.guest+"\r\nRoom: "+to_string(b.room)+"\r\nNights: "+to_string(b.nights)+"\r\nRate: PKR "+to_string(b.rate)+"\r\nTotal: PKR "+to_string(b.status==4?0:totalBill(b))+"\r\nStatus: "+statusText(b.status)+"\r\n"+(b.status==3?"Checkout completed; payment recorded.":b.status==4?"Cancelled; no payment recorded.":"Estimated bill; payment due at checkout.");}
