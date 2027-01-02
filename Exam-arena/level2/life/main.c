#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static void free_board(char **board, int h){
    for (int y = 0; y < h; y++){
        free(board[y]);
    }
    free(board);
}
static char **new_board(int w, int h){
    char **b = calloc(h, sizeof(char*));
    if (!b)
        return NULL;
    for (int y = 0; y < h; y++){
        b[y] = calloc(w, 1);
        if (!b[y]){
            free_board(b, y);
            return NULL;
        }
    }
    return b;
}

char **interactive_fill_board(char **board, int h, int w){
    int x = 0;
    int y = 0;
    int pen = 0;
    char c = 0;
    while(read(0, &c, 1) == 1){
        if (c == 'w' && y > 0){
            y--;
        }else if(c == 's' && y < h - 1){
            y++;
        }else if (c == 'd' && x < w - 1){
            x++;
        }else if (c == 'a' && x > 0){
            x--;
        }else if (c == 'x'){
            pen = !pen;
        }
        if (pen)
            board[y][x] = 1;
    }
    return board;
}
int count_neighbours(char **b, int w, int h, int y, int x){
    int count = 0;
    for (int dy = -1; dy <= 1; dy++){
        for (int dx = -1; dx <= 1; dx++){
            int ny = y + dy;
            int nx = x + dx;
            if ((dy || dx) && ny >= 0 && ny < h && nx >= 0 && nx < w && b[ny][nx])
                count++;
        }
    }
    return count;
}
void printing(char **board, int w, int h){
    for (int r = 0; r < h; r++)
    {
        for (int col = 0; col < w; col++)
            putchar(board[r][col] ? 'O' : ' ');
        putchar('\n');
    }
}

char **iters(char **board, int iter, int w, int h){
    for (int i = 0; i < iter; i++)
    {
        char **next = new_board(w, h);
        if (!next)
        {
            free_board(board, h);
            return NULL;
        }
        for (int r = 0; r < h; r++)
            for (int col = 0; col < w; col++)
            {
                int n = count_neighbours(board, w, h, r, col);
                next[r][col] = (n == 3 || (board[r][col] && n == 2));
            }
        free_board(board, h);
        board = next;
    }
    return board;
}
int main(int ac, char **av){
    if (ac < 4){
        return 1;
    }
    int w = atoi(av[1]);
    int h = atoi(av[2]);
    int iter = atoi(av[3]);
    if (w <= 0 || h <= 0 || iter < 0){
        return 1;
    }
    char **b = new_board(w, h);
    if (!b)
        return 1;
    interactive_fill_board(b, h, w);

    b = iters(b, iter, w, h);
    if (!b)
        return 1;
    printing(b, w, h);
    free_board(b, h);
    return 0;
}