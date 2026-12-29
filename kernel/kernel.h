#ifndef KERNEL_H
#define KERNEL_H

#include <stdint.h>

int  task_create(void (*fn)(void), uint8_t priority);   /* priority: 1 ומעלה. גבוה = חשוב יותר */
void task_sleep(uint32_t ms);
void kernel_start(void);
void kernel_tick(void);

#endif /* KERNEL_H */