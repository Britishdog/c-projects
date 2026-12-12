#include <stdint.h>
#include <stddef.h>
#define SIZE 256

//these are just for debug
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <inttypes.h>

static uint8_t heap[SIZE]= {0}; //where the actual vars live
static uint16_t heapBlock[SIZE]= {0};
static size_t absoluteSpace=SIZE;
static uint16_t *firstSpace=heapBlock;//pointer to spaces

void updateFirst(void);
void *pool_alloc(size_t bytes);
void pool_free(void *pointer);
void flushBuffer(void);

void flushBuffer(void){//entirely for debug too, used in main()
	signed int trash=0;
	while( (trash=getchar()) !='\n' && trash!=EOF){}
}

void updateFirst(void){
	uint16_t *cursor=heapBlock;
	while(cursor!=NULL&&cursor<(heapBlock+SIZE)){
		if(*cursor==0){
			firstSpace=cursor;
			cursor=NULL;
		}
		else{
			cursor+=*cursor;
		}
	}
}

void *pool_alloc(size_t bytes) {
	//finds first space that matches the asked size
	uint16_t *heapRead=firstSpace;
	void *returnPointer=NULL;
	size_t byteCount=0;
	size_t i=0;

	if(absoluteSpace>=bytes) {
		for(i=0; i<SIZE&&byteCount!=bytes; i++) {
			if(*heapRead==0) {
				byteCount++;
				heapRead++;
			}
			else {
				byteCount=0;
				heapRead=heapRead+*heapRead;
			}
			if(heapRead>=(heapBlock+SIZE)&&byteCount<bytes) {
				heapRead=heapBlock;
				byteCount=0;
			}
		}
		if(byteCount<bytes) {
			returnPointer=NULL;
		}
		else {
			heapRead-=(ptrdiff_t)bytes;
			size_t offset=(size_t) (heapRead-heapBlock);
			absoluteSpace-=bytes;
			*heapRead=(uint16_t)bytes;
			updateFirst();
			returnPointer=heap+offset;
		}
	}
	return (returnPointer!=NULL)?returnPointer:NULL;
}

void pool_free(void *pointer) {
	//it is undefined what happens if you try to free something not allocated before, or freeing more than once the same pointer. Most probably nothing, but i cant guarantee it. 
	// heap[] is not "zeroed"
	uint8_t *cursor=heap;
	size_t i=0;
	for(i=0; i<SIZE&&pointer!=NULL; i++) {
		if(cursor!=pointer) {
			cursor++;
		}
		else {
			pointer=NULL;
			cursor=NULL;
			absoluteSpace+=heapBlock[i];
			heapBlock[i]=0;
		}
	}
	if( cursor==NULL && (&heapBlock[i-1]<firstSpace) ) { //the loop actually ran first
		firstSpace=&heapBlock[i-1];
	}
}

int main(void) {
	uint32_t seed =(uint32_t)time(NULL);
	srand(seed);
	int allocs=0;
	for(size_t i=0; i<SIZE; i++) {
		if(rand()>0) {
			switch(rand()%3) {
                case 0:{
                    int *ptr=pool_alloc(sizeof(int));
                    if(ptr!=NULL) {
                        *ptr=(int)rand();
                        allocs++;
                    }
                    break;
                }
                case 1:{
                    char *ptr1=pool_alloc(sizeof(char));
                    if(ptr1!=NULL) {
                        *ptr1=(char)rand();
                        allocs++;
                    }
                    break;
                }
                case 2:{
                    double *ptr2=pool_alloc(sizeof(double));
                    if(ptr2!=NULL) {
                        *ptr2=(double)rand();
                        allocs++;
                    }
                    break;
                }
				default:
				break;
			}
		}
		/*printf("%p, heap address.\n", &heap[i]);*///not useful information
	}
	printf("\n");
	for(int i=0; i<SIZE; i++) {
		printf("%02x ", heap[i]);
	}
	printf("\n");
	printf("\n");
	for(int i=0; i<SIZE; i++) {
		printf("%" PRIu16  " ", heapBlock[i]);
	}
	printf("\n");
	printf("\n");
	printf("Seed:%u", seed);
	printf("\nAllocations:%d\n", allocs);
	size_t ptrFree=0;
	do{
		printf("Enter a number from %d to %d(array size) to free, %d for NULL pointer. %d to end\n",0, SIZE-1, SIZE, SIZE+1);
		while( (scanf("%zu", &ptrFree)!=1) || ptrFree>(size_t)(SIZE+1) ){
			printf("Enter a number from %d to %d(array size) to free, %d for NULL pointer. %d to end\n",0, SIZE-1, SIZE, SIZE+1);
			flushBuffer();
		}
		if( ptrFree<(size_t)(SIZE+1) ){
			if(ptrFree==(size_t)(SIZE)){
				pool_free(NULL);
			}
			else{
				pool_free(heap+ptrFree);
			}
			for(int i=0; i<SIZE; i++) {
				printf("%02x ", heap[i]);
			}
			printf("\n");
			printf("\n");
			for(int i=0; i<SIZE; i++) {
				printf("%" PRIu16  " ", heapBlock[i]);
			}
			printf("\n");
			printf("\n");
		}
	}while(ptrFree!=SIZE+1);
}