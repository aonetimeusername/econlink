#ifndef ECONLINK_TASKS_H
#define ECONLINK_TASKS_H
#include <stdbool.h>
#include <stddef.h>
#define TASK_FIELDS 6
#define TASK_VALUE 240
typedef enum {
    T_MCQ, T_LONG, T_DEFINE, T_COMPARE, T_DISCUSS, T_POLICY,
    T_CONFLICT, T_CAUSES, T_MEASURE, T_DATA, T_CALC, T_DIAGRAM,
    T_COUNT
} task_id;
typedef struct {
    const char *title;
    int count;
    const char *fields[TASK_FIELDS];
    const char *hints[TASK_FIELDS];
    unsigned optional;
    bool numeric;
} task_info;
extern const task_info tasks[T_COUNT];
bool task_number_valid(const char *value);
bool task_prompt(task_id id, const char values[][TASK_VALUE], char *out, size_t size);
/* 1: exact offline result, 0: model task, -1: unsupported data. EconLink sends every form to the Mac. */
int task_calculate(task_id id, const char values[][TASK_VALUE], char *out, size_t size);
#endif
