//CONWAY GAME OF LIFE
//11/11/2026-15/11/2026.
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>
#include <stddef.h>
#include <math.h>
#define R_MAX 255
#define C_MAX 255
#define SUM 1
#define SUB 0
#define ALIVE_MASK 0xF0
#define NBR_MASK 0x0F
#define ANSI_LEN 4
#define ANSIBACK_HEAD 2
#define DRAW_SIZE ((R_MAX*C_MAX) + R_MAX + ANSI_LEN*(R_MAX+ANSIBACK_HEAD) + 1)
#define START_PERCENT 30
#define FAST_GEN 100 /*Generations*/

void backline(size_t quantity){
    size_t i=0;
    for(i=0;i<quantity;i++)
        printf("\x1b[1F\x1b[2K");
}

void flushBuffer(){
    int temp=0;
    while(temp!='\n'&&temp!=EOF){
        temp=getchar();
    }
}

int inRange(int element, int min, int max){
    return (element>=min&&element<=max) ? 1:0;
}

void updateNeighbours(uint8_t pop[][C_MAX], uint8_t rSize, uint8_t cSize, size_t r, size_t c,size_t upd){
    int8_t dc[3]={-1,0,1};
    int8_t dr[3]={-1,0,1};
    size_t rRelative=0;
    size_t cRelative=0;
    size_t i=0,j=0;
    for(i=0;i<3;i++){
        for(j=0;j<3;j++){
            rRelative=(r + rSize + dr[i]) % rSize;
            cRelative=(c + cSize + dc[j]) % cSize;
            if( !(j==1 && i==1) && upd==SUB){
                if((pop[rRelative][cRelative]&NBR_MASK)>=1){
                    pop[rRelative][cRelative]--;
                }
            }
            if( !(j==1 && i==1) && upd==SUM)
                pop[rRelative][cRelative]++;
        }
    }
}

void updateSource(uint8_t pop[][C_MAX], uint8_t src[][C_MAX], uint8_t rSize, uint8_t cSize){
    size_t i=0,j=0;
    for(i=0;i<rSize;i++){
        for(j=0;j<cSize;j++){
            src[i][j]=pop[i][j];
        }
    }
}

void cellDeath(uint8_t pop[][C_MAX], uint8_t src[][C_MAX], uint8_t rSize, uint8_t cSize, size_t r, size_t c){
    if( !inRange(((int)(src[r][c]&NBR_MASK)),2,3) ){
        pop[r][c]=(pop[r][c]&NBR_MASK);
        updateNeighbours(pop,rSize,cSize,r,c,SUB);
    }
}

void cellReproduction(uint8_t pop[][C_MAX], uint8_t src[][C_MAX], uint8_t rSize, uint8_t cSize, size_t r, size_t c){
    if( (src[r][c]&NBR_MASK)==3 ){
        pop[r][c]=pop[r][c]|ALIVE_MASK;
        updateNeighbours(pop,rSize,cSize,r,c,SUM);
    }
}

void update(uint8_t pop[][C_MAX], uint8_t src[][C_MAX], uint8_t rSize, uint8_t cSize){
    size_t i=0, j=0;
    for(i=0;i<rSize;i++){
        for(j=0;j<cSize;j++){
            if( (src[i][j]&ALIVE_MASK)!=0){
                cellDeath(pop,src,rSize,cSize,i,j);
                //survival is implicit.
            }
            else
                cellReproduction(pop,src,rSize,cSize,i,j);
        }
    }
    updateSource(pop,src,rSize,cSize);
}

void generatePopulation(uint8_t src[][C_MAX], uint8_t rSize, uint8_t cSize){
    const uint32_t totalPop=rSize*cSize;
    uint32_t quota=round(totalPop*((float)START_PERCENT/100));
    uint32_t remaining=totalPop;
    size_t i=0, j=0;
    int seed=rand();
    for(i=0;i<rSize;i++){
        for(j=0;j<cSize;j++){
            seed=rand()%remaining+1;
            if(seed<0)
                seed=0;
            if(seed<=quota){
                quota--;
                src[i][j]=src[i][j]|ALIVE_MASK;
                updateNeighbours(src, rSize, cSize, i, j, SUM);
            }
            remaining--;
        }
    }
}

void drawSim(uint8_t pop[][C_MAX], uint8_t rSize, uint8_t cSize, char board[], size_t boardSize){
    size_t i=0,j=0,guide=0;
    size_t returnLines = rSize+ANSIBACK_HEAD;
    for(i=0;i<rSize;i++){
        for(j=0;j<cSize;j++){
            board[guide++]=(pop[i][j]&ALIVE_MASK)?'#':'.';
        }
        board[guide++]='\n';
    }
    //j=cSize, j*rSize => (rSize*cSize)+rSize x=10;y=10=> guide=110+ 4*12=158
    for(i=0;i<returnLines;i++){//
        board[guide++]='\x1b';
        board[guide++]='[';
        board[guide++]='1';
        board[guide++]='F';
    }
    board[guide]='\0';
}

void draw(uint8_t pop[][C_MAX], uint8_t rSize, uint8_t cSize){
    char board[DRAW_SIZE]={0};
    drawSim(pop,rSize,cSize, board ,DRAW_SIZE);
    printf("%s",board);
}

void quickSim(uint8_t pop[][C_MAX], uint8_t src[][C_MAX], uint8_t rSize, uint8_t cSize){
    size_t i=0;
    for(i=0;i<FAST_GEN;i++){
        update(pop,src,rSize,cSize);
    }
}

int main(){
    srand(time(NULL));
    int32_t rows=0;
    int32_t columns=0;
    uint8_t population[R_MAX][C_MAX]={0};
    uint8_t popUpdate[R_MAX][C_MAX]={0};
    int status=0;
    size_t generation=1;
    printf("Ingresar la cantidad de filas, entre 1 y %d.\n",R_MAX);
    while(scanf("%d",&rows)!=1 || (!inRange(rows,1,R_MAX)) ){
        backline(1);
        flushBuffer();
    }
    flushBuffer();
    printf("Ingresar la cantidad de columnas, entre 1 y %d.\n",C_MAX);
    while(scanf("%d",&columns)!=1 || (!inRange(columns,1,C_MAX)) ){
        backline(1);
        flushBuffer();
    }
    flushBuffer();
    generatePopulation(popUpdate,rows,columns);
    updateSource(popUpdate,population,rows,columns);
    backline(4);
    printf("Enter para iniciar, E para fin.\n");
    status=getchar();
    while((status!='\n')&&(status!='E')&&(status!=EOF)){
        flushBuffer();
        backline(1);
        status=getchar();
    }
    backline(2);
    printf("Enter para simular una generacion. F para simular 100. E para salir.\n\n");
    while(status!='E'&&status!=EOF){
        printf("Gen %zu\n",generation);
        draw(population,rows,columns);
        printf("\x1b[2K\r");
        status=getchar();
        while(status!='\n'&&status!='F'&&status!='E'&&status!=EOF){
            flushBuffer();
            backline(1);
            status=getchar();
        }
        switch(status){
            case '\n':
                update(population,popUpdate,rows,columns);
                ++generation;
                break;
            case 'F':
                quickSim(population,popUpdate,rows,columns);
                generation=generation+100;
                flushBuffer();
                break;
        }
    }
    printf("\x1b[2J\x1b[H");
    return 0;
}
//notes: guide system required external help, toroidal wrap-arround also required external help, alongside other minor bugs caught by AI, AI usage can be summarized for improving readability, and help with the previously mentioned bugs.