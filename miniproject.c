#include <stdio.h>
#include <string.h>

#define MAX 100
#define WEEK_DAYS 7
#define DAILY_QUOTA 10
#define PAID_LEAVES 1

struct Employee {
    int id;
    char name[30];
    char designation[20];
    float salary;
    int experience;
    char qualification[30];
};

struct Employee emp[MAX];
int empCount = 0;

/* ================= FILE HANDLING ================= */

void loadFromFile() {
    FILE *fp = fopen("employee.csv", "r");
    if (fp == NULL) return;

    while (fscanf(fp, "%d,%29[^,],%19[^,],%f,%d,%29[^,\n]\n",
                  &emp[empCount].id,
                  emp[empCount].name,
                  emp[empCount].designation,
                  &emp[empCount].salary,
                  &emp[empCount].experience,
                  emp[empCount].qualification) == 6) {
        empCount++;
    }

    fclose(fp);
}

void saveToFile() {
    FILE *fp = fopen("employee.csv", "w");
    if (fp == NULL) return;

    for (int i = 0; i < empCount; i++) {
        fprintf(fp, "%d,%s,%s,%.2f,%d,%s\n",
                emp[i].id,
                emp[i].name,
                emp[i].designation,
                emp[i].salary,
                emp[i].experience,
                emp[i].qualification);
    }

    fclose(fp);
}

void savePayrollToFile(int id, int week, float totalHours,
                       float overtimeHours, float netSalary) {

    FILE *fp = fopen("payroll.csv", "a");
    if (fp == NULL) return;

    fprintf(fp, "%d,%d,%.2f,%.2f,%.2f\n",
            id, week, totalHours, overtimeHours, netSalary);

    fclose(fp);
}

/* ================= UTILITY ================= */

int findEmployee(int id) {
    for (int i = 0; i < empCount; i++) {
        if (emp[i].id == id)
            return i;
    }
    return -1;
}

/* ================= PAYROLL LOGIC ================= */

void generateWeeklyPayroll() {
    int id;
    printf("Enter Employee ID: ");
    scanf("%d", &id);

    int index = findEmployee(id);
    if (index == -1) {
        printf("Employee not found!\n");
        return;
    }

    float hours[WEEK_DAYS];
    float totalHours = 0;
    float effectiveDays = 0;

    printf("Enter hours worked for 7 days:\n");
    for (int i = 0; i < WEEK_DAYS; i++) {
        printf("Day %d: ", i + 1);
        scanf("%f", &hours[i]);

        totalHours += hours[i];

        if (hours[i] >= 0.8 * DAILY_QUOTA)
            effectiveDays += 1;
        else if (hours[i] >= 0.5 * DAILY_QUOTA)
            effectiveDays += 0.5;
    }

    if (effectiveDays < WEEK_DAYS)
        effectiveDays += PAID_LEAVES;

    if (effectiveDays > WEEK_DAYS)
        effectiveDays = WEEK_DAYS;

    float perDaySalary = emp[index].salary / WEEK_DAYS;
    float deduction = (WEEK_DAYS - effectiveDays) * perDaySalary;

    float weeklyQuota = WEEK_DAYS * DAILY_QUOTA;
    float overtimeHours = 0;
    float overtimeBonus = 0;

    if (totalHours > weeklyQuota) {
        overtimeHours = totalHours - weeklyQuota;
        float hourlyRate = emp[index].salary / weeklyQuota;
        overtimeBonus = overtimeHours * hourlyRate * 1.5;
    }

    int rating;
    printf("Enter performance rating (1-5): ");
    scanf("%d", &rating);

    float ratingBonus = 0;
    if (rating == 5)
        ratingBonus = emp[index].salary * 0.20;
    else if (rating == 4)
        ratingBonus = emp[index].salary * 0.10;
    else if (rating == 3)
        ratingBonus = emp[index].salary * 0.05;

    float netSalary = emp[index].salary - deduction + overtimeBonus + ratingBonus;

    int week;
    printf("Enter week number: ");
    scanf("%d", &week);

    savePayrollToFile(id, week, totalHours, overtimeHours, netSalary);

    printf("\nPayroll Generated Successfully!\n");
    printf("Net Salary: %.2f\n", netSalary);
}

/* ================= EMPLOYEE MANAGEMENT ================= */

void addEmployee() {
    int n;

    printf("How many employees to add: ");
    scanf("%d", &n);

    for (int i = 0; i < n && empCount < MAX; i++) {
        printf("\nEmployee %d\n", i + 1);

        printf("ID: ");
        scanf("%d", &emp[empCount].id);

        if (findEmployee(emp[empCount].id) != -1) {
            printf("Duplicate ID not allowed!\n");
            i--;
            continue;
        }

        printf("Name: ");
        scanf("%29s", emp[empCount].name);

        printf("Designation: ");
        scanf("%19s", emp[empCount].designation);

        printf("Weekly Salary: ");
        scanf("%f", &emp[empCount].salary);

        printf("Experience (years): ");
        scanf("%d", &emp[empCount].experience);

        printf("Qualification: ");
        getchar();  // 🔥 FIX: clear buffer
        fgets(emp[empCount].qualification, 30, stdin);
        emp[empCount].qualification[strcspn(emp[empCount].qualification, "\n")] = 0;

        empCount++;
    }

    saveToFile();
    printf("Employees added successfully!\n");
}

void viewEmployees() {
    printf("\nID\tName\tDesignation\tSalary\tExp\tQualification\n");

    for (int i = 0; i < empCount; i++) {
        printf("%d\t%s\t%s\t%.2f\t%d\t%s\n",
               emp[i].id,
               emp[i].name,
               emp[i].designation,
               emp[i].salary,
               emp[i].experience,
               emp[i].qualification);
    }
}

void updateSalary() {
    int id;
    printf("Enter Employee ID to update salary: ");
    scanf("%d", &id);

    int index = findEmployee(id);

    if (index == -1) {
        printf("Employee not found!\n");
        return;
    }

    float newSalary;
    printf("Current Salary: %.2f\n", emp[index].salary);
    printf("Enter New Weekly Salary: ");
    scanf("%f", &newSalary);

    if (newSalary <= 0) {
        printf("Invalid salary!\n");
        return;
    }

    emp[index].salary = newSalary;

    saveToFile();

    printf("Salary updated successfully!\n");
}

void deleteEmployee() {
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);

    int index = findEmployee(id);
    if (index == -1) {
        printf("Employee not found!\n");
        return;
    }

    for (int i = index; i < empCount - 1; i++) {
        emp[i] = emp[i + 1];
    }

    empCount--;
    saveToFile();

    printf("Employee deleted successfully!\n");
}

/* ================= LOGIN SYSTEM ================= */

int adminLogin() {
    char password[20];
    printf("Enter admin password: ");
    scanf("%19s", password);

    if (strcmp(password, "admin") == 0)
        return 1;

    return 0;
}

int employeeLogin() {
    int id;
    printf("Enter Employee ID: ");
    scanf("%d", &id);

    if (findEmployee(id) == -1) {
        printf("Invalid ID!\n");
        return -1;
    }

    return id;
}

/* ================= MAIN ================= */

int main() {
    loadFromFile();

    int choice;

    while (1) {
        printf("\n--- PAYROLL SYSTEM ---\n");
        printf("1. Admin Login\n");
        printf("2. Employee Login\n");
        printf("3. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            if (!adminLogin()) {
                printf("Wrong Password!\n");
                continue;
            }

            int adminChoice;
            while (1) {
                printf("\n--- ADMIN MENU ---\n");
                printf("1. Add Employee\n");
                printf("2. View Employees\n");
                printf("3. Generate Weekly Payroll\n");
                printf("4. Delete Employee\n");
                printf("5. Update salary\n");
                printf("6. Back\n");
                printf("Choice: ");
                scanf("%d", &adminChoice);

                if (adminChoice == 1) addEmployee();
                else if (adminChoice == 2) viewEmployees();
                else if (adminChoice == 3) generateWeeklyPayroll();
                else if (adminChoice == 4) deleteEmployee();
                else if (adminChoice == 5) updateSalary();
                else if (adminChoice == 6) break;
                else printf("Invalid choice!\n");
            }
        }

        else if (choice == 2) {
            int id = employeeLogin();
            if (id == -1) continue;

            int index = findEmployee(id);

            int empChoice;
            while (1) {
                printf("\n--- EMPLOYEE MENU ---\n");
                printf("1. View My Details\n");
                printf("2. Logout\n");
                printf("Choice: ");
                scanf("%d", &empChoice);

                if (empChoice == 1) {
                    printf("\nID: %d\n", emp[index].id);
                    printf("Name: %s\n", emp[index].name);
                    printf("Designation: %s\n", emp[index].designation);
                    printf("Weekly Salary: %.2f\n", emp[index].salary);
                    printf("Experience: %d years\n", emp[index].experience);
                    printf("Qualification: %s\n", emp[index].qualification);
                }
                else if (empChoice == 2)
                    break;
                else
                    printf("Invalid choice!\n");
            }
        }

        else if (choice == 3) {
            printf("Exiting...\n");
            break;
        }

        else {
            printf("Invalid choice!\n");
        }
    }

    return 0;
}