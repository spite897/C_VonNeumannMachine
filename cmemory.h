/** \file
 * A program implements a memory model for study purpose/
 */
#ifndef CMEMORY_H
#define CMEMORY_H

/** Memory objection
 * defaultly sized of 256B .
 */
typedef struct {
    FVNM_DATA_T cells[CMEM_MEMORYSIZE];
    FVNM_TRACKER_DEF;
}Memory;

/** Create and initialize a Memory objection
 * \return new Memory obj.
 */
Memory* cmemory_new(void);
/** Get the data by given address.
 * \param addr the address num, ranged [0,255].
 * \return data from memory.
 */
FVNM_DATA_T cmemory_read(Memory* mem, FVNM_DATA_T addr);
/** Write given data to given addr of the Memory.
 * \param addr the address num, ranged [0,255].
 * \param data the 8b data to be writen.
 */
void    cmemory_write(Memory* mem, FVNM_DATA_T addr, FVNM_DATA_T data);
/** Load a 256B data to memory, used by DMA. See also \ref CMEM_MEMORYSIZE .
 * \param block the data list, totally 256B.
 */
void    cmemory_loadBlock(Memory* mem, FVNM_DATA_T* block);
/** Free the Mem obj.
 */
void    cmemory_teardown(Memory* mem);

#endif
