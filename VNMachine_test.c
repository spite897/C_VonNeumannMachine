#include<glib.h>
#include"VNMachine.h"

typedef struct {
    VNMachine* vnm;
}vnmfixture;

void vnm_setup(vnmfixture* vf, gconstpointer test_data G_GNUC_UNUSED){
    vf->vnm = VNMachine_new();
    g_assert_nonnull(vf->vnm);
}

void test_new(vnmfixture* vf, gconstpointer test_data G_GNUC_UNUSED){
    uint8_t tmp;
    g_assert_true( vf->vnm->state == VNM_STATE_HALT );
    for(int i=0; i<256; i++){
        tmp = vf->vnm->memory[i];
        g_assert_true( tmp == 0 );
    }
}
void test_writeRead(vnmfixture* vf, gconstpointer test_data G_GNUC_UNUSED){
    for(int i =0; i<256; i++) VNMachine_memWrite( vf->vnm, i, i);
    for(int i =0; i<256; i++) g_assert_true(VNMachine_memRead( vf->vnm, i) == i);
}

void test_inOut(vnmfixture* vf, gconstpointer test_data G_GNUC_UNUSED){
    *(vf->vnm->input_buffer) = 2;
    VNMachine_inputToMemory(vf->vnm, 0);
    *(vf->vnm->input_buffer) = 7;
    VNMachine_inputToMemory(vf->vnm, 97);
    *(vf->vnm->input_buffer) = 255;
    VNMachine_inputToMemory(vf->vnm, 255);

    VNMachine_outputFromMemory(vf->vnm, 0);
    g_assert_true( *vf->vnm->output_buffer == 2);
    VNMachine_outputFromMemory(vf->vnm, 97);
    g_assert_true( *vf->vnm->output_buffer == 7);
    VNMachine_outputFromMemory(vf->vnm, 255);
    g_assert_true( *vf->vnm->output_buffer == 255);
}

void test_bootShutdown(vnmfixture* vf, gconstpointer test_data G_GNUC_UNUSED){
    VNMachine_memWrite( vf->vnm, 0, 255);
    VNMachine_PCBoot(vf->vnm);
}
void test_plusCalculate(vnmfixture* vf, gconstpointer test_data G_GNUC_UNUSED){
    VNMachine_memWrite( vf->vnm, 0, 1);
    VNMachine_memWrite( vf->vnm, 1, 10);
    VNMachine_memWrite( vf->vnm, 2, 2);
    VNMachine_memWrite( vf->vnm, 3, 100);
    VNMachine_memWrite( vf->vnm, 4, 3);
    VNMachine_memWrite( vf->vnm, 5, 200);
    VNMachine_memWrite( vf->vnm, 6, 255);
    VNMachine_PCBoot(vf->vnm);
    g_assert_cmpuint(VNMachine_memRead(vf->vnm,200),==,110);
    g_assert_cmpuint(vf->vnm->acc,==,110);
    g_assert_cmpuint(vf->vnm->pc,==,7);
    g_assert_false(VNMachine_isRunning(vf->vnm));
}

void vnm_teardown(vnmfixture* vf, gconstpointer test_data G_GNUC_UNUSED){
    VNMachine_free( vf-> vnm);
}

int main(int argc, char** argv){
    g_test_init(&argc, &argv, NULL);
    g_test_add( "/VNMachine/new", vnmfixture, NULL,
                    vnm_setup, test_new, vnm_teardown);
    g_test_add( "/VNMachine/mem-writeRead", vnmfixture, NULL,
                    vnm_setup, test_writeRead, vnm_teardown);
    g_test_add( "/VNMachine/inOut", vnmfixture, NULL,
                    vnm_setup, test_inOut, vnm_teardown);
    g_test_add( "/VNMachine/bootShutdown", vnmfixture, NULL,
                    vnm_setup, test_bootShutdown, vnm_teardown);
    g_test_add( "/VNMachine/plusCalculate", vnmfixture, NULL,
                    vnm_setup, test_plusCalculate, vnm_teardown);
    return g_test_run();
}
