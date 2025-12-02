#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include "schedule.h"

void show_done()
{
    char start[DATE_LEN], end[DATE_LEN];
    char buf[DATE_LEN];

    // 조회 시작 날짜 입력
    while (1)
    {
        printf("조회 시작 날짜(YYYY-MM-DD): ");
        fflush(stdout); //출력 버퍼를 비워 프롬프트가 즉시 표시되도록 수정

        if (!fgets(buf, sizeof(buf), stdin)) continue;

        buf[strcspn(buf, "\n")] = '\0';

        if (strlen(buf) == 0)
        {
            // 버퍼를 비우는 flush_input_buffer() 역할을 대신함.
            // 엔터 하나만 들어온 경우, 오류 메시지 없이 재입력 요청
            continue;
        }

        //빈 입력 또는 길이 10자가 아닌 경우 체크 (매우 엄격한 형식 검증)
        if (strlen(buf) != 10 || buf[4] != '-' || buf[7] != '-')
        {
            //오류 메시지는 한 번만 출력
            printf("형식이 잘못되었습니다. 다시 입력해주세요.\n");
            fflush(stdout); //오류 메시지 출력 후 버퍼 비우기
            continue;
        }

        //유효한 형식일 경우
        strcpy(start, buf);
        clear_input_buffer();
        break;
    }

    //조회 종료 날짜 입력
    while (1)
    {
        printf("조회 종료 날짜(YYYY-MM-DD): ");
        fflush(stdout); //출력 버퍼를 비워 프롬프트가 즉시 표시되도록 수정

        if (!fgets(buf, sizeof(buf), stdin)) continue;

        buf[strcspn(buf, "\n")] = '\0';

        //빈 입력 또는 길이 10자가 아닌 경우 체크
        if (strlen(buf) != 10 || buf[4] != '-' || buf[7] != '-')
        {
            //오류 메시지는 한 번만 출력
            printf("형식이 잘못되었습니다. 다시 입력해주세요.\n");
            fflush(stdout); //오류 메시지 출력 후 버퍼 비우기
            continue;
        }

        //유효한 형식일 경우
        strcpy(end, buf);
        break;
    }

    printf("\n===== 지난 일정 (%s ~ %s) =====\n", start, end);

    //정렬
    for (int i = 0; i < done_count - 1; i++)
    {
        for (int j = i + 1; j < done_count; j++)
        {
            if (compare_date(done[i].date, done[j].date) > 0)
            {
                Schedule tmp = done[i];
                done[i] = done[j];
                done[j] = tmp;
            }
        }
    }

    int found = 0;
    for (int i = 0; i < done_count; i++)
    {
        if (compare_date(done[i].date, start) >= 0 && compare_date(done[i].date, end) <= 0)
        {
            printf("[%s] %s (%s) - %s\n",
                done[i].date, done[i].name,
                done[i].time, done[i].memo);
            found = 1;
        }
    }

    if (!found)
    {
        printf("해당 기간에 일정 없음.\n");
    }
}