#ifndef GYM_H
#define GYM_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>

#define USER_FILE "users.dat"
#define ATTEND_FILE "attendance.dat"
#define PAYMENT_FILE "payments.dat"

#define NAME_LEN 128
#define PASS_LEN 128
#define BIO_LEN 24
#define DATE_LEN 12

typedef struct {
    int id;
    char name[NAME_LEN];
    int age;
    char membership[16];
    char expiry[DATE_LEN];      /* dd-mm-yyyy */
    char password[PASS_LEN];    /* default = full name */
    char bio[BIO_LEN];          /* biometric PIN */
} User;

typedef struct {
    int id;
    char date[DATE_LEN];        /* dd-mm-yyyy */
    float weight;
    int squats, pushups, pullups, situps;
} Attendance;

typedef struct {
    int id;
    float amount;
    char date[DATE_LEN];
    char upi[64];
} Payment;

/* utils */
char *readLine(char *buf, int size);
int readInt(void);
float readFloat(void);
char *todayDate(void);
int generateID(void);

/* admin */
int authenticateAdmin(const char *password);
void addMember(void);
void updateMember(void);
void deleteMember(void);
void viewMembers(void);
void recordPayment(void);
void viewPayments(void);

/* data */
void sortUsers(int option); /* 1=id 2=name 3=age 4=expiry */
int isExpired(const char *date);
void removeExpiredMembers(void);
void notifyDelayedFees(void);
long dateToEpoch(const char *d); /* helper */
int daysBetween(const char *d1, const char *d2);

/* user */
int authenticateUser(int id, const char *pass);
void changePassword(int id);
void markAttendance(int id);
void showAttendance(int id);
void weeklyReport(int id);

#endif
