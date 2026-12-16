#include"fullvnm.h"

Disk* cdisk_new  (void){
    REPORT("DISK init\n");
    Disk* ret = calloc(1, sizeof(Disk));
    if( !ret ) { perror("malloc"); abort();}
    ret->sectors = calloc(CDISK_DISKSECTOR_NUM, sizeof(DiskSector));
    if( !ret->sectors ) { perror("malloc"); abort();}
    return ret;
}

uint8_t* cdisk_load (Disk* disk, uint8_t sec ){
    REPORT("DISK load, sector : %d \n" , sec);
    FVNM_TRACKER_ADD(disk,data1); 
    return disk->sectors[sec].data;
}

void cdisk_store(Disk* disk, int sec, uint8_t* data ){
    REPORT("DISK store, sector : %d \n" , sec);
    uint8_t* p = disk->sectors[sec].data ;
    for( int i = 0; i < CDISK_DISKSECTOR_DATASIZE ; i++){
        *p = *data;
        p++ ; data ++;
    }
}

void cdisk_teardown( Disk* disk){
    if(!disk) return;
    REPORT("DISK free, total load time : %d\n", disk->tracker.data1);
    free(disk->sectors);
    free(disk);
}


#undef CDISK_DISKSECTOR_DATASIZE
#undef CDISK_DISKSECTOR_NUM
