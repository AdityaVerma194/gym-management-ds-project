#include "gym.h"

int authenticateUser(int id, const char *pass) {
    FILE *fp = fopen(USER_FILE, "rb");
    if (!fp) return 0;
    User u; int ok = 0;
    while (fread(&u, sizeof(User), 1, fp)) {
        if (u.id == id) { if (strcmp(u.password, pass) == 0) ok = 1; break; }
    }
    fclose(fp);
    return ok;
}

void changePassword(int id) {
    FILE *fp = fopen(USER_FILE, "rb+");
    if (!fp) { printf("No users.\n"); return; }
    User u; int found = 0;
    while (fread(&u, sizeof(User), 1, fp)) {
        if (u.id == id) {
            found = 1;
            printf("Enter new password: ");
            char np[PASS_LEN]; readLine(np, PASS_LEN);
            if (np[0] == '\0') { printf("Empty not allowed.\n"); break; }
            strncpy(u.password, np, PASS_LEN-1); u.password[PASS_LEN-1]=0;
            fseek(fp, -sizeof(User), SEEK_CUR);
            fwrite(&u, sizeof(User), 1, fp);
            printf("Password changed.\n");
            break;
        }
    }
    if (!found) printf("User not found.\n");
    fclose(fp);
}

void markAttendance(int id) {
    /* find user */
    FILE *fpu = fopen(USER_FILE, "rb");
    if (!fpu) { printf("No users.\n"); return; }
    User u; int found = 0;
    while (fread(&u, sizeof(User), 1, fpu)) { if (u.id == id) { found = 1; break; } }
    fclose(fpu);
    if (!found) { printf("User not found.\n"); return; }

    printf("Enter biometric PIN: ");
    char pin[BIO_LEN]; readLine(pin, BIO_LEN);
    if (strcmp(pin, u.bio) != 0) { printf("Biometric mismatch. Denied.\n"); return; }

    Attendance a;
    a.id = id;
    strncpy(a.date, todayDate(), DATE_LEN-1); a.date[DATE_LEN-1]=0;
    printf("Weight (kg): ");
    a.weight = readFloat();
    printf("Squats: "); a.squats = readInt();
    printf("Pushups: "); a.pushups = readInt();
    printf("Pullups: "); a.pullups = readInt();
    printf("Situps: "); a.situps = readInt();

    FILE *fp = fopen(ATTEND_FILE, "ab");
    if (!fp) { printf("Unable to save attendance.\n"); return; }
    fwrite(&a, sizeof(Attendance), 1, fp);
    fclose(fp);
    printf("✅ Attendance saved for %s on %s\n", u.name, a.date);
}

void showAttendance(int id) {
    FILE *fp = fopen(ATTEND_FILE, "rb");
    if (!fp) { printf("No attendance records.\n"); return; }
    Attendance a;
    printf("\n📅 Attendance Records\n");
    int found = 0;
    while (fread(&a, sizeof(Attendance), 1, fp)) {
        if (a.id == id) {
            printf("%s | W:%.1f | S:%d | Pu:%d | Pl:%d | Si:%d\n", a.date, a.weight, a.squats, a.pushups, a.pullups, a.situps);
            found = 1;
        }
    }
    fclose(fp);
    if (!found) printf("No attendance yet.\n");
}

/* weekly report = last 7 days from today */
void weeklyReport(int id) {
    FILE *fp = fopen(ATTEND_FILE, "rb");
    if (!fp) { printf("No attendance.\n"); return; }
    Attendance a;
    int sessions = 0;
    int totalS=0, totalP=0, totalPl=0, totalSi=0;
    float totalW = 0.0f;
    char today[DATE_LEN];
    strncpy(today, todayDate(), DATE_LEN-1); today[DATE_LEN-1]=0;

    while (fread(&a, sizeof(Attendance), 1, fp)) {
        if (a.id != id) continue;
        int diff = daysBetween(a.date, today); /* days from a.date to today */
        if (diff >= 0 && diff <= 7) {
            sessions++;
            totalS += a.squats; totalP += a.pushups; totalPl += a.pullups; totalSi += a.situps;
            totalW += a.weight;
        }
    }
    fclose(fp);

    if (sessions == 0) { printf("No sessions in last 7 days.\n"); return; }

    printf("\n📊 Weekly Summary (last 7 days)\n");
    printf("Sessions: %d\n", sessions);
    printf("Avg weight: %.2f\n", totalW / sessions);
    printf("Total squats: %d\nTotal pushups: %d\nTotal pullups: %d\nTotal situps: %d\n",
           totalS, totalP, totalPl, totalSi);
    /* emoji/status */
    if (sessions >= 3) printf("🏆 Great consistency!\n");
    else if (sessions >= 1) printf("👍 Keep going!\n");
    else printf("🔔 Try to attend regularly.\n");
}
