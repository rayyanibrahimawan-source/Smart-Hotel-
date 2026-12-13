// Native Windows interface; application logic is in SmartHotel_Engine.h.
#define NOMINMAX
#include <windows.h>
#include "SmartHotel_Engine.h"
HWND win,userBox,passBox,roomBox,guestBox,nightsBox,idBox,roomList,bookingList,summaryBox,notice;
HFONT font,heading; HBRUSH bg; bool logged=false;
#define LOGIN 101
#define RESERVE 102
#define CHECKIN 103
#define CHECKOUT 104
#define CANCEL_BOOK 105
#define BILL 106
#define SEARCH_ROOM 107
#define REFRESH 108
#define LOGOUT 109
#define ROOMS 110
#define BOOKINGS 111
#define SAVE_BILL 112
HWND make(const char* cls,const char* text,DWORD style,int x,int y,int w,int h,int id=0){
    HWND c=CreateWindowExA(0,cls,text,WS_CHILD|WS_VISIBLE|style,x,y,w,h,win,(HMENU)(INT_PTR)id,GetModuleHandleA(NULL),NULL);
    SendMessageA(c,WM_SETFONT,(WPARAM)font,TRUE);return c;
}
void label(const char* t,int x,int y,int w=180){make("STATIC",t,0,x,y,w,24);}
void title(const char* t,int x,int y,int w){HWND h=make("STATIC",t,0,x,y,w,38);SendMessageA(h,WM_SETFONT,(WPARAM)heading,TRUE);}
HWND edit(int x,int y,int w,const char* t="",DWORD flags=0){return make("EDIT",t,WS_BORDER|WS_TABSTOP|ES_AUTOHSCROLL|flags,x,y,w,27);}
void button(const char* t,int x,int y,int w,int id){make("BUTTON",t,WS_TABSTOP|BS_PUSHBUTTON,x,y,w,32,id);}
string get(HWND c){char buf[256]={};GetWindowTextA(c,buf,256);return buf;}
void put(HWND c,const string &s){SetWindowTextA(c,s.c_str());}
void alert(const string &s){MessageBoxA(win,s.c_str(),"SmartHotel",MB_OK|MB_ICONINFORMATION);}
bool readInt(HWND h,int &v){string s=get(h);if(s.empty()||s.size()>8)return false;v=0;for(int i=0;i<(int)s.size();i++){if(s[i]<'0'||s[i]>'9')return false;v=v*10+s[i]-'0';}return true;}
void clearControls(){HWND c=GetWindow(win,GW_CHILD);while(c){DestroyWindow(c);c=GetWindow(win,GW_CHILD);}}
void showLogin(){logged=false;clearControls();title("SmartHotel | Reception",300,100,500);label("Username",330,170);userBox=edit(330,197,320);label("Password",330,242);passBox=edit(330,269,320,"",ES_PASSWORD);button("Sign in",330,320,320,LOGIN);label("Demo login: admin / 1234",330,375,350);SetFocus(userBox);}
void refresh(){
    SendMessageA(roomList,LB_RESETCONTENT,0,0);SendMessageA(bookingList,LB_RESETCONTENT,0,0);
    for(int i=0;i<ROOM_COUNT;i++){Room &r=rooms[i];Booking* b=activeBooking(r.number);string s=to_string(r.number)+" | "+r.type+" | PKR "+to_string(r.rate)+" | "+statusText(b?b->status:0);LRESULT k=SendMessageA(roomList,LB_ADDSTRING,0,(LPARAM)s.c_str());if(k>=0)SendMessageA(roomList,LB_SETITEMDATA,k,r.number);}
    for(int i=0;i<bookingCount;i++){Booking &b=bookings[i];string s="#"+to_string(b.id)+" | Room "+to_string(b.room)+" | "+b.guest+" | "+statusText(b.status);LRESULT k=SendMessageA(bookingList,LB_ADDSTRING,0,(LPARAM)s.c_str());if(k>=0)SendMessageA(bookingList,LB_SETITEMDATA,k,b.id);}
    int a,r,o,c;long long rev;dashboard(a,r,o,c,rev);put(summaryBox,"Available: "+to_string(a)+"    Reserved: "+to_string(r)+"    Occupied: "+to_string(o)+"    Completed: "+to_string(c)+"    Revenue: PKR "+to_string(rev));
}
void showMain(){logged=true;clearControls();title("SmartHotel | Hotel Management System",20,12,790);button("Logout",878,15,100,LOGOUT);summaryBox=make("STATIC","",0,22,57,955,26);
    label("ROOM DIRECTORY",22,96,400);label("BOOKING HISTORY",505,96,460);
    roomList=make("LISTBOX","",WS_BORDER|WS_VSCROLL|LBS_NOTIFY|LBS_NOINTEGRALHEIGHT,22,124,460,245,ROOMS);
    bookingList=make("LISTBOX","",WS_BORDER|WS_VSCROLL|LBS_NOTIFY|LBS_NOINTEGRALHEIGHT,505,124,473,245,BOOKINGS);
    label("Room number",22,389);roomBox=edit(22,415,125,"101");label("Guest name",161,389);guestBox=edit(161,415,190);label("Nights (1-30)",365,389);nightsBox=edit(365,415,116,"1");
    button("Reserve room",22,460,220,RESERVE);button("Search room",261,460,220,SEARCH_ROOM);
    label("Booking ID (select history or enter ID)",505,389,460);idBox=edit(505,415,150);button("Check in",667,415,150,CHECKIN);button("Check out",828,415,150,CHECKOUT);
    button("View bill",505,460,145,BILL);button("Save bill",664,460,145,SAVE_BILL);button("Cancel booking",823,460,155,CANCEL_BOOK);
    button("Refresh lists",22,515,220,REFRESH);notice=make("STATIC","Select a room to reserve or a booking to manage.",0,22,565,950,38);refresh();
}
void handle(int id,int notification){
    if(id==LOGIN&&!logged){if(login(get(userBox),get(passBox)))showMain();else alert("Incorrect username or password.");return;}
    if(!logged)return;int room=0,bid=0,nights=0;string msg;
    if(id==ROOMS&&notification==LBN_SELCHANGE){LRESULT i=SendMessageA(roomList,LB_GETCURSEL,0,0);if(i!=LB_ERR)put(roomBox,to_string((int)SendMessageA(roomList,LB_GETITEMDATA,i,0)));return;}
    if(id==BOOKINGS&&notification==LBN_SELCHANGE){LRESULT i=SendMessageA(bookingList,LB_GETCURSEL,0,0);if(i!=LB_ERR)put(idBox,to_string((int)SendMessageA(bookingList,LB_GETITEMDATA,i,0)));return;}
    if(notification!=BN_CLICKED)return;
    switch(id){
        case RESERVE: if(!readInt(roomBox,room)||!readInt(nightsBox,nights)){alert("Enter a valid room number and nights.");return;}if(reserveRoom(room,get(guestBox),nights,bid,msg)){put(idBox,to_string(bid));put(guestBox,"");refresh();}put(notice,msg);alert(msg);break;
        case SEARCH_ROOM:{if(!readInt(roomBox,room)){alert("Enter a room number.");return;}Room* r=findRoom(room);if(!r){alert("Room not found.");return;}Booking* b=activeBooking(room);msg="Room "+to_string(room)+" | "+r->type+" | PKR "+to_string(r->rate)+"/night | "+statusText(b?b->status:0);alert(msg);break;}
        case CHECKIN:case CHECKOUT:case CANCEL_BOOK:case BILL:case SAVE_BILL:{if(!readInt(idBox,bid)){alert("Enter a valid booking ID.");return;}Booking* b=findBooking(bid);if(!b){alert("Booking not found.");return;}if(id==BILL){alert(invoice(*b));return;}if(id==SAVE_BILL){string file="Bill_"+to_string(bid)+".txt";ofstream out(file);out<<invoice(*b);out.close();alert(out.fail()?"Unable to save bill.":"Saved "+file);return;}if(id==CHECKOUT&&b->status==2){if(MessageBoxA(win,("Confirm receipt of PKR "+to_string(totalBill(*b))+" and check out?").c_str(),"Confirm payment",MB_YESNO|MB_ICONQUESTION)!=IDYES)return;}int target=id==CHECKIN?2:id==CHECKOUT?3:4;if(changeStatus(bid,target,msg)){refresh();if(target==3)alert(invoice(*b));}put(notice,msg);alert(msg);break;}
        case REFRESH:refresh();put(notice,"Lists refreshed.");break;
        case LOGOUT:showLogin();break;
    }
}
LRESULT CALLBACK wndProc(HWND h,UINT m,WPARAM w,LPARAM l){switch(m){case WM_COMMAND:handle(LOWORD(w),HIWORD(w));return 0;case WM_CTLCOLORSTATIC:SetTextColor((HDC)w,RGB(20,48,72));SetBkMode((HDC)w,TRANSPARENT);return (LRESULT)bg;case WM_DESTROY:PostQuitMessage(0);return 0;default:return DefWindowProcA(h,m,w,l);}}
int WINAPI WinMain(HINSTANCE instance,HINSTANCE,LPSTR,int show){
    initRooms();ifstream probe("bookings.txt");bool exists=probe.good();probe.close();if(exists&&!loadBookings()){MessageBoxA(NULL,"bookings.txt is invalid. Restore a valid backup before running.","SmartHotel",MB_OK|MB_ICONERROR);return 1;}if(!exists&&!saveBookings()){MessageBoxA(NULL,"Cannot create bookings.txt in this folder.","SmartHotel",MB_OK|MB_ICONERROR);return 1;}
    bg=CreateSolidBrush(RGB(235,245,248));font=CreateFontA(-16,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Segoe UI");heading=CreateFontA(-28,0,0,0,FW_BOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Segoe UI");
    WNDCLASSA wc={};wc.lpfnWndProc=wndProc;wc.hInstance=instance;wc.hCursor=LoadCursor(NULL,IDC_ARROW);wc.hbrBackground=bg;wc.lpszClassName="SmartHotelWindow";if(!RegisterClassA(&wc))return 1;
    DWORD style=WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;RECT r={0,0,1000,620};AdjustWindowRect(&r,style,FALSE);win=CreateWindowA(wc.lpszClassName,"SmartHotel - CSC-113",style,CW_USEDEFAULT,CW_USEDEFAULT,r.right-r.left,r.bottom-r.top,NULL,NULL,instance,NULL);if(!win)return 1;showLogin();ShowWindow(win,show);UpdateWindow(win);MSG msg;while(GetMessageA(&msg,NULL,0,0)>0){TranslateMessage(&msg);DispatchMessageA(&msg);}DeleteObject(font);DeleteObject(heading);DeleteObject(bg);return 0;
}
