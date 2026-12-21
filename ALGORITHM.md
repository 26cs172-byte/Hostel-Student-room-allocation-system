# Algorithm and Flowchart – Hostel Room Allocation System (Team Codexa)

## Main program
1. Start and load `students.txt`, `rooms.txt` and `fees.txt` (if they exist).
2. Display the main menu and read the choice.
3. Open the selected module: Student, Room, Check-in/Check-out, or Fees and Reports.
4. Save all data after every action.
5. Repeat until the user chooses **Save and Exit**, then save and stop.

## Room allocation with priority waiting list (unique feature)
1. Read the student ID; the student must be registered and have no room.
2. Read the preferred beds per room (0 = any).
3. Search for a room with a vacant bed that matches the preference.
4. If found: assign the bed, `occupied++`, update `vacant` and `full`.
5. If not found: ask whether to join the waiting list; if yes set status = Waiting.
6. Waiting order: higher year first, then earlier registration.

## Check-out and bed reassignment
1. Read the student ID; the student must have a room.
2. If fee dues are pending, refuse the check-out.
3. `occupied--`, update room vacancy, set status = Checked-out.
4. Find the highest-priority waiting student.
5. Suggest the freed bed to that student and, on confirmation, allocate it.

## Fee calculation and payment
1. Read the student ID and months (1–12); the student must have a room.
2. Monthly fee = room rent (by beds per room) + mess charge.
3. Total = monthly fee × months + security deposit; Due = Total − Paid.
4. On payment: `paid += amount`, `due -= amount`, status = Partial or Paid, append a line to `payments.txt`.

## Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Load students, rooms and fees from files]
    B --> C[/Display main menu, read choice/]
    C --> D{Choice}
    D -->|1| S[Student module: register / search / update]
    D -->|2| R[Room module: add / view / allocate]
    D -->|3| K[Check-in / Check-out and waiting list]
    D -->|4| F[Fee and report module]
    D -->|5| L[Load sample data]
    S --> V[Save data to files]
    R --> V
    K --> V
    F --> V
    L --> V
    V --> C
    D -->|6| X[Save data] --> Z([Stop])

    R --> R1{Vacant bed available?}
    R1 -->|Yes| R2[Assign bed, update room occupancy]
    R1 -->|No| R3{Join waiting list?}
    R3 -->|Yes| R4[Status = Waiting, rank by year then registration]
    R3 -->|No| R5[Stay registered]

    K --> K1{Check-out: dues pending?}
    K1 -->|Yes| K2[Refuse check-out]
    K1 -->|No| K3[Free the bed, status = Checked-out]
    K3 --> K4{Waiting student exists?}
    K4 -->|Yes| K5[Suggest and allocate bed to highest priority student]
    K4 -->|No| K6[Bed stays vacant]
```
