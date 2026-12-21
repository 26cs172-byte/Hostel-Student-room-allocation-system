/* room.c - MODULE 2: Room management and allocation (Member 2) */
#include "hostel.h"

void addRoom(void) {
    Room *r; int no; char blk[8];
    if (roomCount >= MAX_ROOMS) { printf("Room limit reached.\n"); return; }
    no = readInt("Room number (e.g. 204): ", 1, 9999);
    if (findRoomIndex(no) >= 0) { printf("Room %d already exists.\n", no); return; }
    readLine("Block letter (A-Z): ", blk, sizeof blk);
    if (!isalpha((unsigned char)blk[0])) { printf("Invalid block.\n"); return; }
    r = &rooms[roomCount];
    r->roomNo = no;
    r->block = (char)toupper((unsigned char)blk[0]);
    r->floor = no / 100;
    r->capacity = readInt("Capacity (beds, 1-6): ", 1, MAX_CAPACITY);
    r->occupied = 0;
    updateOccupancy(r);
    roomCount++;
    printf("Room %c-%d added.\n", r->block, no);
}

void viewRooms(void) {
    int i;
    if (!roomCount) { printf("No rooms added yet.\n"); return; }
    printf("\n%-8s %-6s %-9s %-9s %-7s %s\n", "Room", "Floor", "Capacity", "Occupied", "Vacant", "Status");
    for (i = 0; i < roomCount; i++) {
        char name[12];
        sprintf(name, "%c-%d", rooms[i].block, rooms[i].roomNo);
        printf("%-8s %-6d %-9d %-9d %-7d %s\n", name, rooms[i].floor, rooms[i].capacity,
               rooms[i].occupied, rooms[i].vacant, rooms[i].full ? "FULL" : "Available");
    }
}

void checkAvailability(void) {
    int i, total = 0, vacant = 0;
    for (i = 0; i < roomCount; i++) { total += rooms[i].capacity; vacant += rooms[i].vacant; }
    printf("Total beds: %d | Occupied: %d | Vacant: %d\n", total, total - vacant, vacant);
    for (i = 0; i < roomCount; i++)
        if (!rooms[i].full)
            printf("  Room %c-%d : %d vacant of %d\n", rooms[i].block, rooms[i].roomNo,
                   rooms[i].vacant, rooms[i].capacity);
    if (!vacant) printf("  No vacant beds. New students will go on the waiting list.\n");
}

/* Pointers: put student into room and update both records */
int assignBed(Student *s, Room *r) {
    if (r->vacant <= 0) return 0;
    s->roomNo = r->roomNo;
    s->status = ST_ALLOCATED;
    r->occupied++;
    updateOccupancy(r);
    return 1;
}

void allocateRoom(void) {
    static int allocationCount = 0;       /* static: persists across calls */
    int idx, pref, found = -1;
    register int i;                       /* register: room-search counter */
    Student *s;

    idx = findStudentIndex(readInt("Student ID: ", 1, 99999));
    if (idx < 0) { printf("Student not found. Register first.\n"); return; }
    s = &students[idx];
    if (s->status == ST_ALLOCATED || s->status == ST_CHECKED_IN) {
        printf("Student already has room %d.\n", s->roomNo); return;
    }
    if (s->status == ST_WAITING)
        printf("Student is on the waiting list (position %d).\n", waitingRank(idx));

    pref = readInt("Preferred beds per room (0 = any): ", 0, MAX_CAPACITY);
    for (i = 0; i < roomCount; i++)
        if (rooms[i].vacant > 0 && (pref == 0 || rooms[i].capacity == pref)) { found = i; break; }

    if (found >= 0) {
        assignBed(s, &rooms[found]);
        allocationCount++;
        printf("Available room found: %c-%d\n", rooms[found].block, rooms[found].roomNo);
        printf("Room capacity: %d    Occupied: %d    Vacant: %d\n",
               rooms[found].capacity, rooms[found].occupied, rooms[found].vacant);
        printf("Allocation successful! Student %d assigned to Room %c-%d (allocation #%d this session)\n",
               s->id, rooms[found].block, rooms[found].roomNo, allocationCount);
    } else {
        printf("No suitable bed available.\n");
        if (s->status == ST_WAITING) return;
        if (askYesNo("Add student to the priority waiting list")) {
            s->status = ST_WAITING;
            printf("Added to waiting list at position %d (final-year students get priority).\n", waitingRank(idx));
        }
    }
}

void roomMenu(void) {
    int ch;
    do {
        printf("\n--- ROOM MODULE ---\n1. Add room\n2. View rooms\n3. Check availability\n4. Allocate room\n0. Back\n");
        ch = readInt("Enter choice: ", 0, 4);
        switch (ch) {
            case 1: addRoom();           break;
            case 2: viewRooms();         break;
            case 3: checkAvailability(); break;
            case 4: allocateRoom();      break;
        }
    } while (ch != 0);
}
