#ifndef ECONLINK_ANSWERS_H
#define ECONLINK_ANSWERS_H
#include "phrases.h"
/* label = question, text = answer, keywords = search words */
extern const phrase_t answers[];
extern const int answer_count;
int answer_search(const char *query,int *matches,int capacity);
#endif
