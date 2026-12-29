#ifndef KERNEL_H
#define KERNEL_H

int  task_create(void (*fn)(void));
void kernel_start(void);
void kernel_tick(void);

#endif /* KERNEL_H */