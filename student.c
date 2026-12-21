/* student.c - MODULE 1: Student registration and records (Member 1) */
#include "hostel.h"

static int validMobile(const char *s) {
    int i;
    if (strlen(s) != 10) return 0;
    for (i = 0; i < 10; i++) if (!isdigit((unsigned char)s[i])) return 0;
    return 1;
}
static int validLandline(const char *s) {
    size_t i, n = strlen(s), digits = 0;
    for (i = 0; i < n; i++) {
        if (isdigit((unsigned char)s[i])) digits++;
        else if (s[i] != '-') return 0;
    }
    return digits >= 6 && n <= 15;
}

void displayStudent(const Student *s) {
    printf("  ID: %d | Name: %s | %s, Year %d\n", s->id, s->name, s->course, s->year);
    printf("  Guardian %s: %s\n", s->contactType == CT_MOBILE ? "mobile" : "landline",
           s->contactType == CT_MOBILE ? s->contact.mobile : s->contact.landline);
    if (s->roomNo) {
        int ri = findRoomIndex(s->roomNo);
        if (ri >= 0) printf("  Room: %c-%d | ", rooms[ri].block, s->roomNo);
        else         printf("  Room: %d | ", s->roomNo);
    } else printf("  Room: none | ");
    printf("Status: %s\n", statusText(s->status));
}

static void readGuardianContact(Student *s) {
    char buf[32];
    s->contactType = readInt("Guardian contact type (1 = Mobile, 2 = Landline): ", 1, 2);
    memset(&s->contact, 0, sizeof s->contact);
    for (;;) {
        if (s->contactType == CT_MOBILE) {
            readLine("Guardian mobile (10 digits): ", buf, sizeof buf);
            if (validMobile(buf)) { strcpy(s->contact.mobile, buf); return; }
        } else {
            readLine("Guardian landline (e.g. 0471-2345678): ", buf, sizeof buf);
            if (validLandline(buf)) { strcpy(s->contact.landline, buf); return; }
        }
        printf("  Invalid number, try again.\n");
    }
}

void registerStudent(void) {
    Student *s; int id;
    if (studentCount >= MAX_STUDENTS) { printf("Student limit reached.\n"); return; }
    id = readInt("Student ID (1-99999): ", 1, 99999);
    if (findStudentIndex(id) >= 0) { printf("A student with ID %d already exists.\n", id); return; }
    s = &students[studentCount];
    memset(s, 0, sizeof *s);
    s->id = id;
    readLine("Name: ", s->name, sizeof s->name);
    readLine("Course: ", s->course, sizeof s->course);
    s->year = readInt("Year (1-4): ", 1, 4);
    readGuardianContact(s);
    s->status = ST_REGISTERED;
    s->regOrder = nextRegOrder++;
    studentCount++;
    printf("Student %d registered successfully.\n", id);
}

void searchStudent(void) {
    int ch = readInt("Search by 1) ID  2) Name: ", 1, 2), found = 0, i;
    if (ch == 1) {
        int idx = findStudentIndex(readInt("Enter ID: ", 1, 99999));
        if (idx >= 0) { displayStudent(&students[idx]); found = 1; }
    } else {
        char key[50], low[50], nm[50]; int j;
        readLine("Enter name (or part of it): ", key, sizeof key);
        for (j = 0; key[j]; j++) low[j] = (char)tolower((unsigned char)key[j]);
        low[j] = '\0';
        for (i = 0; i < studentCount; i++) {
            for (j = 0; students[i].name[j]; j++) nm[j] = (char)tolower((unsigned char)students[i].name[j]);
            nm[j] = '\0';
            if (strstr(nm, low)) { displayStudent(&students[i]); found = 1; }
        }
    }
    if (!found) printf("No matching student found.\n");
}

void updateStudent(void) {
    int idx = findStudentIndex(readInt("Student ID to update: ", 1, 99999));
    Student *s;
    if (idx < 0) { printf("Student not found.\n"); return; }
    s = &students[idx];
    displayStudent(s);
    switch (readInt("Update 1) Course/Year  2) Guardian contact  0) Cancel: ", 0, 2)) {
        case 1: readLine("New course: ", s->course, sizeof s->course);
                s->year = readInt("New year (1-4): ", 1, 4);
                printf("Updated.\n"); break;
        case 2: readGuardianContact(s); printf("Updated.\n"); break;
        default: break;
    }
}

void listStudents(void) {
    int i;
    if (!studentCount) { printf("No students registered.\n"); return; }
    printf("\n%-6s %-20s %-14s %-4s %-8s %s\n", "ID", "Name", "Course", "Yr", "Room", "Status");
    for (i = 0; i < studentCount; i++) {
        char room[12] = "-";
        if (students[i].roomNo) {
            int ri = findRoomIndex(students[i].roomNo);
            sprintf(room, "%c-%d", ri >= 0 ? rooms[ri].block : '?', students[i].roomNo);
        }
        printf("%-6d %-20s %-14s %-4d %-8s %s\n", students[i].id, students[i].name,
               students[i].course, students[i].year, room, statusText(students[i].status));
    }
}

void studentMenu(void) {
    int ch;
    do {
        printf("\n--- STUDENT MODULE ---\n1. Register student\n2. Search student\n3. Update student\n4. List all students\n0. Back\n");
        ch = readInt("Enter choice: ", 0, 4);
        switch (ch) {
            case 1: registerStudent(); break;
            case 2: searchStudent();   break;
            case 3: updateStudent();   break;
            case 4: listStudents();    break;
        }
    } while (ch != 0);
}
