#ifndef CELL_H
#define CELL_H

void get_voisin(int y, int x, int board[2][4]);
int test_from(char* start_of_word, char* matrix[], int dir, int x, int y, int w, int l, char* word, int* res);
void print_dir(int dir);

#endif