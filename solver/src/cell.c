#include <stdio.h>
#include <stdlib.h>
#include "../include/utils.h"

void get_voisins(int y, int x, int board[8][2]) {
	board[0][1] = x;
	board[0][0] = y - 1;

	board[1][1] = x + 1;
	board[1][0] = y - 1;

	board[2][1] = x + 1;
	board[2][0] = y;

	board[3][1] = x + 1;
	board[3][0] = y + 1;

	board[4][1] = x;
	board[4][0] = y + 1;

	board[5][1] = x - 1;
	board[5][0] = y + 1;

	board[6][1] = x - 1;
	board[6][0] = y;

	board[7][1] = x - 1;
	board[7][0] = y - 1;

}


/*
TEST FROM : 
dir : 
{
	N : 1
	NE : 2
	E : 3
	SE : 4
	S : 5
	SW : 6
	W : 7
	NW : 8
}
*/
int test_from(char* start_of_word, char* matrix[], int dir, int x, int y, int w, int l, char* word, int* res)
{
	if (x < 0 || x >= w || y < 0 || y >= l)
	{
		res[0] = -1;
		res[1] = -1;
		return 0;
	}

	char* tmp_start = start_of_word;
	while (*tmp_start != '\0')
	{
		tmp_start++;
	}
	*tmp_start = matrix[y][x];
	tmp_start++;
	*tmp_start = '\0';

	if (is_same(start_of_word, word))
	{
		res[0] = x;
		res[1] = y;
		return 1;
	}
	else
	{
		int voisins[8][2];
		get_voisins(y, x, voisins);

		int next_y = voisins[dir - 1][0];
		int next_x = voisins[dir - 1][1];
		if (length(start_of_word) < length(word))
		{
			return test_from(start_of_word, matrix, dir, next_x, next_y, w, l, word, res );			
		}
		else
		{
			return 0;
		}
	}
}