#pragma once

#ifdef _OPENMP
#include <omp.h>

#define DR_DETAIL_OMP_PRAGMA(...) _Pragma(#__VA_ARGS__)
#define DR_OMP(...) DR_DETAIL_OMP_PRAGMA(omp __VA_ARGS__)

#else
#define DR_OMP(...)

inline int omp_get_max_threads() { return 1; }

inline int omp_in_parallel() { return 0; }

inline int omp_get_num_threads() { return 1; }

inline int omp_get_thread_num() { return 0; }

#endif
