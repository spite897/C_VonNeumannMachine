#ifndef CCACHE_H
#define CCACHE_H

extern FVNM_DATA_T* CCACHE_MISS_FLAG;

typedef struct {
    FVNM_DATA_T lines[CCAC_CACHESIZE][2];
    FVNM_TRACKER_DEF;
}Cache;

Cache*          ccache_new(void);
FVNM_DATA_T*    ccache_shoot(Cache* cache, FVNM_DATA_T addr );
void            ccache_writeByIndex(Cache* cache, FVNM_DATA_T index, FVNM_DATA_T addr, FVNM_DATA_T data );
void            ccache_write(Cache* cache, FVNM_DATA_T addr, FVNM_DATA_T data );
void            ccache_load(Cache* cache, FVNM_DATA_T addr, FVNM_DATA_T* block );
void            ccache_teardown(Cache* cache);

#endif
