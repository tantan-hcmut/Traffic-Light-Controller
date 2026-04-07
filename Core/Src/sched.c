/*
 * sched.c
 * Delta-time circular linked list scheduler implementation
 */

#include "sched.h"
#include <stdlib.h>

static volatile uint32_t g_ticks10ms = 0;

static inline void SCH_EnterCritical(void){ __disable_irq(); }
static inline void SCH_ExitCritical(void){ __enable_irq();  }

static Container *container = NULL;

static S_Task* addNode(void (*pFunction)(void), uint32_t delay, uint32_t period, uint32_t id) {
    S_Task* newNode = (S_Task*)malloc(sizeof(S_Task));
    if (!newNode) return NULL;

    newNode->Delay  = delay;
    newNode->Period = period;
    newNode->pTask  = pFunction;
    newNode->next   = NULL;
    newNode->TaskID = id;

    return newNode;
}

static void SCH_Delete_All_Tasks(void) {
    if (!container || !container->tail) return;
    SCH_EnterCritical();

    S_Task *head = container->tail->next;
    S_Task *curr = head;
    container->tail->next = NULL; // Break circle

    while (curr) {
        S_Task *next = curr->next;
        free(curr);
        curr = next;
    }

    container->tail = NULL;
    container->numTask = 0;
    SCH_ExitCritical();
}

void SCH_Init(void) {
    if (container == NULL) {
        container = (Container*)malloc(sizeof(Container));
        if (!container) return;
    } else {
        SCH_Delete_All_Tasks();
    }

    container->tail       = NULL;
    container->numTask    = 0;
    container->emptySlot  = 0;
    container->nextTaskID = 1;
    g_ticks10ms = 0;
}

uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD) {
    if (!pFunction || !container) return SCH_NO_TASK_ID;
    if (container->numTask >= SCH_MAX_TASKS) return SCH_NO_TASK_ID;

    uint32_t id = container->nextTaskID++;
    if (container->nextTaskID == 0) container->nextTaskID = 1;

    S_Task *newNode = addNode(pFunction, DELAY, PERIOD, id);
    if (!newNode) return SCH_NO_TASK_ID;

    SCH_EnterCritical();

    if (container->tail == NULL) {
        container->tail = newNode;
        newNode->next = newNode;
        container->numTask++;
        SCH_ExitCritical();
        return id;
    }

    S_Task *temp = container->tail->next; // head
    S_Task *prev = container->tail;
    uint32_t total = 0;

    for (uint8_t i = 0; i < container->numTask; i++) {
        total += temp->Delay;
        if (total > DELAY) {
            newNode->Delay = DELAY - (total - temp->Delay);
            temp->Delay   -= newNode->Delay;
            newNode->next  = temp;
            prev->next     = newNode;
            container->numTask++;
            SCH_ExitCritical();
            return id;
        }
        prev = temp;
        temp = temp->next;
    }

    newNode->Delay = DELAY - total;
    newNode->next  = container->tail->next;
    container->tail->next = newNode;
    container->tail = newNode;
    container->numTask++;

    SCH_ExitCritical();
    return id;
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (!container || !container->tail || taskID == SCH_NO_TASK_ID) return 0;
    SCH_EnterCritical();

    S_Task *curr = container->tail->next;
    S_Task *prev = container->tail;

    for (uint8_t i = 0; i < container->numTask; i++) {
        if (curr->TaskID == taskID) {
            if (curr->next) curr->next->Delay += curr->Delay;

            if (container->numTask == 1) {
                container->tail = NULL;
            } else {
                prev->next = curr->next;
                if (curr == container->tail) container->tail = prev;
            }
            free(curr);
            container->numTask--;
            SCH_ExitCritical();
            return 1;
        }
        prev = curr;
        curr = curr->next;
    }
    SCH_ExitCritical();
    return 0;
}

void SCH_Update(void) {
    if (container && container->tail) {
        g_ticks10ms++;
        if (container->tail->next->Delay > 0) {
            container->tail->next->Delay--;
        }
    }
}

void SCH_Dispatch_Tasks(void) {
    if (!container || !container->tail) return;

    while (container->tail && (container->tail->next->Delay == 0)) {
        S_Task *head = container->tail->next;
        void (*func)(void) = head->pTask;
        uint32_t period    = head->Period;
        uint32_t id        = head->TaskID;

        SCH_Delete_Task(id);
        if (func) func();
        if (period > 0) SCH_Add_Task(func, period, period);
    }
    SCH_Go_To_Sleep();
}

void SCH_Go_To_Sleep(void) {
    HAL_PWR_EnterSLEEPMode(PWR_MAINREGULATOR_ON, PWR_SLEEPENTRY_WFI);
}

uint32_t SCH_Get_Time(void) {
    return g_ticks10ms;
}
