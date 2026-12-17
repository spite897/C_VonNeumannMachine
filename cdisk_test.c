#include<glib.h>
#include"fullvnm.h"

typedef struct {
    Disk* disk;
}dfixture;

void disk_setup(dfixture* df, gconstpointer test_data G_GNUC_UNUSED){
    df->disk = cdisk_new();
    g_assert_nonnull(df->disk);
}
void disk_teardown(dfixture* df, gconstpointer test_data G_GNUC_UNUSED){
    cdisk_teardown(df->disk);
}

void test_new(dfixture* df, gconstpointer test_data G_GNUC_UNUSED){
    for(int i=0; i<8; i++){
        for(int j=0; j<256; j++){
            g_assert_cmpint( df->disk->sectors[i].data[j], ==, 0 );
        }
    }
}
void test_storeload(dfixture* df, gconstpointer test_data G_GNUC_UNUSED){
    FVNM_DATA_T d1[256] = {1}, *d2;
    cdisk_store(df->disk, 0, d1);
    cdisk_store(df->disk, 1, d1);
    cdisk_store(df->disk, 2, d1);
    cdisk_store(df->disk, 3, d1);
    cdisk_store(df->disk, 4, d1);
    cdisk_store(df->disk, 5, d1);
    cdisk_store(df->disk, 6, d1);
    d1[56] = 127;
    cdisk_store(df->disk, 7, d1);
    d2 = cdisk_load( df->disk, 0 );
    g_assert_cmpint(d2[0], ==, 1);
    g_assert_cmpint(d2[8], ==, 0);
    g_assert_cmpint(d2[56], ==, 0);
    d2 = cdisk_load( df->disk, 7 );
    g_assert_cmpint(d2[56], ==, 127);
}
int main(int argc, char** argv){
    g_test_init(&argc, &argv, NULL);
    g_test_add( "/Disk/new", dfixture, NULL,
                    disk_setup, test_new, disk_teardown);
    g_test_add( "/Disk/storeload", dfixture, NULL,
                    disk_setup, test_storeload, disk_teardown);
    return g_test_run();
}
