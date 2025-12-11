/*
 * scheduler.h
 *
 * Created on: 18 thg 11, 2025
 * Author: PC LEGION
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>

typedef uint8_t uint8_t;

typedef struct {
    void     (*pTask)(void);
    uint32_t Delay;
    uint32_t Period;
    uint8_t  RunMe;
    uint32_t TaskID;
} sTasks;

#define SCH_MAX_TASKS 40

extern sTasks SCH_tasks_G[SCH_MAX_TASKS];

/* API */
void SCH_Init(void);

void SCH_Add_Task ( void (*pFunction)(),
                    uint32_t DELAY,
                    uint32_t PERIOD);

void SCH_Update(void);
void SCH_Dispatch_Tasks(void);
void SCH_Delete_Task(uint32_t ID);

#endif /* INC_SCHEDULER_H_ */
