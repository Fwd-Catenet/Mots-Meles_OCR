#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

int length(char* input)
{
	char* x = input;
	int l = 0;
	while (*x != '\0')
	{
		l++;
		x++;
	}
	return l;
}

int pstrcmp(const void *a, const void *b) {
	return strcmp(*(const char **)a, *(const char **)b);
}

/*int is_same(char* a, char* b) {
	printf("comparing %s and %s\n", a, b);
	return strcmp(a, b) == 0;
}
*/
int is_same(char* a, char* b)
{
	char* ta = a;
	char* tb = b;
	while (*tb != '\0' && *ta != '\0')
	{
		if (*ta != *tb)
		{
			return 0;
		}
		ta++;
		tb++;
	}
	return *ta == '\0' && *tb == '\0';
}

void print_dir(int dir)
{
	switch(dir)
	{
	case 1:
		printf("dir => N\n");
		break;
	case 2:
		printf("dir => NE\n");
		break;
	case 3:
		printf("dir => E\n");
		break;
	case 4:
		printf("dir => SE\n");
		break;
	case 5:
		printf("dir => S\n");
		break;
	case 6:
		printf("dir => SW\n");
		break;
	case 7:
		printf("dir => W\n");
		break;
	case 8:
		printf("dir => NW\n");
		break;
	default:
		printf("UNKNOWN dir = %d\n", dir);
		break;
	}
}


char* to_upper(char* input)
{
	if (input == NULL)
	{
		return input;
	}

	char* p = input;
	while (*p != '\0') {
		*p = toupper(*p);
		p++;
	}

	return input;
}