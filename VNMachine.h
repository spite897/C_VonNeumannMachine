/** \file
 * A program implements a simple 8bit VonNeumann Machine, only including a input-output system, 
 * mem read and write, plus calculation, a simple decode controller.
 */
#include<stdio.h>
#include<stdlib.h>

#define VNMACHINE_REPORT_EVERY_OPERATION /**< control the marco \ref REPORT performance */

typedef enum { VNM_ENUM_HALT, VNM_ENUM_RUN } VNMState; /**< the enum to show the running state of VNM. */

/** The VNM obj 
 * the (UPPERCASE_TEXT) refers to the part be simulated. 
 * */
typedef struct VNMachine{
    unsigned char* memory;       /**< (MEM) memory.*/

    unsigned char acc;           /**< (ALU) accumulator */
    unsigned char reg;           /**< (ALU) temporary register*/

    unsigned char pc;            /**< (CTRL) address to next instruction */
    VNMState state;              /**< (CTRL) running flag */

    unsigned char* input_buffer;        /**< (INPUT DEVICE) */
    unsigned char* output_buffer;       /**< (OUTPUT DEVICE) */
}VNMachine;

typedef void vnmcmd( VNMachine* );

VNMachine* VNMachine_new(void);
void VNMachine_free( VNMachine* VNM );

void VNMachine_inputToMemory( VNMachine* VNM, unsigned char address);
void VNMachine_outputFromMemory( VNMachine* VNM, unsigned char address );

unsigned char VNMachine_memRead( VNMachine* VNM, unsigned char address );
void VNMachine_memWrite( VNMachine* VNM, unsigned char address, unsigned char value );

void VNMachine_aluAdd( VNMachine* VNM, unsigned char operand );
void VNMachine_aluLoad( VNMachine* VNM, unsigned char operand );

unsigned char VNMachine_ctrlFetch( VNMachine* VNM );
vnmcmd* VNMachine_ctrlDecode( VNMachine* VNM, unsigned char inst);
void VNMachine_ctrlExecute( VNMachine* VNM, vnmcmd* exec );

void VNMachine_PCBoot( VNMachine* VNM );
void VNMachine_PCShutdown( VNMachine* VNM );
void VNMachine_PCRun( VNMachine* VNM);
