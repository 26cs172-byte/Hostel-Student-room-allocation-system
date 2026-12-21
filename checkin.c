/* checkin.c - MODULE 3: Check-in / check-out and priority waiting list (Member 3)
 * UNIQUE FEATURE: when a bed is vacated, the waiting student with the highest
 * priority (higher year first, then earliest registration) is suggested/allocated. */
#include "hostel.h"

void updateOccupancy(Room *r) {
    r->vacant = r->capacity - r->occupied;
    if (r->vacant < 0) r->vacant = 0;
    r->full = (r->vacant == 0);
}

/* returns 1 if student a has higher priority than b */
static int higherPriority(const Student *a, const Student *b) {
    if (a->year != b->year) return a->year > b->year;
    return a->regOrder < b->regOrder;
}

static int nextWaitingIndex(void) {
    int i, best = -1;
    for (i = 0; i < studentCount; i++)
        if (students[i].status == ST_WAITING &&
            (best < 0 || higherPriority(&students[i], &students[best]))) best = i;
    return best;
}

int waitingRank(int studentIdx) {
    int i, rank = 1;
    for (i = 0; i < studentCount; i++)
        if (students[i].status == ST_WAITING && i != studentIdx &&
            higherPriority(&students[i], &students[studentIdx])) rank++;
    return rank;
}

void showWaitingList(void) {
    int i, shown = 0, n = 0, order[MAX_STUDENTS], j;
    for (i = 0; i < studentCount; i++) if (students[i].status == ST_WAITING) order[n++] = i;
    for (i = 0; i < n; i++)                         /* selection sort by priority */
        for (j = i + 1; j < n; j++)
            if (higherPriority(&students[order[j]], &students[order[i]])) {
                int t = order[i]; order[i] = order[j]; order[j] = t;
            }
    if (!n) { printf("Waiting list is empty.\n"); return; }
    printf("\n%-4s %-6s %-20s %s\n", "No.", "ID", "Name", "Year");
    for (i = 0; i < n; i++, shown++)
        printf("%-4d %-6d %-20s %d\n", shown + 1, students[order[i]].id, students[order[i]].name,
               students[order[i]].year);
}

void waitingListUpdate(void) {
    int w = nextWaitingIndex(), i, room = -1;
    if (w < 0) { printf("No students on the waiting list.\n"); return; }
    for (i = 0; i < roomCount; i++) if (rooms[i].vacant > 0) { room = i; break; }
    if (room < 0) { printf("No vacant bed yet. Next in line: %s (ID %d).\n", students[w].name, students[w].id); return; }
    printf("Suggestion: bed free in %c-%d. Next eligible student: %s (ID %d, Year %d).\n",
           rooms[room].block, rooms[room].roomNo, students[w].name, students[w].id, students[w].year);
    if (askYesNo("Allocate this bed now")) {
        assignBed(&students[w], &rooms[room]);
        printf("Student %d assigned to Room %c-%d.\n", students[w].id, rooms[room].block, rooms[room].roomNo);
    }
}

void checkInStudent(void) {
    int idx = findStudentIndex(readInt("Student ID: ", 1, 99999));
    if (idx < 0) { printf("Student not found.\n"); return; }
    if (students[idx].status != ST_ALLOCATED) {
        printf("Cannot check in: status is '%s' (a room must be allocated first).\n", statusText(students[idx].status));
        return;
    }
    students[idx].status = ST_CHECKED_IN;
    printf("Student %d checked in to room %d.\n", students[idx].id, students[idx].roomNo);
}

void vacateRoom(void) {
    int idx = findStudentIndex(readInt("Student ID: ", 1, 99999)), ri, fi;
    Student *s; Room *r;
    if (idx < 0) { printf("Student not found.\n"); return; }
    s = &students[idx];
    if (s->status != ST_ALLOCATED && s->status != ST_CHECKED_IN) { printf("Student has no room to vacate.\n"); return; }
    fi = findFeeIndex(s->id);
    if (fi >= 0 && fees[fi].due > 0) {
        printf("Cannot check out: pending dues of Rs. %.2f. Clear fees first.\n", fees[fi].due);
        return;
    }
    ri = findRoomIndex(s->roomNo);
    if (ri >= 0) { r = &rooms[ri]; if (r->occupied > 0) r->occupied--; updateOccupancy(r); }
    printf("Student %d checked out of room %d.\n", s->id, s->roomNo);
    s->roomNo = 0;
    s->status = ST_CHECKED_OUT;
    waitingListUpdate();                  /* unique feature: offer the bed to the waiting list */
}

void checkMenu(void) {
    int ch;
    do {
        printf("\n--- CHECK-IN / CHECK-OUT MODULE ---\n1. Check-in student\n2. Check-out (vacate room)\n3. View waiting list\n4. Allocate bed to next waiting student\n0. Back\n");
        ch = readInt("Enter choice: ", 0, 4);
        switch (ch) {
            case 1: checkInStudent();   break;
            case 2: vacateRoom();       break;
            case 3: showWaitingList();  break;
            case 4: waitingListUpdate(); break;
        }
    } while (ch != 0);
}
