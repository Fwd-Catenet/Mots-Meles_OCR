#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/cell.h"
#include "../include/utils.h"




int* solver(char* word, char* filename)
{
	word = to_upper(word);
	FILE* file = fopen(filename, "r");

	char line[256];
	char* matrix[265];
	int l = 0;

	if (file == NULL)
	{
		printf("Failed to open file : %s !\n", filename);
		exit(1);
	}

	while(fgets(line, sizeof(line), file))
	{
		line[strcspn(line,"\n")] = '\0';
		matrix[l] = strdup(line);
		l++;
	}
	fclose(file);

	//qsort(matrix, l, sizeof(char *), pstrcmp); // sort the matrix STUPID IDEA :!!!!!!!

	int w = length(matrix[0]); // width of the matrix

	int x = 0;
	int y = 0;

	for (y = 0; y < l; y++)
	{
		for (x = 0; x < w; x++)
		{
			for (int dir = 1; dir <= 8; dir++)
			{
				char start[strlen(word)];
				start[0] = '\0';
				int* res = malloc(2 * sizeof(int));
				int is_found = test_from(start, matrix, dir, x, y, w, l, word, res);
				if (is_found)
				{
					res = realloc(res, 4 * sizeof(int));
					res[2] = x;
					res[3] = y;
					return res;
				}
				free(res);
			}
		}
	}
	int* res = malloc(4 * sizeof(int));
	res[0] = -1;
	res[1] = -1;
	res[2] = -1;
	res[3] = -1;

	return res;
}


int run(int argc, char* argv[])
{
	if (argc < 3)
	{
		printf("Not enough arguments !\n");
		exit(1);
	}
	
	char* filename = argv[1];
	char* word = argv[2];
	int* res = solver(word, filename);
	if (res[0] != -1)
	{
		printf("(%d,%d)(%d,%d)\n",res[2], res[3], res[0], res[1]);
	}
	else
	{
		printf("Not found\n");
	}

	free(res);
	return 0;

}


