#ifndef SPNLCK_H_
#define SPNLCK_H_

#include <stdbool.h>

/* Portable cpu_relax() macro */
#ifdef _MSC_VER
#if defined(_M_X64) || defined(_M_IX86)
#include <immintrin.h>
#define cpu_relax() _mm_pause()
#elif defined(_M_ARM64)
#include <arm64intr.h>
#define cpu_relax() __yield()
#else
#define cpu_relax() ((void)0)
#endif
#include <windows.h>  // MSVC atomics
#else
#include <stdatomic.h>
#if defined(__x86_64__) || defined(__i386__)
#define cpu_relax() asm volatile("pause" ::: "memory")
#elif defined(__aarch64__) || defined(__arm__)
#define cpu_relax() asm volatile("yield" ::: "memory")
#else
#define cpu_relax() ((void)0)
#endif
#endif

typedef struct {
#if defined(_MSC_VER)
    volatile LONG lock;
#elif defined(__GNUC__) || defined(__clang__)
    int lock;
#else
    atomic_int lock;
#endif
} spnlck;

static inline void spnlck_init(spnlck* l) {
#if defined(_MSC_VER)
    l->lock = 0;
#elif defined(__GNUC__) || defined(__clang__)
    __atomic_store_n(&l->lock, 0, __ATOMIC_RELAXED);
#else
    atomic_store(&l->lock, 0);
#endif
}

static inline bool spnlck_try_acquire(spnlck* l) {
#if defined(_MSC_VER)
    return InterlockedCompareExchange(&l->lock, 1, 0) == 0;
#elif defined(__GNUC__) || defined(__clang__)
    int expected = 0;
    return __atomic_compare_exchange_n(&l->lock, &expected, 1,
        false, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED);
#else
    int expected = 0;
    return atomic_compare_exchange_strong(&l->lock, &expected, 1);
#endif
}

static inline void spnlck_acquire(spnlck* l) {
    while (!spnlck_try_acquire(l))
        while (
#if defined(_MSC_VER)
            l->lock
#elif defined(__GNUC__) || defined(__clang__)
            __atomic_load_n(&l->lock, __ATOMIC_RELAXED)
#else
            atomic_load(&l->lock)
#endif
            ) cpu_relax();
}

static inline void spnlck_release(spnlck* l) {
#if defined(_MSC_VER)
    InterlockedExchange(&l->lock, 0);
#elif defined(__GNUC__) || defined(__clang__)
    __atomic_store_n(&l->lock, 0, __ATOMIC_RELEASE);
#else
    atomic_store(&l->lock, 0);
#endif
}

#endif