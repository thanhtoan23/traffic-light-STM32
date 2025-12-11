/*
 * scheduler.c
 *
 * Created on: 18 thg 11, 2025
 * Author: PC LEGION
 */

#include "scheduler.h"
#include "main.h"
#include <stdio.h>

sTasks  SCH_tasks_G[SCH_MAX_TASKS];
uint8_t current_index_task = 0;

static void SCH_Delete_Task_at_Index(uint8_t index) {
    if (index >= current_index_task) return;

    if (index < current_index_task - 1) {
        SCH_tasks_G[index + 1].Delay += SCH_tasks_G[index].Delay;
    }

    for (int i = index; i < current_index_task - 1; i++) {
        SCH_tasks_G[i] = SCH_tasks_G[i + 1];
    }

    SCH_tasks_G[current_index_task - 1].pTask  = NULL;
    SCH_tasks_G[current_index_task - 1].Delay  = 0;
    SCH_tasks_G[current_index_task - 1].Period = 0;
    SCH_tasks_G[current_index_task - 1].RunMe  = 0;
    SCH_tasks_G[current_index_task - 1].TaskID = 0;

    current_index_task--;
}

void SCH_Init(void){
    current_index_task = 0;
    for (int i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_tasks_G[i].pTask  = NULL;
        SCH_tasks_G[i].Delay  = 0;
        SCH_tasks_G[i].Period = 0;
        SCH_tasks_G[i].RunMe  = 0;
        SCH_tasks_G[i].TaskID = 0;
    }
}

void SCH_Add_Task ( void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD ){
    if (current_index_task >= SCH_MAX_TASKS) {
        return;
    }

    uint32_t Time_to_Run = DELAY;
    int i = 0;

    while ((i < current_index_task) && (Time_to_Run >= SCH_tasks_G[i].Delay)) {
        Time_to_Run -= SCH_tasks_G[i].Delay;
        i++;
    }

    for (int j = current_index_task; j > i; j--) {
        SCH_tasks_G[j] = SCH_tasks_G[j - 1];
    }

    SCH_tasks_G[i].pTask  = pFunction;
    SCH_tasks_G[i].Delay  = Time_to_Run;
    SCH_tasks_G[i].Period = PERIOD;
    SCH_tasks_G[i].RunMe  = 0;
    SCH_tasks_G[i].TaskID = current_index_task;

    if (i < current_index_task) {
        SCH_tasks_G[i + 1].Delay -= Time_to_Run;
    }

    current_index_task++;
}

void SCH_Update(void)
{
    if (current_index_task > 0 && SCH_tasks_G[0].Delay > 0){
        SCH_tasks_G[0].Delay--;
    }
}

void SCH_Dispatch_Tasks(void){
    while (current_index_task > 0 && SCH_tasks_G[0].Delay == 0) {
        SCH_tasks_G[0].RunMe += 1;

        if (SCH_tasks_G[0].RunMe > 0){
            SCH_tasks_G[0].RunMe--;
            (*SCH_tasks_G[0].pTask)();
        }

        if (SCH_tasks_G[0].Period > 0) {
            void (*temp_pTask)()  = SCH_tasks_G[0].pTask;
            uint32_t temp_Period  = SCH_tasks_G[0].Period;
            uint32_t temp_TaskID  = SCH_tasks_G[0].TaskID;

            SCH_Delete_Task_at_Index(0);

            (void)temp_TaskID;

            SCH_Add_Task(temp_pTask, temp_Period, temp_Period);
        } else {

            SCH_Delete_Task_at_Index(0);
        }
    }
}

void SCH_Delete_Task(uint32_t ID) {
    for (int i = 0; i < current_index_task; i++) {
        if (SCH_tasks_G[i].TaskID == ID) {
            SCH_Delete_Task_at_Index(i);
            return;
        }
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    SCH_Update();
}
