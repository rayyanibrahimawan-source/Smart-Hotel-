// Standalone portable engine test; excluded from the Visual Studio GUI target.
#include "SmartHotel_Engine.h"
#include <cassert>
#include <iostream>
#include <cstdio>
int main(){const char* file="test_bookings.tmp";remove(file);initRooms();int id=0,a,r,o,c;long long rev;string msg;
assert(login("admin","1234")&&!login("admin","bad"));assert(findRoom(101)&&findRoom(305)&&!findRoom(999));
assert(!reserveRoom(999,"Test",2,id,msg,file));assert(!reserveRoom(101," ",2,id,msg,file));assert(!reserveRoom(101,"Test",0,id,msg,file));assert(!reserveRoom(101,"Test|Guest",2,id,msg,file));
assert(reserveRoom(101,"Demo Guest",3,id,msg,file)&&id==1);assert(totalBill(*findBooking(id))==9000);assert(!reserveRoom(101,"Other",1,id,msg,file));assert(!changeStatus(1,3,msg,file));
assert(changeStatus(1,2,msg,file));assert(!changeStatus(1,4,msg,file));assert(changeStatus(1,3,msg,file));assert(!changeStatus(1,3,msg,file));assert(!activeBooking(101));
assert(reserveRoom(101,"Second Guest",2,id,msg,file)&&id==2);assert(changeStatus(2,4,msg,file));assert(!activeBooking(101));
assert(reserveRoom(205,"Third Guest",2,id,msg,file)&&id==3);assert(reserveRoom(301,"Fourth Guest",1,id,msg,file)&&id==4);assert(changeStatus(4,2,msg,file));
assert(loadBookings(file)&&bookingCount==4);assert(activeBooking(205)->status==1&&activeBooking(301)->status==2);dashboard(a,r,o,c,rev);assert(a==13&&r==1&&o==1&&c==1&&rev==9000);assert(invoice(*findBooking(1)).find("9000")!=string::npos);assert(invoice(*findBooking(2)).find("Total: PKR 0")!=string::npos);
assert(!reserveRoom(102,"Test",1,id,msg,"missing_folder/bookings.txt")&&!activeBooking(102));assert(!changeStatus(3,2,msg,"missing_folder/bookings.txt")&&findBooking(3)->status==1);
remove(file);std::cout<<"PASS: login, room lookup, invalid input, reservations, double-booking prevention, status transitions, billing, cancellation, persistence, dashboard and failed-write rollback.\n";}
