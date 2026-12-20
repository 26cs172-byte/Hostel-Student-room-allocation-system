#include <stdio.h>
#include "common.h"

Student students[MAX_STUDENTS];
Room rooms[MAX_ROOMS];

int studentCount = 0;
int roomCount = 0;

float DEFAULT_MONTHLY_FEE = 2500.0;

int main()
{
    auto int choice;

    loadData();

    if (roomCount == 0) {
        rooms[0] = (Room){101, "A", 1, 3, 0};
        rooms[1] = (Room){102, "A", 1, 2, 0};
        rooms[2] = (Room){201, "B", 2, 3, 0};

        roomCount = 3;
        saveData();
    }

    do {
        printf("\n====================================");
        printf("\n CODEXA HOSTEL ROOM ALLOCATION SYSTEM");
        printf("\n====================================");

        printf("\n1. Register Student");
        printf("\n2. Search Student");
        printf("\n3. Display Students");
        printf("\n4. Add Room");
        printf("\n5. View Rooms");
        printf("\n6. Allocate Room");
        printf("\n7. Check-in Student");
        printf("\n8. Vacate Room");
        printf("\n9. Update Waiting List");
        printf("\n10. Calculate Hostel Fee");
        printf("\n11. Record Payment");
        printf("\n12. Generate Hostel Report");
        printf("\n0. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                registerStudent();
                break;

            case 2:
                searchStudent();
                break;

            case 3:
                displayStudents();
                break;

            case 4:
                addRoom();
                break;

            case 5:
                viewRooms();
                break;

            case 6:
                allocateRoom();
                break;

            case 7:
                checkInStudent();
                break;

            case 8:
                vacateRoom();
                break;

            case 9:
                updateWaitingList();
                break;

            case 10:
                calculateHostelFee();
                break;

            case 11:
                recordPayment();
                break;

            case 12:
                generateHostelReport();
                break;

            case 0:
                saveData();
                printf("\nData saved successfully!");
                printf("\nThank you for using CODEXA!");
                break;

            default:
                printf("\nInvalid choice!");
        }

    } while(choice != 0);

    return 0;
}# Hostel-Student-room-allocation-system