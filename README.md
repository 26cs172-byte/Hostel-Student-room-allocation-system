# Hostel Room Allocation System – Team Codexa

C Programming Mini Project (U25RCSG01) – Project 5: Student Hostel Room Allocation System.

## Problem
Managing hostel rooms with paper registers causes delays and allocation errors. Student details, room occupancy and fee payments are kept separately, and finding a vacant bed takes time during admissions. This menu-driven console program registers students, allocates rooms, tracks availability, handles check-in/check-out, calculates fees and generates reports in one place.

## Features
- Register, search, update and list students (guardian contact: mobile **or** landline)
- Add rooms (block, floor, capacity) and view occupied / vacant beds
- Allocate a bed with an optional room-size preference
- Check-in and check-out; check-out is blocked while fee dues are pending
- Fee calculation (rent by room size + mess charge + security deposit) and payment recording
- Fee status, hostel report (occupancy, waiting list, fees collected / pending)
- All data saved to files, so records survive between runs

## Unique feature: priority waiting list
If no bed is free, a student can join a waiting list. Priority is **higher year first, then earliest registration**. When a student checks out, the system suggests the freed bed to the next eligible student and can allocate it immediately.

## Team and module split
| Member | GitHub username | Module | Functions |
|---|---|---|---|
| Kanisha S| 26cs172-byte| `student.c` | registerStudent, searchStudent, displayStudent, updateStudent |
| Bavya D | bavya-d| `room.c` | addRoom, viewRooms, allocateRoom, checkAvailability |
| Nivashini T | Nivashini-Thirumalaisamy0510 | `checkin.c` | checkInStudent, vacateRoom, updateOccupancy, waitingListUpdate |
| Gavisvara S| Gavisvara-s | `fee.c` | calculateHostelFee, recordPayment, viewFeeStatus, generateHostelReport |
| Nishanth M | mnishanth2911| `main.c`, `hostel.h` | main (menu), loadAll, saveAll, loadSampleData, readInt, readLine, readFloat, askYesNo, findStudentIndex, findRoomIndex, findFeeIndex |

Member 5 owns the main menu that joins the four modules, the shared header, the input-validation helpers and all file handling (`students.txt`, `rooms.txt`, `fees.txt`).

## C concepts used
| Concept | Where |
|---|---|
| Arrays | `students[]`, `rooms[]`, `fees[]` |
| Functions | every module (4+ functions each) |
| Pointers | `Student *`, `Room *`, `HostelFee *` passed to functions |
| Structures | `Student`, `Room`, `HostelFee` |
| Union | `GuardianContact` – mobile or landline, with a type tag |
| File handling | `FILE *` with `students.txt`, `rooms.txt`, `fees.txt`, `payments.txt` |
| Storage classes | `static` allocation count, `register` search counters, `auto` fee locals, `extern` shared settings |

## Project structure
```
hostel.h      shared structures, union, constants, prototypes
main.c        main menu, shared data, helpers, file load/save
student.c     Module 1 - student records
room.c        Module 2 - rooms and allocation
checkin.c     Module 3 - check-in/out and waiting list
fee.c         Module 4 - fees and reports
ALGORITHM.md  algorithm and flowchart
Makefile
```

## How to compile and run
**GCC (Linux / macOS / Windows MinGW)**
```
gcc -Wall -Wextra -std=c99 -o hostel main.c student.c room.c checkin.c fee.c
./hostel
```
or simply `make` then `./hostel`.

**Dev-C++:** create a new Console project, add all `.c` files and `hostel.h`, then Compile and Run (F11).

Tip: choose **5. Load sample data** from the main menu for a quick demo.

## Sample run
```
Student ID: 10
Student 10 checked out of room 101.
Suggestion: bed free in A-101. Next eligible student: Cara (ID 12, Year 4).
Allocate this bed now (y/n): y
Student 12 assigned to Room A-101.
```

## Fee rule
Monthly fee = room rent (6000 / 4500 / 3500 / 3000 / 2800 / 2600 for 1–6 beds per room) + mess charge 2500.
Total = monthly fee × months + security deposit 5000. Rates are in `main.c`.

## Algorithm
See [ALGORITHM.md](ALGORITHM.md).

## Screenshots
 
<img width="365" height="97" alt="Screenshot 2026-12-21 094147" src="https://github.com/user-attachments/assets/d8977b5f-c677-4b09-920c-e841fa3bc32a" />
<img width="391" height="320" alt="Screenshot 2026-12-21 094158" src="https://github.com/user-attachments/assets/fa60ceac-aaf3-4647-9be1-86554cca1afa" />
<img width="391" height="320" alt="Screenshot 2026-12-21 094158 - Copy" src="https://github.com/user-attachments/assets/b7eef3d2-947e-46ab-af0f-153bdffaa188" />
<img width="382" height="296" alt="Screenshot 2026-12-21 094306" src="https://github.com/user-attachments/assets/d66e9385-c9b3-4788-96f6-431136c1170c" />
<img width="332" height="245" alt="Screenshot 2026-12-21 094327" src="https://github.com/user-attachments/assets/5ea438fc-ff76-469d-b8b5-56d21d94b61c" />
<img width="493" height="176" alt="Screenshot 2026-12-21 094443" src="https://github.com/user-attachments/assets/c64f275c-6a8c-4c60-88e4-364300c7c717" />
<img width="515" height="152" alt="Screenshot 2026-12-21 094550" src="https://github.com/user-attachments/assets/bc52a5ec-506c-4b23-97ff-f955e8995c6e" />
<img width="278" height="142" alt="Screenshot 2026-12-21 094813" src="https://github.com/user-attachments/assets/6ccc69d3-0d2c-415c-8124-c4a869045209" />
<img width="299" height="194" alt="Screenshot 2026-12-21 094833" src="https://github.com/user-attachments/assets/eac40931-fed9-4d6a-abde-2ed067c80c22" />
<img width="304" height="197" alt="Screenshot 2026-12-21 094849" src="https://github.com/user-attachments/assets/fa9c8068-45ac-4dde-93c3-e4246183495c" />
<img width="466" height="289" alt="Screenshot 2026-12-21 094908" src="https://github.com/user-attachments/assets/b791a187-c439-4a34-943b-3deccff7b63f" />
<img width="354" height="144" alt="Screenshot 2026-12-21 094933" src="https://github.com/user-attachments/assets/b6992a6c-d9af-45de-9091-3a9c30a7bc44" />
<img width="391" height="320" alt="Screenshot 2026-12-21 094158 - Copy" src="https://github.com/user-attachments/assets/1ae6f1fb-6283-42f5-b5e9-96ffbde39a09" />



## Links
- Repository: https://github.com/26cs172-byte/Hostel-Student-room-allocation-system
- GitHub Pages: https://github.com/26cs172-byte/Hostel-Student-room-allocation-system/settings/pages
