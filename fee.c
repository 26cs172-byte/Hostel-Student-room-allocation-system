/* fee.c - MODULE 4: Fee calculation, payments and reports (Member 4) */
#include "hostel.h"

/* Pointers: fills 'out' using the student's room and the shared settings */
void calculateHostelFee(const Student *s, const Room *r, int months, HostelFee *out) {
    auto float rent, mess, total;         /* auto: local fee values */
    rent  = g_feeByCapacity[r->capacity];
    mess  = g_messCharge;
    total = (rent + mess) * months + g_securityDeposit;

    out->studentId  = s->id;
    out->monthlyFee = rent + mess;
    out->due        = total - out->paid;
    if (out->due < 0) out->due = 0;
    out->status = out->due == 0 ? FEE_PAID : (out->paid > 0 ? FEE_PARTIAL : FEE_UNPAID);
}

static void feeCalculation(void) {
    int idx = findStudentIndex(readInt("Student ID: ", 1, 99999)), ri, fi, months;
    if (idx < 0) { printf("Student not found.\n"); return; }
    if (!students[idx].roomNo || (ri = findRoomIndex(students[idx].roomNo)) < 0) {
        printf("Student has no allocated room; fee cannot be calculated.\n"); return;
    }
    months = readInt("Number of months (1-12): ", 1, 12);
    fi = findFeeIndex(students[idx].id);
    if (fi < 0) {
        if (feeCount >= MAX_STUDENTS) { printf("Fee table full.\n"); return; }
        fi = feeCount++;
        memset(&fees[fi], 0, sizeof fees[fi]);
    }
    calculateHostelFee(&students[idx], &rooms[ri], months, &fees[fi]);
    printf("Monthly fee (rent + mess): Rs. %.2f\n", fees[fi].monthlyFee);
    printf("Total for %d month(s) + deposit Rs. %.2f\n", months, g_securityDeposit);
    printf("Paid: Rs. %.2f | Due: Rs. %.2f\n", fees[fi].paid, fees[fi].due);
}

void recordPayment(void) {
    int id = readInt("Student ID: ", 1, 99999), fi = findFeeIndex(id);
    float amt; FILE *log; time_t now = time(NULL); char ts[32];
    if (fi < 0) { printf("No fee calculated yet. Use 'Calculate fee' first.\n"); return; }
    if (fees[fi].due <= 0) { printf("No dues pending.\n"); return; }
    printf("Due: Rs. %.2f\n", fees[fi].due);
    amt = readFloat("Amount paying: ", 1.0f, fees[fi].due);
    fees[fi].paid += amt;
    fees[fi].due  -= amt;
    fees[fi].status = fees[fi].due <= 0.005f ? FEE_PAID : FEE_PARTIAL;
    if (fees[fi].due < 0.005f) fees[fi].due = 0;
    strftime(ts, sizeof ts, "%Y-%m-%d %H:%M", localtime(&now));
    if ((log = fopen("payments.txt", "a")) != NULL) {      /* payment history */
        fprintf(log, "%s|student %d|paid %.2f|due %.2f\n", ts, id, amt, fees[fi].due);
        fclose(log);
    }
    printf("Payment of Rs. %.2f recorded. Remaining due: Rs. %.2f\n", amt, fees[fi].due);
}

void viewFeeStatus(void) {
    int i, idx;
    if (!feeCount) { printf("No fee records yet.\n"); return; }
    printf("\n%-6s %-20s %-10s %-10s %-10s %s\n", "ID", "Name", "Monthly", "Paid", "Due", "Status");
    for (i = 0; i < feeCount; i++) {
        const char *st = fees[i].status == FEE_PAID ? "Paid" : fees[i].status == FEE_PARTIAL ? "Partial" : "Unpaid";
        idx = findStudentIndex(fees[i].studentId);
        printf("%-6d %-20s %-10.2f %-10.2f %-10.2f %s\n", fees[i].studentId,
               idx >= 0 ? students[idx].name : "?", fees[i].monthlyFee, fees[i].paid, fees[i].due, st);
    }
}

void generateHostelReport(void) {
    int i, counts[5] = {0}, beds = 0, occ = 0, waiting;
    float paid = 0, due = 0;
    for (i = 0; i < studentCount; i++) counts[students[i].status]++;
    for (i = 0; i < roomCount; i++) { beds += rooms[i].capacity; occ += rooms[i].occupied; }
    for (i = 0; i < feeCount; i++) { paid += fees[i].paid; due += fees[i].due; }
    waiting = counts[ST_WAITING];

    printf("\n=========== HOSTEL REPORT ===========\n");
    printf("Students registered : %d\n", studentCount);
    printf("  Registered only   : %d\n  Allocated         : %d\n  Checked-in        : %d\n  Checked-out       : %d\n  On waiting list   : %d\n",
           counts[ST_REGISTERED], counts[ST_ALLOCATED], counts[ST_CHECKED_IN], counts[ST_CHECKED_OUT], waiting);
    printf("Rooms: %d | Beds: %d | Occupied: %d | Vacant: %d | Occupancy: %.1f%%\n",
           roomCount, beds, occ, beds - occ, beds ? 100.0f * occ / beds : 0.0f);
    printf("Fees collected: Rs. %.2f | Fees pending: Rs. %.2f\n", paid, due);
    if (waiting) showWaitingList();
    viewRooms();
}

void feeMenu(void) {
    int ch;
    do {
        printf("\n--- FEE & REPORT MODULE ---\n1. Calculate fee\n2. Record payment\n3. View fee status\n4. Hostel report\n5. List all students\n0. Back\n");
        ch = readInt("Enter choice: ", 0, 5);
        switch (ch) {
            case 1: feeCalculation();      break;
            case 2: recordPayment();       break;
            case 3: viewFeeStatus();       break;
            case 4: generateHostelReport(); break;
            case 5: listStudents();        break;
        }
    } while (ch != 0);
}
