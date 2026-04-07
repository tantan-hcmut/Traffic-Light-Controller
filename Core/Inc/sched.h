///*
// * sched.h
// * Task scheduler for cooperative multitasking
// */
//
//#ifndef INC_SCHED_H_
//#define INC_SCHED_H_
//
//#include <stdint.h>
//
//// Maximum number of tasks
//#define SCH_MAX_TASKS 10
//
//// Task structure
//typedef struct {
//    void (*pTask)(void);  // Pointer to the task function
//    uint32_t Delay;       // Delay (ticks) until the task will run
//    uint32_t Period;      // Period (ticks) between repeated runs
//    uint8_t RunMe;        // Flag indicating task is ready to run
//    uint32_t TaskID;      // Task identifier
//} sTask;
//
//// Function prototypes
//void SCH_Init(void);
//uint32_t SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD);
//void SCH_Update(void);
//void SCH_Dispatch_Tasks(void);
//uint8_t SCH_Delete_Task(uint32_t taskID);
//
//#endif /* INC_SCHED_H_ */


/*
 * sched.h
 *
 * Scheduler (delta-list / circular linked list) - same style as scheduler.h
 */

#ifndef INC_SCHED_H_
#define INC_SCHED_H_

#include "main.h"
#include <stdint.h>
#include <stdlib.h>

#define SCH_MAX_TASKS   10
#define SCH_NO_TASK_ID  0

typedef struct S_Task {
    uint32_t Delay;               /* delta ticks to next task */
    uint32_t Period;              /* 0: one-shot, >0: periodic */
    void (*pTask)(void);
    struct S_Task *next;          /* circular list */
    uint32_t TaskID;
} S_Task;

typedef struct Container {
    uint8_t emptySlot;            /* kept for compatibility/debug */
    uint8_t numTask;
    S_Task *tail;                 /* tail->next is head */
    uint32_t nextTaskID;
} Container;

void     SCH_Init(void);
uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t  SCH_Delete_Task(uint32_t taskID);
void     SCH_Update(void);
void     SCH_Dispatch_Tasks(void);
void     SCH_Go_To_Sleep(void);
uint32_t SCH_Get_Time(void);

#endif /* INC_SCHED_H_ */
