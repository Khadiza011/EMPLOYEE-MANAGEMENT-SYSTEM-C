//--------EMPLOYEE MANAGEMENT SYSTEM--------//

#include<stdio.h>
#include<string.h>

struct Employee {
    char name[50];
    int id;
    char position[50];
    char department[50];
    float salary;
};

struct Employee employees[1000];
int count = 0;

const char *filename = "employees.txt";

void save_to_file() {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d,%s,%s,%s,%.2f\n", employees[i].id, employees[i].name,
                employees[i].position, employees[i].department, employees[i].salary);

    }
    fclose(file);
    printf("Data saved to file successfully.\n");
}

void load_from_file() {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("No existing data found. Starting fresh.\n");
        return;
    }

    char line[200];

    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%d,%49[^,],%49[^,],%49[^,],%f",
               &employees[count].id,
               employees[count].name,
               employees[count].position,
               employees[count].department,
               &employees[count].salary);
        count++;
    }

    fclose(file);
    printf("Data loaded from file successfully. %d employees found.\n", count);
}


void add_employee() {
    struct Employee new_employee;
    printf("Enter Employee Name: \n");
    getchar();
    gets(new_employee.name);
    printf("Enter Employee ID: \n");
    scanf("%d", &new_employee.id);
    getchar();
    printf("Enter Employee Position: \n");
    gets(new_employee.position);
    printf("Enter Employee Department: \n");
    gets(new_employee.department);
    printf("Enter Employee Salary: \n");
    scanf("%f", &new_employee.salary);

    employees[count] = new_employee;
    count++;
    printf("Employee added successfully.\n");
    save_to_file();
}

void print_all_employees() {
    if (count == 0) {
        printf("No employees to display.\n");
        return;
    }

    int choice;
    printf("Print Employees:\n");
    printf("1. List all employees.\n");
    printf("2. Filter employees by department or position.\n");
    printf("Enter your choice: \n");
    scanf("%d", &choice);

    if (choice == 1) {
        for (int i = 0; i < count; i++) {
            printf("------------------------------\n");
            printf("Employee ID: %d\n", employees[i].id);
            printf("Name: %s\n", employees[i].name);
            printf("Position: %s\n", employees[i].position);
            printf("Department: %s\n", employees[i].department);
            printf("Salary: %.2f\n", employees[i].salary);
            printf("------------------------------\n");
        }
    }
    else if (choice == 2) {
        int filter_choice;
        printf("Filter by:\n");
        printf("1. Department\n");
        printf("2. Position\n");
        printf("Enter your choice: \n");
        scanf("%d", &filter_choice);
        getchar();

        if (filter_choice == 1) {
            char department[50];
            printf("Enter the department to filter: \n");
            gets(department);

            int found = 0;
            for (int i = 0; i < count; i++) {
                if (strcmp(employees[i].department, department) == 0) {
                    printf("------------------------------\n");
                    printf("Employee ID: %d\n", employees[i].id);
                    printf("Name: %s\n", employees[i].name);
                    printf("Position: %s\n", employees[i].position);
                    printf("Department: %s\n", employees[i].department);
                    printf("Salary: %.2f\n", employees[i].salary);
                    printf("------------------------------\n");
                    found = 1;
                }
            }
            if (!found) {
                printf("No employees found in department '%s'.\n", department);
            }
        } else if (filter_choice == 2) {
            char position[50];
            printf("Enter the position to filter: \n");
            gets(position);

            int found = 0;
            for (int i = 0; i < count; i++) {
                if (strcmp(employees[i].position, position) == 0) {
                    printf("------------------------------\n");
                    printf("Employee ID: %d\n", employees[i].id);
                    printf("Name: %s\n", employees[i].name);
                    printf("Position: %s\n", employees[i].position);
                    printf("Department: %s\n", employees[i].department);
                    printf("Salary: %.2f\n", employees[i].salary);
                    printf("------------------------------\n");
                    found = 1;
                }
            }
            if (!found) {
                printf("No employees found with position '%s'.\n", position);
            }
        }
        else {
            printf("Invalid filter choice.\n");
        }
    }
    else {
        printf("Invalid choice.\n");
    }
return;
}

void update_employee() {
    int id;
    printf("Enter Employee ID to update: \n");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (employees[i].id == id) {
            printf("Employee Found.\n");
            printf("Enter new Position: \n");
            getchar();
            gets(employees[i].position);
            printf("Enter new Department: \n");
            gets(employees[i].department);
            printf("Enter new Salary: \n");
            scanf("%f", &employees[i].salary);

            printf("Employee details updated successfully.\n");
            save_to_file();
            return;
        }
    }
    printf("Employee not found.\n");

return;
}

void delete_employee() {
    int choice;
    printf("Delete by:\n1. Employee ID\n2. Department\nEnter your choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        int id;
        printf("Enter Employee ID: \n");
        scanf("%d", &id);

        for (int i = 0; i < count; i++) {
            if (employees[i].id == id) {
                for (int j = i; j < count - 1; j++) {
                    employees[j] = employees[j + 1];
                }
                count--;
                printf("Employee deleted successfully.\n");
                return;
            }
        }
        printf("Employee not found.\n");

    }
     else if (choice == 2) {
        char department[50];
        printf("Enter Department: \n");
        getchar();
        gets(department);

        int i = 0;
        while (i < count) {
            if (strcmp(employees[i].department, department) == 0) {
                for (int j = i; j < count - 1; j++) {
                    employees[j] = employees[j + 1];
                }
                count--;
            } else {
                i++;
            }
        }
        printf("All employees in the department deleted successfully.\n");

    }
     else {
        printf("Invalid choice.\n");
    }
return;
}

int main() {
    load_from_file();
    while (1) {
        printf("\nEmployee Management System\n");
        printf("1. Add Employee\n");
        printf("2. Print Employees\n");
        printf("3. Update Employee\n");
        printf("4. Delete Employee\n");
        printf("0. Exit\n");
        printf("Enter your choice: \n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_employee();
                break;
            case 2:
                print_all_employees();
                break;
            case 3:
                update_employee();
                break;
            case 4:
                delete_employee();
                break;
            case 0:
                printf("Thank you for using the system.\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
