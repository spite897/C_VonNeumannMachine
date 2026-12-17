#include "fullvnm.h"

FVNM_DATA_T* CCACHE_MISS_FLAG;

Cache*          ccache_new(void){
    static FVNM_DATA_T cmf;
    REPORT("CACHE init\n");
    if(!CCACHE_MISS_FLAG) CCACHE_MISS_FLAG = &cmf;

    Cache* ret = calloc(1, sizeof(Cache));
    if(!ret) {perror("malloc"); abort();}
    return ret;
}
FVNM_DATA_T*    ccache_shoot(Cache* cache, FVNM_DATA_T addr ){
    REPORT("CACHE shoot, target: %d\n", addr);
    FVNM_DATA_T index = addr % CCAC_CACHESIZE;
    FVNM_TRACKER_ADD(cache,data2);
    if ( cache->lines[index][0] == addr ) {FVNM_TRACKER_ADD(cache,data1);return cache->lines[index]+1;}
    else                                  {return CCACHE_MISS_FLAG;}
}
void ccache_writeByIndex(Cache* cache, FVNM_DATA_T index ,FVNM_DATA_T addr, FVNM_DATA_T data ){
    REPORT("CACHE write, index: %d, value: %d: %d \n", index, addr, data);
    cache->lines[index][0] = addr; cache->lines[index][1] = data;
}
void ccache_write(Cache* cache, FVNM_DATA_T addr, FVNM_DATA_T data ){
    FVNM_DATA_T index = addr % CCAC_CACHESIZE;
    ccache_writeByIndex(cache, index, addr, data);
}
void ccache_load(Cache* cache, FVNM_DATA_T addr, FVNM_DATA_T* block ){
    REPORT("CACHE load block\n");
    FVNM_DATA_T offset = addr % CCAC_CACHESIZE ;

    for( int i=0; i< CCAC_CACHESIZE; i++){
        ccache_writeByIndex(cache, offset, addr+i, block[i]);
        offset = (offset + 1) % CCAC_CACHESIZE;
    }
}

void            ccache_teardown(Cache* cache){
    if(!cache) return;
    REPORT("CACHE free, hit rate : %d / %d \n", cache->tracker.data1, cache->tracker.data2);
    free(cache);
}

#undef CCAC_CACHESIZE
