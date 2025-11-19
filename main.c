#include "gym.h"
#include <stdio.h>

/* ANSI color codes - Swordigo light theme */
#define CLR_RESET   "\033[0m"
#define CLR_BOLD    "\033[1m"
#define CLR_CYAN_BG "\033[46m"
#define CLR_BLUE    "\033[34m"
#define CLR_WHITE   "\033[97m"
#define CLR_YELLOW  "\033[93m"
#define CLR_GREEN   "\033[92m"
#define CLR_RED     "\033[91m"

/* small helpers */
void pauseScreen(void) {
    printf(CLR_YELLOW "\nPress Enter to continue..." CLR_RESET);
    char tmp[8]; readLine(tmp, sizeof(tmp));
}

void clearScreen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void showHeader(void) {
    clearScreen();
    printf(CLR_CYAN_BG CLR_WHITE CLR_BOLD "\n  ⚔️  SMART GYM MANAGEMENT (Swordigo)  ⚔️  \n" CLR_RESET);
}

void adminMenu(void) {
    while (1) {
        showHeader();
        printf("\n" CLR_BLUE "Admin Menu" CLR_RESET "\n");
        printf("1) Add member ➕\n2) Update member ✏️\n3) Delete member 🗑️\n4) View members 📋\n5) Record payment 💳\n6) View payments 💰\n7) Remove expired ⏳\n8) Notify delayed fees 🔔\n9) Sort users 🔀\n0) Back ↩️\n");
        printf("Choice: ");
        int c = readInt();
        if (c == INT_MIN) { printf("Invalid.\n"); pauseScreen(); continue; }
        switch (c) {
            case 1: addMember(); break;
            case 2: updateMember(); break;
            case 3: deleteMember(); break;
            case 4: viewMembers(); break;
            case 5: recordPayment(); break;
            case 6: viewPayments(); break;
            case 7: removeExpiredMembers(); break;
            case 8: notifyDelayedFees(); break;
            case 9: {
                printf("Sort by: 1-id 2-name 3-age 4-expiry\nOption: ");
                int o = readInt(); if (o==INT_MIN) printf("Invalid.\n"); else sortUsers(o);
                break;
            }
            case 0: return;
            default: printf("Invalid choice.\n");
        }
        pauseScreen();
    }
}

void userMenu(int uid) {
    while (1) {
        showHeader();
        printf("\n" CLR_GREEN "User Menu" CLR_RESET " (ID:%d)\n", uid);
        printf("1) Mark attendance 🏋️\n2) View attendance 📅\n3) Change password 🔑\n4) Weekly report 📈\n0) Logout ↩️\n");
        printf("Choice: ");
        int c = readInt();
        if (c == INT_MIN) { printf("Invalid.\n"); pauseScreen(); continue; }
        switch (c) {
            case 1: markAttendance(uid); break;
            case 2: showAttendance(uid); break;
            case 3: changePassword(uid); break;
            case 4: weeklyReport(uid); break;
            case 0: return;
            default: printf("Invalid choice.\n");
        }
        pauseScreen();
    }
}

int main(void) {
    while (1) {
        showHeader();
        printf("\n1) Admin login 🔐\n2) User login 👤\n3) Exit ❌\n");
        printf("Choice: ");
        int ch = readInt();
        if (ch == INT_MIN) { printf("Invalid.\n"); pauseScreen(); continue; }
        if (ch == 1) {
            printf("Enter admin password: ");
            char p[PASS_LEN]; readLine(p, PASS_LEN);
            if (authenticateAdmin(p)) adminMenu();
            else { printf(CLR_RED "Incorrect admin password.\n" CLR_RESET); pauseScreen(); }
        } else if (ch == 2) {
            printf("Enter User ID: ");
            int id = readInt(); if (id==INT_MIN) { printf("Invalid ID.\n"); pauseScreen(); continue; }
            printf("Enter password: ");
            char pw[PASS_LEN]; readLine(pw, PASS_LEN);
            if (authenticateUser(id, pw)) userMenu(id);
            else { printf(CLR_RED "Invalid credentials.\n" CLR_RESET); pauseScreen(); }
        } else if (ch == 3) {
            printf(CLR_YELLOW "Goodbye! 👋\n" CLR_RESET);
            break;
        } else {
            printf("Invalid choice.\n"); pauseScreen();
        }
    }
    return 0;
}
