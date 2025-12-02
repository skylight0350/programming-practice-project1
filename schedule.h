#ifndef SCHEDULE_H
#define SCHEDULE_H

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define MAX 200
#define NAME_LEN 64
#define DATE_LEN 11
#define TIME_LEN 6
#define MEMO_LEN 256
#define FILENAME "schedule.txt"

typedef struct {
    char name[NAME_LEN];
    char date[DATE_LEN];
    char time[TIME_LEN];
    char memo[MEMO_LEN];
} Schedule;

extern Schedule todo[];
extern Schedule done[];
extern int todo_count;
extern int done_count;

void show_todo(void);
void todo_add(void);
void todo_edit(void);
void todo_delete(void);
void show_done(void);
int end(void);

void save_file(void);
void load_file(void);
void move_old_schedules(void);

int compare_date(const char* d1, const char* d2);
void get_today_str(char* buf, size_t bufsz);
void clear_input_buffer(void);
int menu_choice(const char* prompt);

#endif
