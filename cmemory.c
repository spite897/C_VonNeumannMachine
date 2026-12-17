#include"fullvnm.h"

const int CMEMORYSIZE = CMEM_MEMORYSIZE;

Memory* cmemory_new(void){
    REPORT("MEM init\n");
    Memory* ret = calloc(1, sizeof(Memory));
    if(!ret) {perror("malloc"); abort();}
    return ret;
}
FVNM_DATA_T cmemory_read(Memory* mem, FVNM_DATA_T addr){
    REPORT("MEM read, address : %d \n", addr);
    FVNM_TRACKER_ADD(mem, data2);
    return mem->cells[addr];
}
void    cmemory_write(Memory* mem, FVNM_DATA_T addr, FVNM_DATA_T data){
    REPORT("MEM write, address : %d, value : %d \n", addr, data);
    FVNM_TRACKER_ADD(mem,data1);
    mem->cells[addr] = data;
}
void    cmemory_loadBlock(Memory* mem, FVNM_DATA_T* block){
    REPORT("MEM load block");
    for(int i=0; i< CMEM_MEMORYSIZE; i++){
        cmemory_write(mem, i, block[i]);
    }
}

void    cmemory_teardown(Memory* mem){
    if(!mem) return;
    REPORT("MEM free, R time : %d, W time : %d \n", mem->tracker.data2, mem->tracker.data1);
    free(mem);
}

#undef CMEM_MEMORYSIZE
