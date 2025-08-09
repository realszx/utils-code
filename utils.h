#include<stdio.h>
#include<stdlib.h>
#include<string.h>

void computeNext(char *pattern, unsigned int subLen, char *next);
unsigned int onSearchStream(char *buf, unsigned int bufLen, char *pattern, unsigned int subLen, unsigned int *steps, char *next);
unsigned int onSearchOne(char *buf, unsigned int bufLen, char *pattern, unsigned int subLen);

