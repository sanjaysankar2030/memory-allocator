#include <stdio.h>
#include <assert.h>
#include <stdbool.h>

#define HEAP_CAP 640000
#define HEAP_ALLOCED_CHUNK_CAP 1024

typedef struct{
  void *start;
  size_t size;
}HeapChunk;

typedef struct{
  size_t count;
  HeapChunk chunk[HEAP_ALLOCED_CHUNK_CAP];
}ChunkList;

char heap[HEAP_CAP] ={0};
size_t heap_size = 0;
ChunkList allocedChunks={0};
ChunkList freedChunks={0};

int chunkListFind(const ChunkList *list, void* ptr){
  assert(false && "TODO: Not implemented chunk List find()");
  return -1;
}

int chunkListRemove(ChunkList *list,size_t index){

  assert(false && "TODO: Not implemented chunk List remove()");
}

int chunkListInsert(ChunkList *list,void* ptr, size_t size){

  assert(false && "TODO: Not implemented chunk List Insert()");
}
// Takes in a size and allocates memory of that size
void *heapAlloc(size_t size){
  if (size > 0){
    assert(heap_size + size <= HEAP_CAP);
    void *ptr = heap+heap_size;
    heap_size += size;
    chunkListInsert(&allocedChunks, ptr,size);
    const HeapChunk chunk ={
      .start = ptr,
      .size = size,
    };
    /* assert(heap_allocated_size < HEAP_ALLOCED_CHUNK_CAP); */
    assert(heap_allocated_size < HEAP_ALLOCED_CHUNK_CAP);
    heapAllocedChunk[heap_allocated_size++] = chunk;
  
    return ptr;
  }else{
    return NULL;
      }
}

void heapDumpAllocedChunks(void){
  printf("Allocated Chunks %zu: %\n",heap_allocated_size);
  for (size_t i=0;i< heap_allocated_size ; i++){
    printf(" Start : %p \t Size: %zu \n",
	   heapAllocedChunk[i].start,
	   heapAllocedChunk[i].size
	   );
  }
}

// Frees the ptr to the memory location
void heapFree(void *ptr){
  assert(false && "TODO : Not implement heapFree still");
}

void heapCollect(){
  assert(false && "TODO : Not implement heapCollect still");
}

int main(void){
  for(size_t i=0;i<10;i++){
    heapAlloc(i);
  }
  void *test = heapAlloc(2);
  heapDumpAllocedChunks();
  heapFree(test);
  uintptr_t prt ;
  printf("%p",prt);
  return 0;
}

