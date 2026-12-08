/** \file
 * A program implements a simple 8bit VonNeumann Machine, only including a input-output system, 
 * mem read and write, plus calculation, a simple decode controller.
 */
#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include"VNMachine.h"

/** \mainpage
 * This program was made for learning computer-organization, implementing the VonNeumann Machine.
 *
 * In this Doc, VonNeumann Machine is simplified to <tt>VNM</tt>.
 *
 * A simple and to-be-complete VNM object was provided, now supporting four built-in cmd, LOAD, ADD, STORE, SHUTDOWN.
 */

/** \page compilation Compile the program
 * Save the following code to makefile.
 *
 * \code
CFLAGS=-g -Wall -O3 `pkg-config --cflags glib-2.0`
LDLIBS=`pkg-config --libs glib-2.0`

VNMachine_test: VNMachine.o
\endcode
* Having your makefile saved, use <tt>make</tt> to compile.
*
* Make sure your OS having required packs installed.
*/
#define REPORT(...) fprintf(stderr,__VA_ARGS__) /**< the marco used to output test content. Disable by set \ref VNMACHINE_REPORT_EVERY_OPERATION. */
//#define VNMAC(address) if( address < 0 || address > 255 ){ perror("outOfMemRange"); abort();}/** The marco used to check if the index of VNM's memory is out of range.TODO : a marco to disable this check.*/
#define VNMAC(x) ((void)0)

#ifndef VNMACHINE_REPORT_EVERY_OPERATION
#undef REPORT 
#define REPORT(...) ((void)0)
#endif

/** Create a new VNM object, with the memory initialized to 0.
 *
 * \return new VNM object.
 */
VNMachine* VNMachine_new(void){

    VNMachine* ret = malloc(sizeof(VNMachine));
    if( !ret ) { perror("malloc"); abort();}

    ret->memory = calloc(256,sizeof(uint8_t));
    ret->input_buffer = calloc(1,sizeof(uint8_t));
    ret->output_buffer = calloc(1,sizeof(uint8_t));
    if(!(ret->memory && ret->input_buffer && ret->output_buffer) ){ perror("malloc"); abort();}

    ret->state = VNM_STATE_HALT;

    REPORT("VNM created \n");

    return ret;
}

/** free the VNM object.
 */
void VNMachine_free( VNMachine* VNM ){
    if(!VNM) return;
    free( VNM-> memory );
    free( VNM-> input_buffer);
    free( VNM-> output_buffer);
    free( VNM);
    REPORT("VNM teardown \n");
}

/** return 1 or 0 to check the VNM is running or halted.
 *
 * \return 1 => run  ;  0 => halt
 */
int VNMachine_isRunning( VNMachine* VNM){
    if( VNM->state == VNM_STATE_RUN )   return 1;
    else                                return 0;
}

/** Get the data from VNM mem of given address.
 *
 * \param address the 8-bit address of the VNM mem
 * */
uint8_t VNMachine_memRead( VNMachine* VNM, uint8_t address ){
    VNMAC( address );
    REPORT("VNM mem fetch at %08b \t; value : %08b \n", address, VNM-> memory[address]);
    return VNM -> memory[address] ;
}
/** Write given data to VNM mem of given address.
 *
 * \param address the 8-bit address of the VNM mem
 * */
void VNMachine_memWrite( VNMachine* VNM, uint8_t address, uint8_t value ){
    VNMAC( address );
    VNM -> memory[address] = value ;
    REPORT("VNM mem write at %08b \t; value : %08b \n", address, value);
}

/** Write the input_buffer to memory. 
 *
 * \param address the 8-bit address of the VNM mem
 * */
void VNMachine_inputToMemory( VNMachine* VNM, uint8_t address){
    VNMAC( address );
    VNMachine_memWrite( VNM, address, * (VNM->input_buffer));
    REPORT("VNM mem input2mem at %08b \t; value : %08b \n", address, *VNM->input_buffer);
}
/** Fetch data from VNM mem of given address to output_buffer.
 *
 * \param address the 8-bit address of the VNM mem
 * */
void VNMachine_outputFromMemory( VNMachine* VNM, uint8_t address ){
    VNMAC( address );
    *(VNM -> output_buffer) = VNMachine_memRead(VNM, address);
    REPORT("VNM mem mem2output at %08b \t; value : %08b \n", address, *VNM->output_buffer);
}

/** do the plus calculation. plus VNM acc and given operand.
 *
 * \param operand the data to be added with VNM acc.
 * */
void VNMachine_aluAdd( VNMachine* VNM, uint8_t operand ){
    VNM->acc += operand;
    REPORT("VNM alu add \t; new value : %08b \n", VNM->acc);
}
/** load given data to VNM acc.
 *
 * \param operand the data to be loadet to VNM acc.
 * */
void VNMachine_aluLoad( VNMachine* VNM, uint8_t operand ){
    VNM->acc = operand;
    REPORT("VNM alu load \t; value : %08b \n", operand);
}

static void cmd_read (VNMachine* VNM) { VNM->reg = VNMachine_memRead(VNM, VNM->pc);VNM->pc++;}
static void cmd_load (VNMachine* VNM) { REPORT("VNMCMD load\n")     ; cmd_read(VNM); VNMachine_aluLoad(VNM, VNM->reg); }
static void cmd_add (VNMachine* VNM) { REPORT("VNMCMD add\n")       ; cmd_read(VNM); VNMachine_aluAdd(VNM, VNM->reg); }
static void cmd_store (VNMachine* VNM) { REPORT("VNMCMD store\n")   ; cmd_read(VNM); VNMachine_memWrite(VNM, VNM->reg, VNM->acc );  }
static void cmd_shutdown( VNMachine* VNM ) {REPORT("VNMCMD shutdown\n");VNMachine_PCShutdown( VNM );}
uint8_t VNMachine_ctrlFetch( VNMachine* VNM ){
    uint8_t inst = VNMachine_memRead( VNM, VNM->pc );
    REPORT("VNM ctrl fetch at %08b \t; value : %08b \n", VNM->pc, inst);
    VNM->pc++;
    return inst;
}
typedef enum{ VNM_OP_LOAD = 1, VNM_OP_ADD, VNM_OP_STORE, VNM_OP_SHUTDOWN =255 }VNMOperation;
vnmcmd* VNMachine_ctrlDecode( VNMachine* VNM, uint8_t inst){
    REPORT("VNM decoding \t; source code : %08b\n", inst);
    switch (inst) {
            case VNM_OP_LOAD  :   return cmd_load ;
            case VNM_OP_ADD  :   return cmd_add ;
            case VNM_OP_STORE  :   return cmd_store ;
            case VNM_OP_SHUTDOWN:   return cmd_shutdown ;
    }
    fprintf(stderr,"decode vnmcmd failed ; failed code : %08b\n", inst); abort();
}
void VNMachine_ctrlExecute( VNMachine* VNM, vnmcmd* exec ){
    REPORT("VNM into cmd\n");
    exec(VNM);
}

void VNMachine_PCBoot( VNMachine* VNM ){
    VNM->state =  VNM_STATE_RUN;
    VNM->pc = 0;
    REPORT("VNM Boot \t; start reading cmd from address 00000000 \n");
    VNMachine_PCRun( VNM);
}
void VNMachine_PCShutdown( VNMachine* VNM ){
    VNM->state =  VNM_STATE_HALT;
    REPORT("VNM Shutdown \t; exit pc value : %08b \n", VNM->pc );
}
void VNMachine_PCStep( VNMachine* VNM ){
    if(!VNMachine_isRunning(VNM)) {perror("try to STEP when VNM is halted\n"); abort();}
    REPORT("VNM Running \t; Current pc value : %08b \n", VNM->pc );
    VNMachine_ctrlExecute( VNM, 
        VNMachine_ctrlDecode( VNM, 
        VNMachine_ctrlFetch( VNM )));
}
void VNMachine_PCRun( VNMachine* VNM ){
    uint8_t cycles = 0;
    while( VNMachine_isRunning(VNM) ){
        VNMachine_PCStep( VNM );
        cycles ++;
        if ( cycles == VNMACHINE_PC_MAX_CYCLE ) break;
    }
}


#undef VNMAC
#undef REPORT
#undef VNMACHINE_REPORT_EVERY_OPERATION
#undef VNMACHINE_PC_MAX_CYCLE
