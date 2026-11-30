#include <utest.h>

#include <dr/shim/omp.hpp>

UTEST(omp_shim, sanity)
{
    constexpr int n = 4;
    int lanes[n] = {};

    ASSERT_FALSE(omp_in_parallel());

#ifdef _OPENMP
    DR_OMP(parallel num_threads(n)) { lanes[omp_get_thread_num()] = 1; }

    ASSERT_TRUE(lanes[0] == 1);
    ASSERT_TRUE(lanes[1] == 1);
    ASSERT_TRUE(lanes[2] == 1);
    ASSERT_TRUE(lanes[3] == 1);

#else
    DR_OMP(parallel num_threads(4)) { lanes[omp_get_thread_num()] = 1; }

    ASSERT_TRUE(lanes[0] == 1);
    ASSERT_TRUE(lanes[1] == 0);
    ASSERT_TRUE(lanes[2] == 0);
    ASSERT_TRUE(lanes[3] == 0);

#endif
}