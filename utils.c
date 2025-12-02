#define _CRT_SECURE_NO_WARNINGS
#include "schedule.h"

Schedule todo[MAX];
Schedule done[MAX];
int todo_count = 0;
int done_count = 0;

void clear_input_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int menu_choice(const char* prompt)
{
    char buf[32];
    printf("%s", prompt);
    if (!fgets(buf, sizeof(buf), stdin))
    {
        return -1;
    }
    return atoi(buf);
}

void get_today_str(char* buf, size_t bufsz)
{
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    snprintf(buf, bufsz, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

int compare_date(const char* d1, const char* d2)
{
    return strcmp(d1, d2);
}

void save_file(void)
{
    FILE* fp = fopen(FILENAME, "w");
    if (!fp)
    {
        printf("[경고] 파일 저장 실패\n");
        return;
    }

    fprintf(fp, "%d\n", todo_count);
    for (int i = 0; i < todo_count; i++)
    {
        fprintf(fp, "%s|%s|%s|%s\n",
            todo[i].name, todo[i].date,
            todo[i].time, todo[i].memo);
    }

    fprintf(fp, "%d\n", done_count);
    for (int i = 0; i < done_count; i++)
    {
        fprintf(fp, "%s|%s|%s|%s\n",
            done[i].name, done[i].date,
            done[i].time, done[i].memo);
    }

    fclose(fp);
    printf("[저장 완료]\n");
}

void load_file(void)
{
    FILE* fp = fopen(FILENAME, "r");
    if (!fp)
    {
        return;
    }

    char line[512];
    int n;

    if (fgets(line, sizeof(line), fp))
    {
        n = atoi(line);
        todo_count = 0;

        for (int i = 0; i < n; i++)
        {
            if (!fgets(line, sizeof(line), fp))
            {
                break;
            }

            char* p1 = strchr(line, '|');
            char* p2 = p1 ? strchr(p1 + 1, '|') : NULL;
            char* p3 = p2 ? strchr(p2 + 1, '|') : NULL;

            if (!p1 || !p2 || !p3)
            {
                continue;
            }

            *p1 = '\0'; *p2 = '\0'; *p3 = '\0';

            strncpy(todo[todo_count].name, line, NAME_LEN);
            strncpy(todo[todo_count].date, p1 + 1, DATE_LEN);
            strncpy(todo[todo_count].time, p2 + 1, TIME_LEN);

            char* memo = p3 + 1;
            memo[strcspn(memo, "\n")] = '\0';
            strncpy(todo[todo_count].memo, memo, MEMO_LEN);

            todo_count++;
        }
    }

    if (fgets(line, sizeof(line), fp))
    {
        n = atoi(line);
        done_count = 0;

        for (int i = 0; i < n; i++)
        {
            if (!fgets(line, sizeof(line), fp))
            {
                break;
            }

            char* p1 = strchr(line, '|');
            char* p2 = p1 ? strchr(p1 + 1, '|') : NULL;
            char* p3 = p2 ? strchr(p2 + 1, '|') : NULL;

            if (!p1 || !p2 || !p3)
            {
                continue;
            }

            *p1 = '\0'; *p2 = '\0'; *p3 = '\0';

            strncpy(done[done_count].name, line, NAME_LEN);
            strncpy(done[done_count].date, p1 + 1, DATE_LEN);
            strncpy(done[done_count].time, p2 + 1, TIME_LEN);

            char* memo = p3 + 1;
            memo[strcspn(memo, "\n")] = '\0';
            strncpy(done[done_count].memo, memo, MEMO_LEN);

            done_count++;
        }
    }

    fclose(fp);

    move_old_schedules();
}

void move_old_schedules(void)
{
    char today[DATE_LEN];
    get_today_str(today, sizeof(today));

    int i = 0;
    while (i < todo_count)
    {
        if (compare_date(todo[i].date, today) < 0)
        {
            done[done_count++] = todo[i];

            for (int j = i; j < todo_count - 1; j++)
            {
                todo[j] = todo[j + 1];
            }

            todo_count--;
        }
        else
        {
            i++;
        }
    }
}