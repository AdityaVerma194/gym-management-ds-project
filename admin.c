#include "gym.h"

/* simple admin authentication */
int authenticateAdmin(const char *password) {
    return password && strcmp(password, "admin123") == 0;
}

void addMember(void) {
    User u;
    u.id = generateID();
    printf("\n➕  Add Member\n");
    printf("Enter full name: ");
    readLine(u.name, NAME_LEN);
    printf("Enter age: ");
    u.age = readInt(); if (u.age == INT_MIN) u.age = 0;
    printf("Membership (monthly/annual): ");
    readLine(u.membership, sizeof(u.membership));
    printf("Expiry (dd-mm-yyyy): ");
    readLine(u.expiry, DATE_LEN);
    /* default password = full name */
    strncpy(u.password, u.name, PASS_LEN-1); u.password[PASS_LEN-1]=0;
    printf("Set biometric PIN (example 4 digits): ");
    readLine(u.bio, BIO_LEN);

    FILE *fp = fopen(USER_FILE, "ab");
    if (!fp) { printf("Unable to open users file.\n"); return; }
    fwrite(&u, sizeof(User), 1, fp);
    fclose(fp);
    printf("\n✅ Member added. ID: %d  (Password set to full name).\n", u.id);
    printf("Inform user to change password after first login.\n");
}

void viewMembers(void) {
    FILE *fp = fopen(USER_FILE, "rb");
    if (!fp) { printf("No members.\n"); return; }
    User u;
    printf("\n📋 Members List\n");
    while (fread(&u, sizeof(User), 1, fp)) {
        printf("ID:%d | %s | Age:%d | %s | Exp:%s\n", u.id, u.name, u.age, u.membership, u.expiry);
    }
    fclose(fp);
}

void updateMember(void) {
    printf("Enter ID to update: ");
    int id = readInt();
    if (id == INT_MIN) { printf("Invalid ID.\n"); return; }
    FILE *fp = fopen(USER_FILE, "rb+");
    if (!fp) { printf("No users.\n"); return; }
    User u; int found = 0;
    while (fread(&u, sizeof(User), 1, fp)) {
        if (u.id == id) {
            found = 1;
            printf("New full name (leave blank to keep): ");
            char tmp[NAME_LEN]; readLine(tmp, NAME_LEN);
            if (tmp[0]) { strncpy(u.name, tmp, NAME_LEN-1); u.name[NAME_LEN-1]=0; }
            printf("New age (0 to keep): ");
            int a = readInt(); if (a!=INT_MIN && a>0) u.age = a;
            printf("New membership (leave blank to keep): ");
            readLine(tmp, sizeof(u.membership)); if (tmp[0]) { strncpy(u.membership,tmp,sizeof(u.membership)-1); }
            printf("New expiry (dd-mm-yyyy leave blank to keep): ");
            readLine(tmp, DATE_LEN); if (tmp[0]) strncpy(u.expiry,tmp,DATE_LEN-1);
            fseek(fp, -sizeof(User), SEEK_CUR);
            fwrite(&u, sizeof(User), 1, fp);
            printf("Updated.\n");
            break;
        }
    }
    if (!found) printf("ID not found.\n");
    fclose(fp);
}

void deleteMember(void) {
    printf("Enter ID to delete: ");
    int id = readInt();
    if (id == INT_MIN) { printf("Invalid ID.\n"); return; }
    FILE *fp = fopen(USER_FILE, "rb");
    if (!fp) { printf("No users.\n"); return; }
    FILE *tmp = fopen("temp.dat", "wb");
    User u; int removed = 0;
    while (fread(&u, sizeof(User), 1, fp)) {
        if (u.id == id) removed = 1;
        else fwrite(&u, sizeof(User), 1, tmp);
    }
    fclose(fp); fclose(tmp);
    remove(USER_FILE); rename("temp.dat", USER_FILE);
    if (removed) printf("Removed ID %d\n", id); else printf("ID not found.\n");
}

void recordPayment(void) {
    Payment p;
    printf("Enter member ID: ");
    p.id = readInt(); if (p.id==INT_MIN) { printf("Invalid.\n"); return; }
    printf("Enter amount: ");
    p.amount = readFloat();
    printf("Enter UPI ID or 'cash': ");
    readLine(p.upi, sizeof(p.upi));
    strncpy(p.date, todayDate(), DATE_LEN-1); p.date[DATE_LEN-1]=0;
    FILE *fp = fopen(PAYMENT_FILE, "ab");
    if (!fp) { printf("Unable to open payments file.\n"); return; }
    fwrite(&p, sizeof(Payment), 1, fp);
    fclose(fp);
    printf("✅ Payment recorded.\n");
}

void viewPayments(void) {
    FILE *fp = fopen(PAYMENT_FILE, "rb");
    if (!fp) { printf("No payments.\n"); return; }
    Payment p;
    printf("\n💰 Payments\n");
    while (fread(&p, sizeof(Payment), 1, fp)) {
        printf("ID:%d | Amount:%.2f | Date:%s | UPI:%s\n", p.id, p.amount, p.date, p.upi);
    }
    fclose(fp);
}
