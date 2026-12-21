/* hostel.h - shared declarations for the Codexa Hostel Room Allocation System */
#ifndef HOSTEL_H
#define HOSTEL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_STUDENTS 200
#define MAX_ROOMS    50
#define MAX_CAPACITY 6

/* Student status */
enum { ST_REGISTERED = 0, ST_WAITING, ST_ALLOCATED, ST_CHECKED_IN, ST_CHECKED_OUT };
/* Guardian contact tag */
enum { CT_MOBILE = 1, CT_LANDLINE = 2 };
/* Fee status */
enum { FEE_UNPAID = 0, FEE_PARTIAL, FEE_PAID };

/* UNION: guardian contact is either a mobile or a landline number */
typedef union {
    char mobile[11];     /* 10 digits */
    char landline[16];   /* STD-number, up to 15 chars */
} GuardianContact;

/* STRUCTURES */
typedef struct {
    int  id;
    char name[50];
    char course[30];
    int  year;                 /* 1..4 */
    int  roomNo;               /* 0 = no room */
    int  contactType;          /* CT_MOBILE or CT_LANDLINE (tag for the union) */
    GuardianContact contact;
    int  status;
    long regOrder;             /* registration order, used for priority ties */
} Student;

typedef struct {
    int  roomNo;
    char block;
    int  floor;
    int  capacity;
    int  occupied;
    int  vacant;
    int  full;                 /* 1 = full, 0 = has vacancy */
} Room;

typedef struct {
    int   studentId;
    float monthlyFee;
    float due;
    float paid;
    int   status;
} HostelFee;

/* ---- shared data (defined in main.c): ARRAYS ---- */
extern Student   students[MAX_STUDENTS];
extern int       studentCount;
extern Room      rooms[MAX_ROOMS];
extern int       roomCount;
extern HostelFee fees[MAX_STUDENTS];
extern int       feeCount;
extern long      nextRegOrder;

/* ---- shared hostel settings (extern storage class) ---- */
extern float g_feeByCapacity[MAX_CAPACITY + 1]; /* monthly rent by beds per room */
extern float g_messCharge;                      /* monthly mess charge */
extern float g_securityDeposit;                 /* one-time deposit */

/* ---- helpers & file handling (main.c) ---- */
void readLine(const char *prompt, char *buf, int n);
int  readInt(const char *prompt, int lo, int hi);
float readFloat(const char *prompt, float lo, float hi);
int  askYesNo(const char *prompt);
void loadAll(void);
void saveAll(void);
int  findStudentIndex(int id);
int  findRoomIndex(int roomNo);
int  findFeeIndex(int studentId);
const char *statusText(int st);

/* ---- Module 1: Student (student.c) ---- */
void registerStudent(void);
void searchStudent(void);
void displayStudent(const Student *s);
void updateStudent(void);
void listStudents(void);
void studentMenu(void);

/* ---- Module 2: Room (room.c) ---- */
void addRoom(void);
void viewRooms(void);
void allocateRoom(void);
void checkAvailability(void);
int  assignBed(Student *s, Room *r);
void roomMenu(void);

/* ---- Module 3: Check-in / Check-out + waiting list (checkin.c) ---- */
void checkInStudent(void);
void vacateRoom(void);
void updateOccupancy(Room *r);
void waitingListUpdate(void);
void showWaitingList(void);
int  waitingRank(int studentIdx);
void checkMenu(void);

/* ---- Module 4: Fee & Report (fee.c) ---- */
void calculateHostelFee(const Student *s, const Room *r, int months, HostelFee *out);
void recordPayment(void);
void viewFeeStatus(void);
void generateHostelReport(void);
void feeMenu(void);

#endif
