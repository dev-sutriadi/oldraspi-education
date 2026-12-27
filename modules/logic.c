#include "../edu.h"

/* Each board starts in the bottom-left and ends in the upper-right. */
int wall(int level,int x,int y){
    static const char *const maps[3][BOARD]={
        {"......","..#...","..#...","..#...","..#...","..#..."},
        {"...#..",".#.#.#",".#...#",".#####",".....#","..#..."},
        {".#....",".#.##.",".#.#..","...#.#","##.#.#","...#.."}
    };
    return x<0||x>=BOARD||y<0||y>=BOARD||maps[level][y][x]=='#';
}
void travel(State *s){
    Lesson *l=&s->lesson;
    static const int dx[]={-1,0,1,0},dy[]={0,-1,0,1};
    if(l->complete||!l->nsteps)return;
    l->x=0;l->y=5;l->blocked=0;l->reached=0;
    for(int i=0;i<l->nsteps;i++){
        int step=l->steps[i],x=l->x+dx[step],y=l->y+dy[step];
        if(wall(l->topic,x,y)){l->blocked=i+1;return;}
        l->x=x;l->y=y;l->reached=i+1;
    }
    if(l->x==5 && l->y==0){l->score=100;record_result(s,100);}
}
