# Who does it work ?


```
start_of_word = ""
for each cell of the matrix grid 
{
   start_of_word += cell's letter
   if (a word in the list starts with start_of_word)
   {
        for each direction // N, NE, E, SE, S, SW, W, W
        {
            recurce( start_of_word, next_cell)
        }
    }
}

```
