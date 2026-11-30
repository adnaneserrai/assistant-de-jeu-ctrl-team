#ifndef INPUT_H
#define INPUT_H
#include <stdbool.h>



bool parseInt(const char *text, int *result);
int  readInt(const char *question);
bool readYesNo(const char *question);
int  readChoice(const char *question, int min, int max);



#endif
