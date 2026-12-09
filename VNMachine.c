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

    VNMachine* ret = calloc(1,sizeof(VNMachine));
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
void VNMachine_free( VNMachine* vnm ){
    if(!vnm) return;
    free( vnm-> memory );
    free( vnm-> input_buffer);
    free( vnm-> output_buffer);
    free( vnm);
    REPORT("VNM teardown \n");
}

/** return 1 or 0 to check the VNM is running or halted.
 *
 * \return 1 => run  ;  0 => halt
 */
int VNMachine_isRunning( VNMachine* vnm){
    if( vnm->state == VNM_STATE_RUN )   return 1;
    else                                return 0;
}

/** Get the data from VNM mem of given address.
 *
 * \param address the 8-bit address of the VNM mem
 * */
uint8_t VNMachine_memRead( VNMachine* vnm, uint8_t address ){
    VNMAC( address );
    REPORT("VNM mem fetch at %08b \t; value : %08b \n", address, vnm-> memory[address]);
    return vnm -> memory[address] ;
}
/** Write given data to VNM mem of given address.
 *
 * \param address the 8-bit address of the VNM mem
 * */
void VNMachine_memWrite( VNMachine* vnm, uint8_t address, uint8_t value ){
    VNMAC( address );
    vnm -> memory[address] = value ;
    REPORT("VNM mem write at %08b \t; value : %08b \n", address, value);
}

/** Write the input_buffer to memory. 
 *
 * \param address the 8-bit address of the VNM mem
 * */
void VNMachine_inputToMemory( VNMachine* vnm, uint8_t address){
    VNMAC( address );
    VNMachine_memWrite( vnm, address, * (vnm->input_buffer));
    REPORT("VNM mem input2mem at %08b \t; value : %08b \n", address, *vnm->input_buffer);
}
/** Fetch data from VNM mem of given address to output_buffer.
 *
 * \param address the 8-bit address of the VNM mem
 * */
void VNMachine_outputFromMemory( VNMachine* vnm, uint8_t address ){
    VNMAC( address );
    *(vnm -> output_buffer) = VNMachine_memRead(vnm, address);
    REPORT("VNM mem mem2output at %08b \t; value : %08b \n", address, *vnm->output_buffer);
}

/** do the plus calculation. plus VNM acc and given operand.
 *
 * \param operand the data to be added with VNM acc.
 * */
void VNMachine_aluAdd( VNMachine* vnm, uint8_t operand ){
    vnm->acc += operand;
    REPORT("VNM alu add \t; new value : %08b \n", vnm->acc);
}
/** load given data to VNM acc.
 *
 * \param operand the data to be loadet to VNM acc.
 * */
void VNMachine_aluLoad( VNMachine* vnm, uint8_t operand ){
    vnm->acc = operand;
    REPORT("VNM alu load \t; value : %08b \n", operand);
}

static void cmd_read (VNMachine* vnm) { vnm->reg = VNMachine_memRead(vnm, vnm->pc);vnm->pc++;}
static void cmd_load (VNMachine* vnm) { REPORT("VNMCMD load\n")     ; cmd_read(vnm); VNMachine_aluLoad(vnm, vnm->reg); }
static void cmd_add (VNMachine* vnm) { REPORT("VNMCMD add\n")       ; cmd_read(vnm); VNMachine_aluAdd(vnm, vnm->reg); }
static void cmd_store (VNMachine* vnm) { REPORT("VNMCMD store\n")   ; cmd_read(vnm); VNMachine_memWrite(vnm, vnm->reg, vnm->acc );  }
static void cmd_shutdown( VNMachine* vnm ) {REPORT("VNMCMD shutdown\n");VNMachine_PCShutdown( vnm );}
uint8_t VNMachine_ctrlFetch( VNMachine* vnm ){
    uint8_t inst = VNMachine_memRead( vnm, vnm->pc );
    REPORT("VNM ctrl fetch at %08b \t; value : %08b \n", vnm->pc, inst);
    vnm->pc++;
    return inst;
}
typedef enum{ VNM_OP_LOAD = 1, VNM_OP_ADD, VNM_OP_STORE, VNM_OP_SHUTDOWN =255 }VNMOperation;
vnmcmd* VNMachine_ctrlDecode( VNMachine* vnm, uint8_t inst){
    REPORT("VNM decoding \t; source code : %08b\n", inst);
    switch (inst) {
            case VNM_OP_LOAD  :   return cmd_load ;
            case VNM_OP_ADD  :   return cmd_add ;
            case VNM_OP_STORE  :   return cmd_store ;
            case VNM_OP_SHUTDOWN:   return cmd_shutdown ;
    }
    fprintf(stderr,"decode vnmcmd failed ; failed code : %08b\n", inst); abort();
}
void VNMachine_ctrlExecute( VNMachine* vnm, vnmcmd* exec ){
    REPORT("VNM into cmd\n");
    exec(vnm);
}

void VNMachine_PCBoot( VNMachine* vnm ){
    vnm->state =  VNM_STATE_RUN;
    vnm->pc = 0;
    REPORT("VNM Boot \t; start reading cmd from address 00000000 \n");
    VNMachine_PCRun( vnm);
}
void VNMachine_PCShutdown( VNMachine* vnm ){
    vnm->state =  VNM_STATE_HALT;
    REPORT("VNM Shutdown \t; exit pc value : %08b \n", vnm->pc );
}
void VNMachine_PCStep( VNMachine* vnm ){
    if(!VNMachine_isRunning(vnm)) {perror("try to STEP when VNM is halted\n"); abort();}
    REPORT("VNM Running \t; Current pc value : %08b \n", vnm->pc );
    VNMachine_ctrlExecute( vnm, 
        VNMachine_ctrlDecode( vnm, 
        VNMachine_ctrlFetch( vnm )));
}
void VNMachine_PCRun( VNMachine* vnm ){
    uint8_t cycles = 0;
    while( VNMachine_isRunning(vnm) ){
        VNMachine_PCStep( vnm );
        cycles ++;
        if ( cycles == VNMACHINE_PC_MAX_CYCLE ) break;
    }
}


#undef VNMAC
#undef REPORT
#undef VNMACHINE_REPORT_EVERY_OPERATION
#undef VNMACHINE_PC_MAX_CYCLE
