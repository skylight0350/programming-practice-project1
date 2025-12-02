#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "schedule.h"
int end()
{
    int sure;

    printf("종료하시겠습니까? (1. 예, 2. 아니오): ");
    scanf_s("%d", &sure);

    if (sure == 1)
    {
        save_file(); // 변경된 내용 저장
        return 1;    // 종료 신호
    }
    else
    {
        return 0;    // 종료 취소 → 메뉴로 돌아감
    }
}