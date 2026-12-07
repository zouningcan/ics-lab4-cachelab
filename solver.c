/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    /* TODO: Find s, E, policy and write_allocate, then report them here. */
    cache_flush();
    cache_store(0);
    int ifallocate = cache_load(0);

    int E = 0;
    for(E = 1;E <= 17;E ++){
        cache_flush();
        int stride = 1u << (b + 9);
        for(int k = 0;k < E;k++) cache_load(k * stride);
        int bk = 0;
        for(int k = 0;k < E;k++){
            if(!cache_load(k * stride)){
                E--;
                bk = 1;
                break;
            }
        }
        if(bk) break;
    }

    int s = 0;
    for(s = 1;s <= 9;s++){
        cache_flush();
        int stride = 1u << (b + s);
        for(int k = 0;k <= E;k++){
            cache_load(k * stride);
        }

        int ck = 0;

        for(int k = 0;k <= E;k++){
            if(!cache_load(k * stride)){
                ck = 1;
                break;
            }
        }
        if(ck) break;
    }
    
    int temp = 50;
    for(int _ = 1;_ <= 50;_++){
        cache_flush();
        int stride = 1u << (b + s);
        for(int k = 0;k < E;k++){
            cache_load(k * stride);
        }
        cache_load(0);
        cache_load(E * stride);
        int p = 0;
        for(int k = 0;k < E;k++){
            if(!cache_load(k * stride)){
                p = k;
                break;
            }
        }

        if(p == 0) temp++;
        else if(p == 1) temp--;
    }
    if(temp == 100){
        report(b, s, E, POLICY_FIFO, ifallocate);
    }else if(temp == 0){
        report(b, s, E, POLICY_LRU, ifallocate);
    }else{
        report(b, s, E, POLICY_RANDOM, ifallocate);
    }
    
}
