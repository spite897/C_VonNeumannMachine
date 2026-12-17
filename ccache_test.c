#include<glib.h>
#include"fullvnm.h"

typedef struct {
    Cache* cache;
}cfixture;

void cache_setup(cfixture* cf, gconstpointer test_data G_GNUC_UNUSED){
    cf->cache = ccache_new();
    g_assert_nonnull(cf->cache);
    g_assert_nonnull(CCACHE_MISS_FLAG);
}
void cache_teardown(cfixture* cf, gconstpointer test_data G_GNUC_UNUSED){
    ccache_teardown(cf->cache);
}

void test_new(cfixture* cf, gconstpointer test_data G_GNUC_UNUSED){
    for(int i=0; i<8; i++){
        g_assert_cmpint( cf->cache->lines[i][0], ==, 0 );
        g_assert_cmpint( cf->cache->lines[i][1], ==, 0 );
    }
}
void test_writeShoot(cfixture* cf, gconstpointer test_data G_GNUC_UNUSED){
    ccache_write(cf->cache, 0, 2);
    ccache_write(cf->cache, 2, 255);
    ccache_write(cf->cache, 5, 8);
    ccache_write(cf->cache, 255, 200);
    g_assert_cmpint( *ccache_shoot(cf->cache, 0), ==, 2 );
    g_assert_cmpint( *ccache_shoot(cf->cache, 2), ==, 255 );
    g_assert_cmpint( *ccache_shoot(cf->cache, 5), ==, 8 );
    g_assert_cmpint( *ccache_shoot(cf->cache, 255), ==, 200 );
}
void test_load(cfixture* cf, gconstpointer test_data G_GNUC_UNUSED){
    FVNM_DATA_T d[8] = {255}; d[7] = 5;
    ccache_load(cf->cache, 8, d);
    g_assert_cmpint( *ccache_shoot(cf->cache, 8  ), ==, 255 );
    g_assert_cmpint( *ccache_shoot(cf->cache, 15 ), ==, 5 );

    ccache_load(cf->cache, 9, d);
    g_assert_cmpint( *ccache_shoot(cf->cache, 9  ), ==, 255 );
    g_assert_cmpint( *ccache_shoot(cf->cache, 16 ), ==, 5 );
}

int main(int argc, char** argv){
    g_test_init(&argc, &argv, NULL);
    g_test_add( "/Cache/new", cfixture , NULL,
                    cache_setup, test_new, cache_teardown);
    g_test_add( "/Cache/writeShoot", cfixture , NULL,
                    cache_setup, test_writeShoot, cache_teardown);
    g_test_add( "/Cache/load", cfixture , NULL,
                    cache_setup, test_load, cache_teardown);
    //g_test_add_func( "/Cache/cachesize", testSimp_cachesize);
    return g_test_run();
}
