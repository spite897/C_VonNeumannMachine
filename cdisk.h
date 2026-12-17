/** \file
 * A program implements a disk model for study purpose.
 */
#ifndef CDISK_H
#define CDISK_H

/** Disk sector
 * A sector is defaultly of size of 256B.
 */
typedef struct {
    FVNM_DATA_T data[CDISK_DISKSECTOR_DATASIZE];
} DiskSector;

/** Disk object
 * Defaultly contain 8 sectors, init at \ref cdisk_new .
 */
typedef struct {
    DiskSector* sectors;  
    FVNM_TRACKER_DEF;
} Disk;

/** Create and initialize a Disk objection.
 * \return new Disk obj.
 */
Disk* cdisk_new  (void);
/** Get the data list pointer of given sector num.
 * \param sec num to select the sector.
 * \return pointer to int8 list.
 */
FVNM_DATA_T* cdisk_load (Disk* disk, FVNM_DATA_T sec );
/** store given data to the sector.
 * \param sec num to select the sector.
 * \param data pointer to a FVNM_DATA_T list ( defaultly require 256 length, see \ref CDISK_DISKSECTOR_DATASIZE .
 */
void cdisk_store(Disk* disk, int sec, FVNM_DATA_T* data );
/** Free the Disk obj.
 */
void cdisk_teardown( Disk* disk );

#endif
