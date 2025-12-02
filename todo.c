#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include "schedule.h"

void show_todo()
{
    while (1)
    {
        printf("\n===== 앞으로의 일정 =====\n");

        if (todo_count == 0)
        {
            printf("저장된 일정 없음.\n");
            printf("1) 뒤로  2) 추가\n");

            int c;
            if (scanf("%d", &c) != 1) {
                printf("잘못된 입력입니다. 숫자만 입력해주세요.\n");
                while (getchar() != '\n'); //입력 버퍼 비우기
                continue;
            }
            while (getchar() != '\n'); //입력 버퍼 비우기

            switch (c)
            {
            case 1:
                return;
            case 2:
                todo_add();
                break;
            default:
                printf("잘못된 입력\n");
                break;
            }
            continue;
        }

        //정렬
        for (int i = 0; i < todo_count - 1; i++)
        {
            for (int j = i + 1; j < todo_count; j++)
            {
                int cmp = compare_date(todo[i].date, todo[j].date);
                if (cmp > 0 || (cmp == 0 && strcmp(todo[i].time, todo[j].time) > 0))
                {
                    Schedule tmp = todo[i];
                    todo[i] = todo[j];
                    todo[j] = tmp;
                }
            }
        }

        printf("번호 | 날짜 | 시간 | 제목\n");
        printf("--------------------------\n");
        for (int i = 0; i < todo_count; i++)
        {
            printf("%2d | %s | %5s | %s\n",
                i + 1, todo[i].date, todo[i].time, todo[i].name);
        }

        printf("1) 뒤로  2) 추가  3) 수정  4) 삭제\n");

        int c;
        if (scanf("%d", &c) != 1) {
            printf("잘못된 입력입니다. 숫자만 입력해주세요.\n");
            while (getchar() != '\n'); //입력 버퍼 비우기
            continue;
        }
        while (getchar() != '\n'); //입력 버퍼 비우기

        switch (c)
        {
        case 1:
            return;
        case 2:
            todo_add();
            break;
        case 3:
            todo_edit();
            break;
        case 4:
            todo_delete();
            break;
        default:
            printf("잘못된 입력.\n");
            break;
        }
    }
}

void todo_add()
{
    if (todo_count >= MAX)
    {
        printf("일정을 더 추가할 수 없습니다.\n");
        return;
    }

    Schedule s;
    char buf[256];

    // 일정 이름 입력
    while (1)
    {
        printf("일정 이름(필수): ");
        fgets(buf, sizeof(buf), stdin);
        buf[strcspn(buf, "\n")] = '\0';
        if (strlen(buf)) break;
        printf("필수 입력입니다.\n");
    }
    strcpy(s.name, buf);

    // 날짜 입력
    while (1)
    {
        printf("날짜(YYYY-MM-DD): ");
        fgets(buf, sizeof(buf), stdin);
        buf[strcspn(buf, "\n")] = '\0';
        if (strlen(buf) == 10 && buf[4] == '-' && buf[7] == '-') break;
        printf("형식이 잘못되었습니다.\n");
    }
    strcpy(s.date, buf);

    // 시간 입력 여부
    int yn;
    while (1)
    {
        printf("시간 입력? 1)예 2)아니오: ");
        fgets(buf, sizeof(buf), stdin);
        yn = atoi(buf);

        switch (yn)
        {
        case 1:
            printf("시간(HH:MM): ");
            fgets(s.time, TIME_LEN, stdin);
            s.time[strcspn(s.time, "\n")] = '\0';
            break;
        case 2:
            strcpy(s.time, "-");
            strcpy(s.memo, "-");
            break;
        default:
            printf("잘못된 입력입니다. 다시 선택해주세요.\n");
            continue; // 1,2 외에는 다시 입력
        }
        break; // 올바른 입력이 들어오면 반복 종료
    }

    todo[todo_count++] = s;
    move_old_schedules();
    printf("[추가 완료]\n");
}

void todo_edit()
{
    if (todo_count == 0)
    {
        printf("수정할 일정이 없습니다.\n");
        return;
    }

    int idx;
    while (1)
    {
        printf("수정할 일정 번호(1~%d): ", todo_count);
        if (scanf("%d", &idx) != 1) {
            printf("잘못된 입력입니다. 숫자만 입력해주세요.\n");
            while (getchar() != '\n'); // 입력 버퍼 비우기
            continue;
        }
        while (getchar() != '\n');

        if (idx < 1 || idx > todo_count) {
            printf("잘못된 번호입니다.\n");
            continue;
        }
        break;
    }

    Schedule* s = &todo[idx - 1];
    char buf[256];

    printf("새 이름: ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    if (strlen(buf)) strcpy(s->name, buf);

    printf("새 날짜: ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    if (strlen(buf)) strcpy(s->date, buf);

    printf("새 시간: ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    if (strlen(buf)) strcpy(s->time, buf);

    move_old_schedules();
    printf("[수정 완료]\n");
}

void todo_delete()
{
    if (todo_count == 0)
    {
        printf("삭제할 일정이 없습니다.\n");
        return;
    }

    int idx;
    while (1)
    {
        printf("삭제할 일정 번호(1~%d): ", todo_count);
        if (scanf("%d", &idx) != 1) {
            printf("잘못된 입력입니다. 숫자만 입력해주세요.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        if (idx < 1 || idx > todo_count) {
            printf("잘못된 번호입니다.\n");
            continue;
        }
        break;
    }

    int confirm;
    while (1)
    {
        printf("정말 삭제? 1)예 2)아니오: ");
        if (scanf("%d", &confirm) != 1) {
            printf("잘못된 입력입니다. 숫자만 입력해주세요.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (confirm)
        {
        case 1:
            for (int i = idx - 1; i < todo_count - 1; i++)
                todo[i] = todo[i + 1];
            todo_count--;
            printf("[삭제 완료]\n");
            return;
        case 2:
            return;
        default:
            printf("잘못된 선택입니다. 다시 선택해주세요.\n");
        }
    }
}