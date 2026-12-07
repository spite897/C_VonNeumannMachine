/** \file
 * A program implements a simple 8bit VonNeumann Machine, only including a input-output system, 
 * mem read and write, plus calculation, a simple decode controller.
 */
#include<stdio.h>
#include<stdlib.h>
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
#define REPORT(...) printf(__VA_ARGS__); /**< the marco used to output test content. Disable by set \ref VNMACHINE_REPORT_EVERY_OPERATION. */
#define VNMAC(address) if( address < 0 || address > 255 ){ perror("outOfMemRange"); abort();}/** The marco used to check if the index of VNM's memory is out of range.TODO : a marco to disable this check.*/

#ifndef VNMACHINE_REPORT_EVERY_OPERATION
#undef REPORT 
#define REPORT(x) ;
#endif

void* VNMachine_running_flag;   /**< init when \ref VNMachine_new is first called */
void* VNMachine_halt_flag;  /**< init when \ref VNMachine_new is first called */

/** Create a new VNM object, with the memory initialized to 0.
 *
 * If \ref VNMachine_running_flag or \ref VNMachine_halt_flag hasn't init yet, it will be set.
 *
 * \return new VNM object.
 */
VNMachine* VNMachine_new(void){
    static unsigned char VNMR_flag, VNMS_flag;
    if( !VNMachine_running_flag || ! VNMachine_halt_flag ) {
        VNMachine_running_flag = &VNMR_flag ;
        VNMachine_halt_flag = &VNMS_flag ;
    }

    VNMachine* ret = malloc(sizeof(VNMachine));
    if( !ret ) { perror("malloc"); abort();}
    *ret = (VNMachine){};

    ret->memory = malloc(sizeof(unsigned char)*256);
    ret->input_buffer = malloc(sizeof(unsigned char));
    ret->output_buffer = malloc(sizeof(unsigned char));
    if(!(ret->memory && ret->input_buffer && ret->output_buffer) ){ perror("malloc"); abort();}

    for( int i =0; i<256; i++)  ret->memory[i] = 0;
    ret->running = VNMachine_halt_flag;

    REPORT("VNM created \n");

    return ret;
}

/** free the VNM object.
 */
void VNMachine_free( VNMachine* VNM ){
    free( VNM-> memory );
    free( VNM-> input_buffer);
    free( VNM-> output_buffer);
    free( VNM);
    REPORT("VNM teardown \n");
}

/** Get the data from VNM mem of given address.
 *
 * \param address the 8-bit address of the VNM mem
 * */
unsigned char VNMachine_memRead( VNMachine* VNM, unsigned char address ){
    VNMAC( address );
    REPORT("VNM mem fetch at %08b \t; value : %08b \n", address, VNM-> memory[address]);
    return VNM -> memory[address] ;
}
/** Write given data to VNM mem of given address.
 *
 * \param address the 8-bit address of the VNM mem
 * */
void VNMachine_memWrite( VNMachine* VNM, unsigned char address, unsigned char value ){
    VNMAC( address );
    VNM -> memory[address] = value ;
    REPORT("VNM mem write at %08b \t; value : %08b \n", address, value);
}

/** Write the input_buffer to memory. 
 *
 * \param address the 8-bit address of the VNM mem
 * */
void VNMachine_inputToMemory( VNMachine* VNM, unsigned char address){
    VNMAC( address );
    VNMachine_memWrite( VNM, address, * (VNM->input_buffer));
    REPORT("VNM mem input2mem at %08b \t; value : %08b \n", address, *VNM->input_buffer);
}
/** Fetch data from VNM mem of given address to output_buffer.
 *
 * \param address the 8-bit address of the VNM mem
 * */
void VNMachine_outputFromMemory( VNMachine* VNM, unsigned char address ){
    VNMAC( address );
    *(VNM -> output_buffer) = VNM -> memory[address];
    REPORT("VNM mem mem2output at %08b \t; value : %08b \n", address, *VNM->output_buffer);
}

/** do the plus calculation. plus VNM acc and given operand.
 *
 * \param operand the data to be added with VNM acc.
 * */
void VNMachine_aluAdd( VNMachine* VNM, unsigned char operand ){
    VNM->acc += operand;
    REPORT("VNM alu add \t; new value : %08b \n", VNM->acc);
}
/** load given data to VNM acc.
 *
 * \param operand the data to be loadet to VNM acc.
 * */
void VNMachine_aluLoad( VNMachine* VNM, unsigned char operand ){
    VNM->acc = operand;
    REPORT("VNM alu load \t; value : %08b \n", operand);
}

static void cmd_read (VNMachine* VNM) { VNM->reg = VNMachine_memRead(VNM, VNM->pc);VNM->pc++;}
static void cmd_load (VNMachine* VNM) { REPORT("VNMCMD load\n"); cmd_read(VNM); VNM->acc = VNM -> reg; }
static void cmd_add (VNMachine* VNM) { REPORT("VNMCMD add\n"); cmd_read(VNM); VNM->acc+= VNM ->reg; }
static void cmd_store (VNMachine* VNM) { REPORT("VNMCMD store\n"); cmd_read(VNM); VNMachine_memWrite(VNM, VNM->reg, VNM->acc );  }
static void cmd_shutdown( VNMachine* VNM ) {REPORT("VNMCMD shutdown\n");VNMachine_PCShutdown( VNM );}
unsigned char VNMachine_ctrlFetch( VNMachine* VNM ){
    unsigned char inst = VNM-> memory[VNM->pc] ;
    REPORT("VNM ctrl fetch at %08b \t; value : %08b \n", VNM->pc, inst);
    VNM->pc++;
    return inst;
}
vnmcmd* VNMachine_ctrlDecode( VNMachine* VNM, unsigned char inst){
    REPORT("VNM decoding \t; source code : %08b\n", inst);
    switch (inst) {
            case 1  :   return cmd_load ;
            case 2  :   return cmd_add ;
            case 3  :   return cmd_store ;
            case 255:   return cmd_shutdown ;
    }
    perror("decode vnmcmd failed\n"); abort();
}
void VNMachine_ctrlExecute( VNMachine* VNM, vnmcmd* exec ){
    REPORT("VNM into cmd\n");
    exec(VNM);
}

void VNMachine_PCBoot( VNMachine* VNM ){
    VNM->running =  VNMachine_running_flag;
    VNM->pc = 0;
    REPORT("VNM Boot \t; start reading cmd from address 00000000 \n");
    VNMachine_PCRun( VNM);
}
void VNMachine_PCShutdown( VNMachine* VNM ){
    VNM->running =  VNMachine_halt_flag;
    REPORT("VNM Shutdown \t; exit pc value : %08b \n", VNM->pc );
}
void VNMachine_PCRun( VNMachine* VNM ){
    while( VNM-> running == VNMachine_running_flag ){
        REPORT("VNM Running \t; Current pc value : %08b \n", VNM->pc );
        VNMachine_ctrlExecute( VNM, 
                        VNMachine_ctrlDecode( VNM, 
                        VNMachine_ctrlFetch( VNM )));
    }
}


#undef VNMAC
#undef REPORT
#undef VNMACHINE_REPORT_EVERY_OPERATION
