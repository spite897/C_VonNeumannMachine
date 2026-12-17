#include<glib.h>
#include"fullvnm.h"

typedef struct {
    Memory* mem;
}mfixture;

void mem_setup(mfixture* mf, gconstpointer test_data G_GNUC_UNUSED){
    mf->mem = cmemory_new();
    g_assert_nonnull(mf->mem);
}
void mem_teardown(mfixture* mf, gconstpointer test_data G_GNUC_UNUSED){
    cmemory_teardown(mf->mem);
}

void test_new(mfixture* mf, gconstpointer test_data G_GNUC_UNUSED){
    for(int i=0; i<256; i++){
        g_assert_cmpint( mf->mem->cells[i], ==, 0 );
    }
}
void test_writeRead(mfixture* mf, gconstpointer test_data G_GNUC_UNUSED){
    cmemory_write(mf->mem, 0, 2);
    cmemory_write(mf->mem, 2, 255);
    cmemory_write(mf->mem, 5, 8);
    cmemory_write(mf->mem, 255, 200);
    g_assert_cmpint( cmemory_read(mf->mem, 0), ==, 2 );
    g_assert_cmpint( cmemory_read(mf->mem, 2), ==, 255 );
    g_assert_cmpint( cmemory_read(mf->mem, 5), ==, 8 );
    g_assert_cmpint( cmemory_read(mf->mem, 255), ==, 200 );
}
void test_loadBlock(mfixture* mf, gconstpointer test_data G_GNUC_UNUSED){
    FVNM_DATA_T d[256] = {255}; d[255] = 5;
    cmemory_loadBlock(mf->mem, d);
    g_assert_cmpint( cmemory_read(mf->mem, 0  ), ==, 255 );
    g_assert_cmpint( cmemory_read(mf->mem, 255), ==, 5 );
}

void testSimp_memorysize(){
    extern int CMEMORYSIZE;
    g_assert_cmpint( CMEMORYSIZE, ==, 256);
}

int main(int argc, char** argv){
    g_test_init(&argc, &argv, NULL);
    g_test_add( "/Memory/new", mfixture , NULL,
                    mem_setup, test_new, mem_teardown);
    g_test_add( "/Memory/writeRead", mfixture , NULL,
                    mem_setup, test_writeRead, mem_teardown);
    g_test_add( "/Memory/loadBlock", mfixture , NULL,
                    mem_setup, test_loadBlock, mem_teardown);
    g_test_add_func( "/Memory/memorysize", testSimp_memorysize);
    return g_test_run();
}
