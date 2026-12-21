/*
 * REG.98 - Health Information Management System
 * Complete menu-driven C project (console application)
 * Data is stored in CSV files in the same folder as the executable.
 *
 * Compile: gcc main.c -o reg98 -std=c99
 * Run:     ./reg98       (Windows: reg98.exe)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define NAME_LEN 80
#define PHONE_LEN 24
#define TEXT_LEN 160
#define DATE_LEN 16

typedef struct {
    int id;
    char name[NAME_LEN];
    int age;
    char gender[16];
    char phone[PHONE_LEN];
    char address[TEXT_LEN];
} Patient;

typedef struct {
    int id;
    char name[NAME_LEN];
    char specialization[TEXT_LEN];
    char phone[PHONE_LEN];
} Doctor;

typedef struct {
    int id;
    int patientId;
    int doctorId;
    char date[DATE_LEN];
    char time[16];
    char reason[TEXT_LEN];
    char status[24];
} Appointment;

typedef struct {
    int id;
    int patientId;
    char date[DATE_LEN];
    char diagnosis[TEXT_LEN];
    char treatment[TEXT_LEN];
    char notes[TEXT_LEN];
} MedicalRecord;

typedef struct {
    int id;
    int patientId;
    float consultationFee;
    float medicineFee;
    float otherFee;
    float total;
    char date[DATE_LEN];
    char paymentStatus[20];
} Bill;

static void readLine(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    buffer[strcspn(buffer, "\n")] = '\0';
}

static int readInt(const char *prompt) {
    char line[64], *end;
    long value;
    for (;;) {
        readLine(prompt, line, sizeof(line));
        value = strtol(line, &end, 10);
        while (*end && isspace((unsigned char)*end)) end++;
        if (line[0] != '\0' && *end == '\0') return (int)value;
        puts("Please enter a valid whole number.");
    }
}

static float readFloat(const char *prompt) {
    char line[64], *end;
    float value;
    for (;;) {
        readLine(prompt, line, sizeof(line));
        value = strtof(line, &end);
        while (*end && isspace((unsigned char)*end)) end++;
        if (line[0] != '\0' && *end == '\0' && value >= 0.0f) return value;
        puts("Please enter a valid non-negative amount.");
    }
}

static void cleanField(char *s) {
    /* CSV files use commas as separators; replace commas in user input. */
    for (; *s; ++s) if (*s == ',') *s = ';';
}

static int nextId(const char *filename) {
    FILE *fp = fopen(filename, "r");
    char line[1024];
    int maxId = 0, id;
    if (!fp) return 1;
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,", &id) == 1 && id > maxId) maxId = id;
    }
    fclose(fp);
    return maxId + 1;
}

static int patientExists(int id) {
    FILE *fp = fopen("patients.csv", "r");
    char line[512];
    int found = 0, current;
    if (!fp) return 0;
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,", &current) == 1 && current == id) { found = 1; break; }
    }
    fclose(fp);
    return found;
}

static int doctorExists(int id) {
    FILE *fp = fopen("doctors.csv", "r");
    char line[512];
    int found = 0, current;
    if (!fp) return 0;
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,", &current) == 1 && current == id) { found = 1; break; }
    }
    fclose(fp);
    return found;
}

static void addPatient(void) {
    Patient p;
    FILE *fp = fopen("patients.csv", "a");
    if (!fp) { puts("Unable to open patients.csv"); return; }
    p.id = nextId("patients.csv");
    readLine("Patient name: ", p.name, sizeof(p.name));
    p.age = readInt("Age: ");
    readLine("Gender: ", p.gender, sizeof(p.gender));
    readLine("Phone: ", p.phone, sizeof(p.phone));
    readLine("Address: ", p.address, sizeof(p.address));
    cleanField(p.name); cleanField(p.gender); cleanField(p.phone); cleanField(p.address);
    fprintf(fp, "%d,%s,%d,%s,%s,%s\n", p.id, p.name, p.age, p.gender, p.phone, p.address);
    fclose(fp);
    printf("Patient registered successfully. Patient ID: %d\n", p.id);
}

static void listPatients(void) {
    FILE *fp = fopen("patients.csv", "r");
    char line[512];
    Patient p;
    if (!fp) { puts("No patient records found."); return; }
    puts("\n--- PATIENT LIST ---");
    printf("%-5s %-22s %-5s %-10s %-16s %s\n", "ID", "Name", "Age", "Gender", "Phone", "Address");
    puts("----------------------------------------------------------------------------");
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,%79[^,],%d,%15[^,],%23[^,],%159[^\n]",
                   &p.id, p.name, &p.age, p.gender, p.phone, p.address) == 6)
            printf("%-5d %-22.22s %-5d %-10.10s %-16.16s %s\n",
                   p.id, p.name, p.age, p.gender, p.phone, p.address);
    }
    fclose(fp);
}

static void searchPatient(void) {
    FILE *fp = fopen("patients.csv", "r");
    char line[512];
    int id, found = 0;
    Patient p;
    if (!fp) { puts("No patient records found."); return; }
    id = readInt("Enter patient ID: ");
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,%79[^,],%d,%15[^,],%23[^,],%159[^\n]",
                   &p.id, p.name, &p.age, p.gender, p.phone, p.address) == 6 && p.id == id) {
            printf("\nID: %d\nName: %s\nAge: %d\nGender: %s\nPhone: %s\nAddress: %s\n",
                   p.id, p.name, p.age, p.gender, p.phone, p.address);
            found = 1; break;
        }
    }
    fclose(fp);
    if (!found) puts("Patient not found.");
}

static void addDoctor(void) {
    Doctor d;
    FILE *fp = fopen("doctors.csv", "a");
    if (!fp) { puts("Unable to open doctors.csv"); return; }
    d.id = nextId("doctors.csv");
    readLine("Doctor name: ", d.name, sizeof(d.name));
    readLine("Specialization: ", d.specialization, sizeof(d.specialization));
    readLine("Phone: ", d.phone, sizeof(d.phone));
    cleanField(d.name); cleanField(d.specialization); cleanField(d.phone);
    fprintf(fp, "%d,%s,%s,%s\n", d.id, d.name, d.specialization, d.phone);
    fclose(fp);
    printf("Doctor added successfully. Doctor ID: %d\n", d.id);
}

static void listDoctors(void) {
    FILE *fp = fopen("doctors.csv", "r");
    char line[512];
    Doctor d;
    if (!fp) { puts("No doctor records found."); return; }
    puts("\n--- DOCTOR LIST ---");
    printf("%-5s %-24s %-28s %s\n", "ID", "Name", "Specialization", "Phone");
    puts("--------------------------------------------------------------------------");
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,%79[^,],%159[^,],%23[^\n]",
                   &d.id, d.name, d.specialization, d.phone) == 4)
            printf("%-5d %-24.24s %-28.28s %s\n", d.id, d.name, d.specialization, d.phone);
    }
    fclose(fp);
}

static void bookAppointment(void) {
    Appointment a;
    FILE *fp;
    a.patientId = readInt("Patient ID: ");
    if (!patientExists(a.patientId)) { puts("Patient ID does not exist. Register the patient first."); return; }
    a.doctorId = readInt("Doctor ID: ");
    if (!doctorExists(a.doctorId)) { puts("Doctor ID does not exist. Add the doctor first."); return; }
    fp = fopen("appointments.csv", "a");
    if (!fp) { puts("Unable to open appointments.csv"); return; }
    a.id = nextId("appointments.csv");
    readLine("Appointment date (DD-MM-YYYY): ", a.date, sizeof(a.date));
    readLine("Appointment time: ", a.time, sizeof(a.time));
    readLine("Reason: ", a.reason, sizeof(a.reason));
    cleanField(a.date); cleanField(a.time); cleanField(a.reason);
    strcpy(a.status, "Booked");
    fprintf(fp, "%d,%d,%d,%s,%s,%s,%s\n", a.id, a.patientId, a.doctorId,
            a.date, a.time, a.reason, a.status);
    fclose(fp);
    printf("Appointment booked. Appointment ID: %d\n", a.id);
}

static void listAppointments(void) {
    FILE *fp = fopen("appointments.csv", "r");
    char line[512];
    Appointment a;
    if (!fp) { puts("No appointments found."); return; }
    puts("\n--- APPOINTMENTS ---");
    printf("%-5s %-9s %-9s %-14s %-10s %-24s %s\n",
           "ID", "Patient", "Doctor", "Date", "Time", "Reason", "Status");
    puts("----------------------------------------------------------------------------------------");
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,%d,%d,%15[^,],%15[^,],%159[^,],%23[^\n]",
                   &a.id, &a.patientId, &a.doctorId, a.date, a.time, a.reason, a.status) == 7)
            printf("%-5d %-9d %-9d %-14s %-10s %-24.24s %s\n",
                   a.id, a.patientId, a.doctorId, a.date, a.time, a.reason, a.status);
    }
    fclose(fp);
}

static void addMedicalRecord(void) {
    MedicalRecord r;
    FILE *fp;
    r.patientId = readInt("Patient ID: ");
    if (!patientExists(r.patientId)) { puts("Patient not found. Register the patient first."); return; }
    fp = fopen("medical_records.csv", "a");
    if (!fp) { puts("Unable to open medical_records.csv"); return; }
    r.id = nextId("medical_records.csv");
    readLine("Date (DD-MM-YYYY): ", r.date, sizeof(r.date));
    readLine("Diagnosis: ", r.diagnosis, sizeof(r.diagnosis));
    readLine("Treatment: ", r.treatment, sizeof(r.treatment));
    readLine("Notes: ", r.notes, sizeof(r.notes));
    cleanField(r.date); cleanField(r.diagnosis); cleanField(r.treatment); cleanField(r.notes);
    fprintf(fp, "%d,%d,%s,%s,%s,%s\n", r.id, r.patientId, r.date,
            r.diagnosis, r.treatment, r.notes);
    fclose(fp);
    printf("Medical record saved. Record ID: %d\n", r.id);
}

static void listMedicalRecords(void) {
    FILE *fp = fopen("medical_records.csv", "r");
    char line[700];
    MedicalRecord r;
    int patientId;
    if (!fp) { puts("No medical records found."); return; }
    patientId = readInt("Enter patient ID (0 for all records): ");
    puts("\n--- MEDICAL RECORDS ---");
    printf("%-5s %-9s %-14s %-25s %-25s %s\n", "ID", "Patient", "Date", "Diagnosis", "Treatment", "Notes");
    puts("------------------------------------------------------------------------------------------------");
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,%d,%15[^,],%159[^,],%159[^,],%159[^\n]",
                   &r.id, &r.patientId, r.date, r.diagnosis, r.treatment, r.notes) == 6 &&
            (patientId == 0 || patientId == r.patientId))
            printf("%-5d %-9d %-14s %-25.25s %-25.25s %s\n",
                   r.id, r.patientId, r.date, r.diagnosis, r.treatment, r.notes);
    }
    fclose(fp);
}

static void createBill(void) {
    Bill b;
    FILE *fp;
    b.patientId = readInt("Patient ID: ");
    if (!patientExists(b.patientId)) { puts("Patient not found. Register the patient first."); return; }
    fp = fopen("bills.csv", "a");
    if (!fp) { puts("Unable to open bills.csv"); return; }
    b.id = nextId("bills.csv");
    readLine("Bill date (DD-MM-YYYY): ", b.date, sizeof(b.date));
    b.consultationFee = readFloat("Consultation fee: ");
    b.medicineFee = readFloat("Medicine fee: ");
    b.otherFee = readFloat("Other charges: ");
    b.total = b.consultationFee + b.medicineFee + b.otherFee;
    readLine("Payment status (Paid/Pending): ", b.paymentStatus, sizeof(b.paymentStatus));
    cleanField(b.date); cleanField(b.paymentStatus);
    fprintf(fp, "%d,%d,%s,%.2f,%.2f,%.2f,%.2f,%s\n", b.id, b.patientId,
            b.date, b.consultationFee, b.medicineFee, b.otherFee, b.total, b.paymentStatus);
    fclose(fp);
    printf("Bill created. Bill ID: %d | Total: Rs. %.2f\n", b.id, b.total);
}

static void listBills(void) {
    FILE *fp = fopen("bills.csv", "r");
    char line[512];
    Bill b;
    if (!fp) { puts("No bills found."); return; }
    puts("\n--- BILLING REPORT ---");
    printf("%-5s %-9s %-14s %-12s %-12s %-12s %-12s %s\n",
           "ID", "Patient", "Date", "Consult", "Medicine", "Other", "Total", "Status");
    puts("------------------------------------------------------------------------------------------------");
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,%d,%15[^,],%f,%f,%f,%f,%19[^\n]",
                   &b.id, &b.patientId, b.date, &b.consultationFee, &b.medicineFee,
                   &b.otherFee, &b.total, b.paymentStatus) == 8)
            printf("%-5d %-9d %-14s %-12.2f %-12.2f %-12.2f %-12.2f %s\n",
                   b.id, b.patientId, b.date, b.consultationFee, b.medicineFee,
                   b.otherFee, b.total, b.paymentStatus);
    }
    fclose(fp);
}

static void showMenu(void) {
    puts("\n==============================================");
    puts(" REG.98 - HEALTH INFORMATION MANAGEMENT SYSTEM");
    puts("==============================================");
    puts("1. Register patient");
    puts("2. View all patients");
    puts("3. Search patient by ID");
    puts("4. Add doctor");
    puts("5. View doctors");
    puts("6. Book appointment");
    puts("7. View appointments");
    puts("8. Add medical record");
    puts("9. View medical records");
    puts("10. Create patient bill");
    puts("11. View billing report");
    puts("0. Exit");
    puts("----------------------------------------------");
}

int main(void) {
    int choice;
    puts("Welcome to REG.98 Health Information Management System");
    for (;;) {
        showMenu();
        choice = readInt("Enter your choice: ");
        switch (choice) {
            case 1: addPatient(); break;
            case 2: listPatients(); break;
            case 3: searchPatient(); break;
            case 4: addDoctor(); break;
            case 5: listDoctors(); break;
            case 6: bookAppointment(); break;
            case 7: listAppointments(); break;
            case 8: addMedicalRecord(); break;
            case 9: listMedicalRecords(); break;
            case 10: createBill(); break;
            case 11: listBills(); break;
            case 0: puts("Thank you for using the system. Goodbye!"); return 0;
            default: puts("Invalid choice. Please select a menu number.");
        }
    }
}
