#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "schedule.h"

int main(void)
{
    int i_menu;
    int exit_flag = 0;   // 종료 여부

    //프로그램 실행 시 기존 일정 로드
    load_file();
    move_old_schedules(); //오늘 이전 일정 자동으로 done 이동

    while (!exit_flag)    //종료하지 않는 동안 반복
    {
        printf("\n=============================\n");
        printf(" 1. 향후 일정 보기\n");
        printf(" 2. 지난 일정 보기\n");
        printf(" 3. 프로그램 종료\n");
        printf("=============================\n");
        printf(" 메뉴 선택: ");
        if (scanf_s("%d", &i_menu, sizeof(i_menu)) != 1) {
            printf("입력 오류가 발생했습니다.\n");
            clear_input_buffer(); // 잘못된 문자 입력 시도 버퍼 비우기
            continue;
        }

        //scanf_s 후 남은 엔터를 제거
        clear_input_buffer();

        switch (i_menu)
        {
        case 1:
            show_todo();
            break;

        case 2:
            show_done();
            break;

        case 3:
            // end()의 return값으로 종료 여부 판단
            if (end() == 1)
            {
                exit_flag = 1;   // 루프 종료 → 프로그램 종료
            }
            break;

        default:
            printf("잘못된 입력입니다.\n");
        }
    }

    return 0;

}