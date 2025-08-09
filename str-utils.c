#include "utils.h"

void computeNext(char *pattern, unsigned int subLen, char *next)
{
	unsigned int j = 0;
	next[0] = 0;
	for (unsigned int i = 1; i < subLen; i++){
		while(j > 0 && pattern[i] != pattern[j]){ j = next[j - 1]; }
		if(pattern[i] == pattern[j]){ j++; }
		next[i] = j;
	}
}

/* use KMP method */
unsigned int onSearchStream(char *buf, unsigned int bufLen, char *pattern, unsigned int subLen, unsigned int *steps, char *next){
	if ( buf == NULL || pattern == NULL || next == NULL ){ return 0; }
	unsigned int i = 0 , len = 0;
	while(i < bufLen){
		while (*steps > 0 && *steps < subLen && buf[i] != pattern[*steps]){
			*steps = next[*steps - 1];
		}
		if (buf[i] == pattern[*steps]){
			(*steps)++;
			if (*steps == subLen){
				i++;
				break;
			}
		}
		else{*steps = 0;}
		i++;
	}
	len = i;
	return len;
}

/* if buf is the only one and use bufLen to limte check*/
unsigned int onSearchOne(char *buf, unsigned int bufLen, char *pattern, unsigned int subLen){
	if ( buf == NULL || pattern == NULL || bufLen < subLen ){ return 0; }
	unsigned int i = 0, exist = 0, steps = 0;
	char *next = NULL;
	next = (char *)malloc(subLen);
	if (next == NULL){
		return 0;
	}
	computeNext(pattern,subLen,next);
	onSearchStream(buf, bufLen, pattern, subLen, &steps, next);
	if (next != NULL){
		free(next);
		next = NULL;
	}
	if (steps == subLen){ exist = 1; }
	return exist;
}

