#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct profile {
    char id[50];
    char password[50];
};

int main() {
    FILE *fm;
    struct profile admin;

    fm = fopen("Manager.dat", "wb");
    if (fm == NULL) {
        printf("\nError: Could not create/open Manager.dat file.");
        exit(1);
    }

    printf("\n--- Set Manager Credentials ---\n");
    printf("Enter Manager ID: ");
    scanf("%s", admin.id);

    printf("Enter Manager Password: ");
    scanf("%s", admin.password);

    fwrite(&admin, sizeof(struct profile), 1, fm);
    fclose(fm);

    printf("\nManager credentials have been set successfully.\n");

    return 0;
}

