#include <stdio.h>

// Functions
void updateSector(int grid[3][3]);
void querySector(int grid[3][3]);
void systemDiagnostic(int grid[3][3]);
void printSectorStatus(int status);

void printSectorStatus(int status) {
    if (status & 1)
        printf("Power: ON\n");
    else
        printf("Power: OFF\n");

    if (status & 2)
        printf("Overload: YES\n");
    else
        printf("Overload: NO\n");

    if (status & 4)
        printf("Maintenance Required: YES\n");
    else
        printf("Maintenance Required: NO\n");
}

int main() {
    int grid[3][3] = {0};
    int choice;

    printf("=== IESCO Power Grid Monitoring System ===\n");

    while (1) {
        printf("\nMain Menu:\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            updateSector(grid);
        } 
        else if (choice == 2) {
            querySector(grid);
        } 
        else if (choice == 3) {
            systemDiagnostic(grid);
        } 
        else if (choice == 4) {
            printf("\nExiting system... Goodbye!\n");
            break;
        } 
        else {
            printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

void updateSector(int grid[3][3]) {
    int row, col, option, action;

    printf("\nEnter row (0-2): ");
    scanf("%d", &row);
    printf("Enter column (0-2): ");
    scanf("%d", &col);

    if (row < 0 || row > 2 || col < 0 || col > 2) {
        printf("Invalid coordinates!\n");
        return;
    }

    printf("\nSelect flag to modify:\n");
    printf("1. Power Status\n");
    printf("2. Overload Warning\n");
    printf("3. Maintenance Required\n");
    printf("Enter your choice: ");
    scanf("%d", &option);

    printf("1. Turn ON / Set YES\n");
    printf("2. Turn OFF / Set NO\n");
    printf("Enter action: ");
    scanf("%d", &action);

    if (option == 1) { // Power bit 1
        if (action == 1)
            grid[row][col] = grid[row][col] | 1;   // Turn on
        else if (action == 2)
            grid[row][col] = grid[row][col] & (~1); // Turn off
        else
            printf("Invalid action!\n");
    } 
    else if (option == 2) { // Overload bit 2
        if (action == 1)
            grid[row][col] = grid[row][col] | 2;
        else if (action == 2)
            grid[row][col] = grid[row][col] & (~2);
        else
            printf("Invalid action!\n");
    } 
    else if (option == 3) { // Maintenace bit 4
        if (action == 1)
            grid[row][col] = grid[row][col] | 4;
        else if (action == 2)
            grid[row][col] = grid[row][col] & (~4);
        else
            printf("Invalid action!\n");
    } 
    else {
        printf("Invalid flag option!\n");
    }

    printf("Update complete!\n");
}

void querySector(int grid[3][3]) {
    int row, col;

    printf("\nEnter row (0-2): ");
    scanf("%d", &row);
    printf("Enter column (0-2): ");
    scanf("%d", &col);

    if (row < 0 || row > 2 || col < 0 || col > 2) {
        printf("Invalid coordinates!\n");
        return;
    }

    printf("\nStatus Report for Sector (%d, %d):\n", row, col);
    printf("----------------------------------\n");
    printSectorStatus(grid[row][col]);
}

void systemDiagnostic(int grid[3][3]) {
    int overloadCount = 0;
    int maintenanceCount = 0;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i][j] & 2)
                overloadCount++;
            if (grid[i][j] & 4)
                maintenanceCount++;
        }
    }

    printf("\n--- System Diagnostic Report ---\n");
    printf("Total sectors overloaded: %d\n", overloadCount);
    printf("Total sectors requiring maintenance: %d\n", maintenanceCount);
    printf("--------------------------------\n");
}
