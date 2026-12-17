/** \file
 * A program implements a simple VonNeumann Machine, including 
 */
#ifndef FULLVNM_H
#define FULLVNM_H

#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>

#define FVNM_DATA_T               uint8_t

#define CDISK_DISKSECTOR_DATASIZE 256
#define CDISK_DISKSECTOR_NUM      8

#define CMEM_MEMORYSIZE           256

#define CCAC_CACHESIZE            8

#ifdef FULLVNM_REPORT_FLAG
#define FVNM_TRACKER_DEF  struct { char* name ;int data1; int data2; } tracker
#define FVNM_TRACKER_NAM(X,Y)  X.name = Y
#define FVNM_TRACKER_SET(X,Y)  X->tracker.Y = 0
#define FVNM_TRACKER_ADD(X,Y)  X->tracker.Y++
#define REPORT(...)         fprintf(stderr,__VA_ARGS__)

#else
#define FVNM_TRACKER_DEF    ;
#define FVNM_TRACKER_NAM(X,Y)   ((void)0)
#define FVNM_TRACKER_SET(X,Y)   ((void)0)  
#define FVNM_TRACKER_ADD(X,Y)   ((void)0)  
#define REPORT(...)             ((void)0)
#endif



#include"cdisk.h"
#include"cmemory.h"
#include"ccache.h"




#endif
