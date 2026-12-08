/** \file
 * A program implements a simple 8bit VonNeumann Machine, only including a input-output system, 
 * mem read and write, plus calculation, a simple decode controller.
 */
#ifndef VNMACHINE_H
#define VNMACHINE_H

#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>

//#define VNMACHINE_REPORT_EVERY_OPERATION    /**< control the marco \ref REPORT performance */
#define VNMACHINE_PC_MAX_CYCLE 256         /**< the max step of one RUN */

typedef enum { VNM_STATE_HALT, VNM_STATE_RUN } VNMState; /**< the enum to show the running state of VNM. */

/** The VNM obj 
 * the (UPPERCASE_TEXT) refers to the part be simulated. 
 * */
typedef struct VNMachine{
    uint8_t* memory;       /**< (MEM) memory.*/

    uint8_t acc;           /**< (ALU) accumulator */
    uint8_t reg;           /**< (ALU) temporary register*/

    uint8_t pc;            /**< (CTRL) address to next instruction */
    VNMState state;              /**< (CTRL) running flag */

    uint8_t* input_buffer;        /**< (INPUT DEVICE) */
    uint8_t* output_buffer;       /**< (OUTPUT DEVICE) */
}VNMachine;

typedef void vnmcmd( VNMachine* );

VNMachine* VNMachine_new(void);
void VNMachine_free( VNMachine* VNM );
int VNMachine_isRunning( VNMachine* VNM);

void VNMachine_inputToMemory( VNMachine* VNM, uint8_t address);
void VNMachine_outputFromMemory( VNMachine* VNM, uint8_t address );

uint8_t VNMachine_memRead( VNMachine* VNM, uint8_t address );
void VNMachine_memWrite( VNMachine* VNM, uint8_t address, uint8_t value );

void VNMachine_aluAdd( VNMachine* VNM, uint8_t operand );
void VNMachine_aluLoad( VNMachine* VNM, uint8_t operand );

uint8_t VNMachine_ctrlFetch( VNMachine* VNM );
vnmcmd* VNMachine_ctrlDecode( VNMachine* VNM, uint8_t inst);
void VNMachine_ctrlExecute( VNMachine* VNM, vnmcmd* exec );

void VNMachine_PCBoot( VNMachine* VNM );
void VNMachine_PCShutdown( VNMachine* VNM );
void VNMachine_PCRun( VNMachine* VNM);
#endif
