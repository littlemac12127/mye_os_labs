#include "revert_string.h"

void RevertString(char *str)
{
	unsigned length = 0;
	while (str[length] != '\0') ++length;
	
	for (int i = 0; i < length / 2; ++i) {
		char temp = str[i];
		str[i] = str[length-1-i];
		str[length-1-i] = temp;
	}
}

