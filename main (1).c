/* main.c - main menu, shared data, helpers and file handling */
#include "hostel.h"

Student   students[MAX_STUDENTS];
int       studentCount = 0;
Room      rooms[MAX_ROOMS];
int       roomCount = 0;
HostelFee fees[MAX_STUDENTS];
int       feeCount = 0;
long      nextRegOrder = 1;

/* shared settings (index = beds per room) */
float g_feeByCapacity[MAX_CAPACITY + 1] = { 0, 6000, 4500, 3500, 3000, 2800, 2600 };
float g_messCharge      = 2500.0f;
float g_securityDeposit = 5000.0f;

#define STUDENT_FILE "students.txt"
#define ROOM_FILE    "rooms.txt"
#define FEE_FILE     "fees.txt"

/* ---------- input helpers ---------- */
void readLine(const char *prompt, char *buf, int n) {
    char *p;
    for (;;) {
        printf("%s", prompt);
        if (!fgets(buf, n, stdin)) { buf[0] = '\0'; return; }
        buf[strcspn(buf, "\r\n")] = '\0';
        for (p = buf; *p; p++) if (*p == '|') *p = '/';   /* '|' is our file delimiter */
        if (buf[0] != '\0') return;
        printf("  Input cannot be empty.\n");
    }
}

int readInt(const char *prompt, int lo, int hi) {
    char line[64]; int v; char extra;
    for (;;) {
        printf("%s", prompt);
        if (!fgets(line, sizeof line, stdin)) exit(0);
        if (sscanf(line, "%d %c", &v, &extra) == 1 && v >= lo && v <= hi) return v;
        printf("  Enter a number between %d and %d.\n", lo, hi);
    }
}

float readFloat(const char *prompt, float lo, float hi) {
    char line[64]; float v; char extra;
    for (;;) {
        printf("%s", prompt);
        if (!fgets(line, sizeof line, stdin)) exit(0);
        if (sscanf(line, "%f %c", &v, &extra) == 1 && v >= lo && v <= hi) return v;
        printf("  Enter an amount between %.2f and %.2f.\n", lo, hi);
    }
}

int askYesNo(const char *prompt) {
    char line[16];
    for (;;) {
        printf("%s (y/n): ", prompt);
        if (!fgets(line, sizeof line, stdin)) exit(0);
        if (tolower((unsigned char)line[0]) == 'y') return 1;
        if (tolower((unsigned char)line[0]) == 'n') return 0;
    }
}

/* ---------- lookups ---------- */
int findStudentIndex(int id) {
    register int i;                       /* register: frequently used loop counter */
    for (i = 0; i < studentCount; i++) if (students[i].id == id) return i;
    return -1;
}
int findRoomIndex(int roomNo) {
    register int i;
    for (i = 0; i < roomCount; i++) if (rooms[i].roomNo == roomNo) return i;
    return -1;
}
int findFeeIndex(int studentId) {
    register int i;
    for (i = 0; i < feeCount; i++) if (fees[i].studentId == studentId) return i;
    return -1;
}

const char *statusText(int st) {
    switch (st) {
        case ST_REGISTERED:  return "Registered";
        case ST_WAITING:     return "Waiting list";
        case ST_ALLOCATED:   return "Room allocated";
        case ST_CHECKED_IN:  return "Checked-in";
        case ST_CHECKED_OUT: return "Checked-out";
    }
    return "Unknown";
}

/* ---------- file handling (FILE *) ---------- */
void saveAll(void) {
    FILE *fp; int i;

    if ((fp = fopen(STUDENT_FILE, "w")) == NULL) { printf("Cannot write %s\n", STUDENT_FILE); return; }
    fprintf(fp, "%ld\n", nextRegOrder);
    for (i = 0; i < studentCount; i++) {
        Student *s = &students[i];
        fprintf(fp, "%d|%s|%s|%d|%d|%d|%s|%d|%ld\n", s->id, s->name, s->course, s->year, s->roomNo,
                s->contactType, s->contactType == CT_MOBILE ? s->contact.mobile : s->contact.landline,
                s->status, s->regOrder);
    }
    fclose(fp);

    if ((fp = fopen(ROOM_FILE, "w")) == NULL) { printf("Cannot write %s\n", ROOM_FILE); return; }
    for (i = 0; i < roomCount; i++)
        fprintf(fp, "%d|%c|%d|%d|%d|%d|%d\n", rooms[i].roomNo, rooms[i].block, rooms[i].floor,
                rooms[i].capacity, rooms[i].occupied, rooms[i].vacant, rooms[i].full);
    fclose(fp);

    if ((fp = fopen(FEE_FILE, "w")) == NULL) { printf("Cannot write %s\n", FEE_FILE); return; }
    for (i = 0; i < feeCount; i++)
        fprintf(fp, "%d|%.2f|%.2f|%.2f|%d\n", fees[i].studentId, fees[i].monthlyFee, fees[i].due,
                fees[i].paid, fees[i].status);
    fclose(fp);
}

void loadAll(void) {
    FILE *fp; char line[256];

    studentCount = roomCount = feeCount = 0;
    nextRegOrder = 1;

    if ((fp = fopen(STUDENT_FILE, "r")) != NULL) {
        if (fgets(line, sizeof line, fp)) sscanf(line, "%ld", &nextRegOrder);
        while (studentCount < MAX_STUDENTS && fgets(line, sizeof line, fp)) {
            Student s; char contact[20];
            memset(&s, 0, sizeof s);
            if (sscanf(line, "%d|%49[^|]|%29[^|]|%d|%d|%d|%19[^|]|%d|%ld", &s.id, s.name, s.course,
                       &s.year, &s.roomNo, &s.contactType, contact, &s.status, &s.regOrder) == 9) {
                if (s.contactType == CT_MOBILE) strncpy(s.contact.mobile, contact, 10);
                else strncpy(s.contact.landline, contact, 15);
                students[studentCount++] = s;
            }
        }
        fclose(fp);
    }
    if ((fp = fopen(ROOM_FILE, "r")) != NULL) {
        while (roomCount < MAX_ROOMS && fgets(line, sizeof line, fp)) {
            Room r;
            if (sscanf(line, "%d|%c|%d|%d|%d|%d|%d", &r.roomNo, &r.block, &r.floor, &r.capacity,
                       &r.occupied, &r.vacant, &r.full) == 7)
                rooms[roomCount++] = r;
        }
        fclose(fp);
    }
    if ((fp = fopen(FEE_FILE, "r")) != NULL) {
        while (feeCount < MAX_STUDENTS && fgets(line, sizeof line, fp)) {
            HostelFee f;
            if (sscanf(line, "%d|%f|%f|%f|%d", &f.studentId, &f.monthlyFee, &f.due, &f.paid, &f.status) == 5)
                fees[feeCount++] = f;
        }
        fclose(fp);
    }
}

/* ---------- demo data ---------- */
static void loadSampleData(void) {
    static const struct { int no; char blk; int cap; } R[] =
        { {101,'A',1}, {102,'A',2}, {201,'A',3}, {204,'B',3}, {205,'B',4}, {301,'C',2} };
    static const struct { int id; const char *name, *course; int yr; const char *tel; } S[] = {
        {1001,"Aarav Sharma","B.Tech CSE",1,"9876543210"},
        {1002,"Diya Patel","B.Tech ECE",2,"9123456780"},
        {1003,"Rohan Mehta","BCA",3,"9988776655"},
        {1004,"Sneha Iyer","B.Tech CSE",4,"9012345678"},
        {1005,"Kabir Singh","BBA",2,"9090909090"} };
    int i;
    if (studentCount || roomCount) { printf("Sample data only loads into an empty system.\n"); return; }
    for (i = 0; i < 6; i++) {
        Room *r = &rooms[roomCount++];
        r->roomNo = R[i].no; r->block = R[i].blk; r->floor = R[i].no / 100;
        r->capacity = R[i].cap; r->occupied = 0; updateOccupancy(r);
    }
    for (i = 0; i < 5; i++) {
        Student *s = &students[studentCount++];
        memset(s, 0, sizeof *s);
        s->id = S[i].id; strcpy(s->name, S[i].name); strcpy(s->course, S[i].course);
        s->year = S[i].yr; s->contactType = CT_MOBILE; strcpy(s->contact.mobile, S[i].tel);
        s->status = ST_REGISTERED; s->regOrder = nextRegOrder++;
    }
    saveAll();
    printf("Loaded 6 rooms and 5 students.\n");
}

int main(void) {
    int ch;
    loadAll();
    do {
        printf("\n========== CODEXA HOSTEL SYSTEM ==========\n");
        printf("1. Student Module      (register / search / update)\n");
        printf("2. Room Module         (add / view / allocate)\n");
        printf("3. Check-in / Check-out and Waiting List\n");
        printf("4. Fees and Reports\n");
        printf("5. Load sample data (demo)\n");
        printf("6. Save and Exit\n");
        ch = readInt("Enter choice: ", 1, 6);
        switch (ch) {
            case 1: studentMenu(); break;
            case 2: roomMenu();    break;
            case 3: checkMenu();   break;
            case 4: feeMenu();     break;
            case 5: loadSampleData(); break;
            case 6: saveAll(); printf("Data saved. Goodbye!\n"); break;
        }
        if (ch != 6) saveAll();
    } while (ch != 6);
    return 0;
}