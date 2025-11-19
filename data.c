#include "gym.h"

/* ---------- basic IO helpers ---------- */
char *readLine(char *buf, int size) {
    if (!fgets(buf, size, stdin)) return NULL;
    size_t L = strlen(buf);
    if (L > 0 && buf[L-1] == '\n') buf[L-1] = '\0';
    return buf;
}

int readInt(void) {
    char buf[64];
    if (!readLine(buf, sizeof(buf))) return INT_MIN;
    char *end;
    long v = strtol(buf, &end, 10);
    if (end == buf) return INT_MIN;
    return (int)v;
}

float readFloat(void) {
    char buf[64];
    if (!readLine(buf, sizeof(buf))) return 0.0f;
    return strtof(buf, NULL);
}

/* ---------- date helpers ---------- */
char *todayDate(void) {
    static char d[DATE_LEN];
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(d, "%02d-%02d-%04d", tm.tm_mday, tm.tm_mon+1, tm.tm_year+1900);
    return d;
}

/* parse dd-mm-yyyy to time_t epoch (at midday to avoid DST issues) */
long dateToEpoch(const char *d) {
    int dd=0, mm=0, yy=0;
    if (!d || sscanf(d, "%d-%d-%d", &dd, &mm, &yy) != 3) return 0;
    struct tm tm = {0};
    tm.tm_mday = dd;
    tm.tm_mon = mm - 1;
    tm.tm_year = yy - 1900;
    tm.tm_hour = 12;
    return (long)mktime(&tm);
}

/* days difference | d2 - d1 */
int daysBetween(const char *d1, const char *d2) {
    long e1 = dateToEpoch(d1);
    long e2 = dateToEpoch(d2);
    if (e1==0 || e2==0) return INT_MAX;
    return (int)((e2 - e1) / (24L*3600L));
}

/* ---------- ID generator ---------- */
int generateID(void) {
    FILE *fp = fopen(USER_FILE, "rb");
    if (!fp) return 1001;
    User u;
    int max = 1000;
    while (fread(&u, sizeof(User), 1, fp)) {
        if (u.id > max) max = u.id;
    }
    fclose(fp);
    return max + 1;
}

/* ---------- sorting ---------- */
static int cmpID(const void *a, const void *b) {
    const User *x = a, *y = b; return x->id - y->id;
}
static int cmpName(const void *a, const void *b) {
    const User *x = a, *y = b; return strcasecmp(x->name, y->name);
}
static int cmpAge(const void *a, const void *b) {
    const User *x = a, *y = b; return x->age - y->age;
}
static int cmpExpiry(const void *a, const void *b) {
    const User *x = a, *y = b;
    long ex = dateToEpoch(x->expiry);
    long ey = dateToEpoch(y->expiry);
    if (ex < ey) return -1;
    if (ex > ey) return 1;
    return 0;
}

void sortUsers(int option) {
    FILE *fp = fopen(USER_FILE, "rb");
    if (!fp) { printf("No users file found.\n"); return; }
    User *arr = NULL; size_t cap = 0, n = 0;
    User tmp;
    while (fread(&tmp, sizeof(User), 1, fp)) {
        if (n >= cap) { cap = cap ? cap*2 : 16; arr = realloc(arr, cap * sizeof(User)); }
        arr[n++] = tmp;
    }
    fclose(fp);
    if (n == 0) { free(arr); printf("No users to sort.\n"); return; }

    if (option == 1) qsort(arr, n, sizeof(User), cmpID);
    else if (option == 2) qsort(arr, n, sizeof(User), cmpName);
    else if (option == 3) qsort(arr, n, sizeof(User), cmpAge);
    else if (option == 4) qsort(arr, n, sizeof(User), cmpExpiry);
    else { printf("Unknown sort option.\n"); free(arr); return; }

    fp = fopen(USER_FILE, "wb");
    if (!fp) { free(arr); printf("Unable to save sorted list.\n"); return; }
    fwrite(arr, sizeof(User), n, fp);
    fclose(fp);
    free(arr);
    printf("Users sorted.\n");
}

/* ---------- expiry / notifications ---------- */
int isExpired(const char *date) {
    return dateToEpoch(date) < dateToEpoch(todayDate());
}

void removeExpiredMembers(void) {
    FILE *fp = fopen(USER_FILE, "rb");
    if (!fp) { printf("No users.\n"); return; }
    FILE *tmp = fopen("temp.dat", "wb");
    if (!tmp) { fclose(fp); printf("Unable to create temp file.\n"); return; }
    User u; int removed = 0;
    while (fread(&u, sizeof(User), 1, fp)) {
        if (!isExpired(u.expiry)) fwrite(&u, sizeof(User), 1, tmp);
        else removed = 1;
    }
    fclose(fp); fclose(tmp);
    remove(USER_FILE); rename("temp.dat", USER_FILE);
    if (removed) printf("Expired members removed.\n"); else printf("No expired members.\n");
}

void notifyDelayedFees(void) {
    FILE *fp = fopen(USER_FILE, "rb");
    if (!fp) { printf("No users.\n"); return; }
    User u; int found = 0;
    printf("\n⚠️  Members with expired membership:\n");
    while (fread(&u, sizeof(User), 1, fp)) {
        if (isExpired(u.expiry)) {
            printf("ID:%d | %s | Expiry:%s\n", u.id, u.name, u.expiry);
            found = 1;
        }
    }
    fclose(fp);
    if (!found) printf("All fees are up-to-date.\n");
}
