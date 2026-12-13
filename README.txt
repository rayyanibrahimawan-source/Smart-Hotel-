SMARTHOTEL | Smart Hotel Management System | CSC-113
Fall 2026 - C++ / Microsoft Visual Studio
Rayyan Ibrahim | 01-135262-130

1. Extract the entire ZIP to a writable local folder (not inside WinRAR).
2. Open SmartHotel.sln in Visual Studio with Desktop development with C++ installed.
3. Select Debug / x64. Build with Ctrl+Shift+B, run with Ctrl+F5.
   If toolset missing: Project > Properties > General > Platform Toolset,
   select installed MSVC toolset (v143 for VS 2022 or v145 for VS 2026).
   Windows SDK 10.0 and the Windows subsystem are already configured.
   If necessary, set SmartHotel as Startup Project. Working directory: $(ProjectDir).
4. Login: admin / 1234 (demo credentials, not production authentication).
5. Click a room, enter a guest name and number of nights (1-30), Reserve room.
6. Select a booking in history or type its ID. Check in, View bill, Save bill,
   Check out (confirm payment), or Cancel booking before check-in.
7. Dashboard updates automatically; completed checkout increases recorded revenue.
8. Records persist in bookings.txt. Saved bills are Bill_<id>.txt in the project folder.
   To reset demo data, close application and empty bookings.txt (backup first).

DEMO: reserve room 101 for 3 nights, guest Demo Guest. Total PKR 9,000.
Try to reserve 101 again: blocked. Check in, view/save bill, check out.
Room 101 becomes available; revenue is PKR 9,000. Restart and check history.
Reserve room 205 and cancel before check-in; no payment recorded.

FILES: GUI.cpp = native Win32 interface; Engine.h = portable procedural logic;
Engine_Tests.cpp = separate test program (not part of the GUI build).
Report PDF and PPTX included. Second member details (if applicable) and actual team contributions
must be completed by the students; GitHub/LMS URLs and LinkedIn video are not included.
Teacher's brief requires GitHub/LMS link in report, 1-2 minute LinkedIn video,
and Project Gala participation. Missing items may affect marks.

VALIDATION: portable engine tests compiled and passed using g++ on Linux.
Windows GUI build and actual demonstration are not verified in this environment.
Single hotel, 15 rooms, immediate reservations only (no future date calendar),
500 booking records, fixed rates, no taxes, real payments or secure credentials.
Use synthetic guest information only. No internet or database required.
