#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ================= STRUCTURES ================= */

struct Patient {
    int id;
    char name[50];
    int age;
    char gender[10];
    char disease[50];
    char doctor[50];
    char bloodGroup[5];
    char contact[15];
};

struct Hospital {
    char name[50];
    char city[20];
    char type[20];
    int beds;
    int wards;
    float fees;
    char contact[15];
};

/* ============== FUNCTION DECLARATION ============== */

void addPatient();
void viewPatients();
void searchPatient();
void showHospitals();
void sortHospitalsByBeds();

/* ================= MAIN FUNCTION ================= */

int main() {
    int choice;

    do {
        printf("\n\n===== HOSPITAL MANAGEMENT SYSTEM =====");
        printf("\n1. Add Patient");
        printf("\n2. View All Patients");
        printf("\n3. Search Patient");
        printf("\n4. View Hospitals");
        printf("\n5. Sort Hospitals by Beds");
        printf("\n6. Exit");
        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addPatient(); break;
            case 2: viewPatients(); break;
            case 3: searchPatient(); break;
            case 4: showHospitals(); break;
            case 5: sortHospitalsByBeds(); break;
            case 6: printf("\nProgram Ended."); break;
            default: printf("\nInvalid Choice!");
        }
    } while (choice != 6);

    return 0;
}

/* ================= PATIENT MODULE ================= */

void addPatient() {
    struct Patient p;
    FILE *fp = fopen("patient.dat", "ab");

    if (fp == NULL) {
        printf("\nFile Error!");
        return;
    }

    printf("\nEnter Patient ID: ");
    scanf("%d", &p.id);

    printf("Enter Patient Name: ");
    scanf("%s", p.name);

    printf("Enter Age: ");
    scanf("%d", &p.age);

    printf("Enter Gender: ");
    scanf("%s", p.gender);

    printf("Enter Blood Group: ");
    scanf("%s", p.bloodGroup);

    printf("Enter Disease: ");
    scanf("%s", p.disease);

    printf("Enter Doctor Name: ");
    scanf("%s", p.doctor);

    printf("Enter Contact Number: ");
    scanf("%s", p.contact);

    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);

    printf("\nPatient Added Successfully!");
}

void viewPatients() {
    struct Patient p;
    FILE *fp = fopen("patient.dat", "rb");

    if (fp == NULL) {
        printf("\nNo Patient Records Found!");
        return;
    }

    printf("\n--------------------------------------------------------------------------------------------");
    printf("\n%-5s %-12s %-5s %-8s %-7s %-12s %-12s %-12s",
           "ID", "Name", "Age", "Gender", "Blood", "Disease", "Doctor", "Contact");
    printf("\n--------------------------------------------------------------------------------------------");

    while (fread(&p, sizeof(p), 1, fp)) {
        printf("\n%-5d %-12s %-5d %-8s %-7s %-12s %-12s %-12s",
               p.id, p.name, p.age, p.gender,
               p.bloodGroup, p.disease, p.doctor, p.contact);
    }

    printf("\n--------------------------------------------------------------------------------------------");
    fclose(fp);
}

void searchPatient() {
    struct Patient p;
    int id, found = 0;
    FILE *fp = fopen("patient.dat", "rb");

    if (fp == NULL) {
        printf("\nFile Not Found!");
        return;
    }

    printf("\nEnter Patient ID to Search: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.id == id) {
            printf("\n\nPatient Record Found");
            printf("\n----------------------------");
            printf("\nID          : %d", p.id);
            printf("\nName        : %s", p.name);
            printf("\nAge         : %d", p.age);
            printf("\nGender      : %s", p.gender);
            printf("\nBlood Group : %s", p.bloodGroup);
            printf("\nDisease     : %s", p.disease);
            printf("\nDoctor      : %s", p.doctor);
            printf("\nContact     : %s", p.contact);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nPatient Not Found!");

    fclose(fp);
}

/* ================= HOSPITAL MODULE ================= */

void showHospitals() {
    struct Hospital h[3] = {
        {"City Hospital", "Delhi", "Government", 120, 10, 500.0, "9876543210"},
        {"Care Hospital", "Mumbai", "Private", 80, 8, 400.0, "9123456780"},
        {"Life Hospital", "Jaipur", "Private", 150, 12, 600.0, "9988776655"}
    };

    int i;

    printf("\n------------------------------------------------------------------------------------------------");
    printf("\n%-18s %-10s %-12s %-6s %-6s %-8s %-12s",
           "Hospital Name", "City", "Type", "Beds", "Wards", "Fees", "Contact");
    printf("\n------------------------------------------------------------------------------------------------");

    for (i = 0; i < 3; i++) {
        printf("\n%-18s %-10s %-12s %-6d %-6d %-8.2f %-12s",
               h[i].name, h[i].city, h[i].type,
               h[i].beds, h[i].wards, h[i].fees, h[i].contact);
    }

    printf("\n------------------------------------------------------------------------------------------------");
}

void sortHospitalsByBeds() {
    struct Hospital h[3] = {
        {"City Hospital", "Delhi", "Government", 120, 10, 500.0, "9876543210"},
        {"Care Hospital", "Mumbai", "Private", 80, 8, 400.0, "9123456780"},
        {"Life Hospital", "Jaipur", "Private", 150, 12, 600.0, "9988776655"}
    };

    struct Hospital temp;
    int i, j;

    for (i = 0; i < 2; i++) {
        for (j = i + 1; j < 3; j++) {
            if (h[i].beds < h[j].beds) {
                temp = h[i];
                h[i] = h[j];
                h[j] = temp;
            }
        }
    }

    printf("\nHospitals Sorted by Beds (Descending):\n");

    for (i = 0; i < 3; i++) {
        printf("%-18s Beds: %d\n", h[i].name, h[i].beds);
    }
}

