/*
 *  Acknowledgements: this library is hugely inspired by handmade hero, gb.h,
 *  odin, the raddebugger codebase, vkrajacic's own library excerpt at BSC and
 *  Tsoding.
 *
 *  Wouldn't recommend using it because it's for my own personal use (and the
 *  code probably sucks too), so use it at your own risk.
 */

#ifndef RWLJ_H
#define RWLJ_H

#if !defined(_WIN64) && !defined(__x86_64__) && !defined(__64BIT__)
#error 32bit is not supported
#endif

#ifdef __linux__
#define RWLJ_OS_LINUX 1
#elif defined(_WIN64)
#define RWLJ_OS_WINDOWS 1
#else
#error This operating system is not supported
#endif

#ifdef RWLJ_OS_LINUX
// Linux headers
#ifdef __SSE2__
#include <emmintrin.h>
#endif

#include <arpa/inet.h>
#include <bits/time.h>
#include <endian.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <memory.h>
#include <stdarg.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#define _GNU_SOURCE
#elif defined(RWLJ_OS_WINDOWS)
// Windows headers
#include <intrin.h>
#include <malloc.h>
#include <memory.h>
#include <stdarg.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <time.h>

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#define WIN32_MEAN_AND_LEAN
#define VC_EXTRALEAN
#include <windows.h>
#undef NOMINMAX
#undef WIN32_LEAN_AND_MEAN
#undef WIN32_MEAN_AND_LEAN
#undef VC_EXTRALEAN

#include <Ws2tcpip.h>
#include <winsock2.h>
#endif

// TODO: pthreads / windows.h (?)

/*
 *
 *  DECLARATION
 *
 */

/*
 *  Types, Utility Functions and Macros
 */

#if defined(__clang__) || defined(__GNUC__)
#define RWLJ_PRINTF_ARGS(num) __attribute__((format(printf, num, ((num) + 1))))
#else
#define RWLJ_PRINTF_ARGS(num)
#endif

#define global     static
#define internal   static
#define persistent static
#define read_only  static const

#define rwlj_concat(x, y)  x##y
#define rwlj_concat_(x, y) x##_##y

#define RWLJ_LINE     __LINE__
#define RWLJ_FUNCTION __func__
#define RWLJ_FILE     __FILE__
#define RWLJ_COUNTER  (__COUNTER__ + 1)

#define rwlj_static_assert(cond, msg) _Static_assert(cond, msg)

#ifdef RWLJ_OS_LINUX
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
#elif defined(RWLJ_OS_WINDOWS)
typedef signed __int8 i8;
typedef unsigned __int8 u8;
typedef signed __int16 i16;
typedef unsigned __int16 u16;
typedef signed __int32 i32;
typedef unsigned __int32 u32;
typedef signed __int64 i64;
typedef unsigned __int64 u64;
#endif

rwlj_static_assert(sizeof(u8) == sizeof(i8), "i8 and u8 size mismatch");
rwlj_static_assert(sizeof(u16) == sizeof(i16), "i16 and u16 size mismatch");
rwlj_static_assert(sizeof(u32) == sizeof(i32), "i32 and u32 size mismatch");
rwlj_static_assert(sizeof(u64) == sizeof(i64), "i64 and u64 size mismatch");

rwlj_static_assert(sizeof(i8) == 1, "i8 is not a byte");
rwlj_static_assert(sizeof(i16) == 2, "i16 is not 2 bytes");
rwlj_static_assert(sizeof(i32) == 4, "i32 is not 4 bytes");
rwlj_static_assert(sizeof(i64) == 8, "i64 is not 8 bytes");

typedef intptr_t intptr;
typedef uintptr_t uintptr;
typedef ptrdiff_t ptrdiff;
typedef ptrdiff isize;
typedef size_t usize;

rwlj_static_assert(
    sizeof(usize) == sizeof(isize),
    "isize and usize size mismatch"
);

typedef bool b8;
typedef i16 b16;
typedef i32 b32;
typedef i64 b64;
typedef isize bsize;

typedef float f32;
typedef double f64;

rwlj_static_assert(sizeof(f32) == 4, "f32 is not 4 bytes");
rwlj_static_assert(sizeof(f64) == 8, "f64 is not 8 bytes");

#define RWLJ_U8_MIN 0u
#define RWLJ_U8_MAX 0xffu
#define RWLJ_I8_MIN (-0x7f - 1)
#define RWLJ_I8_MAX 0x7f

#define RWLJ_U16_MIN 0u
#define RWLJ_U16_MAX 0xffffu
#define RWLJ_I16_MIN (-0x7fff - 1)
#define RWLJ_I16_MAX 0x7fff

#define RWLJ_U32_MIN 0u
#define RWLJ_U32_MAX 0xffffffffu
#define RWLJ_I32_MIN (-0x7fffffff - 1)
#define RWLJ_I32_MAX 0x7fffffff

#define RWLJ_U64_MIN 0ull
#define RWLJ_U64_MAX 0xffffffffffffffffull
#define RWLJ_I64_MIN (-0x7fffffffffffffffll - 1)
#define RWLJ_I64_MAX 0x7fffffffffffffffll

#define RWLJ_F32_MAX 3.40282347e+38F
#define RWLJ_F32_MIN 1.17549435e-38F

#define RWLJ_F64_MIN 2.2250738585072014e-308
#define RWLJ_F64_MAX 1.7976931348623158e+308

#define cast(T) (T)

// Can't have shit in Detroit
// #define transmute(x, T) *(T *)&x

#define transmute(x, from_T, to_T)                                             \
    ((union {                                                                  \
        from_T a;                                                              \
        to_T b;                                                                \
    }){ x })                                                                   \
        .b

#ifdef _MSC_VER
#define RWLJ_TRAP() __debugbreak()
#else
#define RWLJ_TRAP() __builtin_trap()
#endif

#define rwlj_size_of(x) (isize)(sizeof(x))

#define RWLJ_WORD_SIZE rwlj_size_of(void *)

#define rwlj_size_of_bits(x)      (rwlj_size_of(x) * RWLJ_WORD_SIZE)
#define rwlj_count_of(a)          (rwlj_size_of(a) / rwlj_size_of(0 [a]))
#define rwlj_offset_of(T, member) ((isize) & (((T *)0)->member))
#define rwlj_align_of(T)                                                       \
    ((isize)rwlj_offset_of(                                                    \
        struct {                                                               \
            char c;                                                            \
            T member;                                                          \
        },                                                                     \
        member                                                                 \
    ))
#define rwlj_container_of(T, object, member)                                   \
    (void *)((intptr)(object) - rwlj_offset_of(T, member))

#define rwlj_no_op()     ((void)0)
#define rwlj_unused(var) ((void)sizeof(var))

#ifdef RWLJ_DISABLE_ASSERT
#define rwlj_debug_print(...) rwlj_no_op()

#define rwlj_debug_printf(...) rwlj_no_op()

#define rwlj_assert(cond) rwlj_no_op()

#define rwlj_assert_msg(cond, ...) rwlj_no_op()

#define rwlj_panic(...) rwlj_no_op()

#define rwlj_not_implemented() rwlj_no_op()
#else // RWLJ_DISABLE_ASSERT
#define rwlj_debug_print(...) rwlj_eprintln(__VA_ARGS__)

#define rwlj_debug_printf(...) rwlj_eprintfln(__VA_ARGS__)

#define rwlj_assert(cond)                                                      \
    do {                                                                       \
        if (cond) {                                                            \
            break;                                                             \
        }                                                                      \
                                                                               \
        rwlj_debug_printf(                                                     \
            "Assertion failure at %s:%d:%s()",                                 \
            RWLJ_FILE,                                                         \
            RWLJ_LINE,                                                         \
            RWLJ_FUNCTION                                                      \
        );                                                                     \
        RWLJ_TRAP();                                                           \
    } while (false)

#define rwlj_assert_msg(cond, ...)                                             \
    do {                                                                       \
        if (cond) {                                                            \
            break;                                                             \
        }                                                                      \
                                                                               \
        rwlj_debug_printf(__VA_ARGS__);                                        \
        RWLJ_TRAP();                                                           \
    } while (false)

#define rwlj_panic(...) rwlj_assert_msg(false, __VA_ARGS__)

#define rwlj_not_implemented()                                                 \
    rwlj_panic(                                                                \
        "Not implemented: %s:%d:%s()", RWLJ_FILE, RWLJ_LINE, RWLJ_FUNCTION     \
    )
#endif // RWLJ_DISABLE_ASSERT

#define rwlj_bit(n) (1ull << n)
#define rwlj_kb(n)  (cast(usize) n << 10)
#define rwlj_mb(n)  (cast(usize) n << 20)
#define rwlj_gb(n)  (cast(usize) n << 30)

#define rwlj_swap(T, x, y)                                                     \
    do {                                                                       \
        T __temp = (x);                                                        \
        (x) = (y);                                                             \
        (y) = __temp;                                                          \
    } while (false)

#define rwlj_max(x, y)               (x > y ? x : y)
#define rwlj_min(x, y)               (x < y ? x : y)
#define rwlj_clamp(x, min, max)      (rwlj_max(rwlj_min(x, max), min))
#define rwlj_is_between(x, min, max) ((min) <= (x) && (x) <= (max))

#define GENERIC_RANGE(T, name)                                                 \
    typedef struct rwlj_concat_(rwljRange, name) {                             \
        T min;                                                                 \
        T max;                                                                 \
    } rwlj_concat_(rwljRange, name)
GENERIC_RANGE(u8, U8);
GENERIC_RANGE(u16, U16);
GENERIC_RANGE(u32, U32);
GENERIC_RANGE(u64, U64);
GENERIC_RANGE(usize, Usize);
GENERIC_RANGE(i8, I8);
GENERIC_RANGE(i16, I16);
GENERIC_RANGE(i32, I32);
GENERIC_RANGE(i64, I64);
GENERIC_RANGE(isize, Isize);

#define rwlj_align_pow2(x, align) (((x) + (align) - 1) & (~((align) - 1)))
#define rwlj_is_pow2(x)           ((x) && ((x) & ((x) - 1)) == 0)

#define rwlj_is_space(c)                                                       \
    (c == ' ' || c == '\f' || c == '\n' || c == '\r' || c == '\t' || c == '\v')
#define rwlj_is_upper(c)        (c >= 'A' && c <= 'Z')
#define rwlj_is_lower(c)        (c >= 'a' && c <= 'z')
#define rwlj_to_upper(c)        (rwlj_is_lower(c) ? (c) - 32 : c)
#define rwlj_to_lower(c)        (rwlj_is_upper(c) ? (c) + 32 : c)
#define rwlj_is_alpha(c)        (rwlj_is_upper(c) || rwlj_is_lower(c))
#define rwlj_is_digit(c)        (c >= '0' && c <= '9')
#define rwlj_is_alphanumeric(c) (rwlj_is_alpha(c) || rwlj_is_digit(c))
#define rwlj_is_digit_hex(c)                                                   \
    (rwlj_is_digit(c) || (rwlj_to_upper(c) >= 'A' && rwlj_to_upper(c) <= 'F'))

#define rwlj_defer_loop(begin, end)                                            \
    for (isize __i__ = ((begin), 0); __i__ != 1; __i__ += 1, (end))

/*
 *  Math
 */

#define rwlj_abs(x) (x >= 0 ? x : -(x))

#define rwlj_truncate(x) (cast(i64) x)
#define rwlj_floor(x)    (rwlj_truncate(x > 0.0f ? x : (x) - 1.0f))
#define rwlj_ceil(x)     (rwlj_truncate(x < 0.0f ? x : (x) + 1.0f))
#define rwlj_round(x)                                                          \
    (x >= 0.0f ? rwlj_ceil((x) - 0.5f) : rwlj_floor((x) + 0.5f))

#define RWLJ_F32_SHIFT (32 - 9)
#define RWLJ_F32_MASK  0xffll
#define RWLJ_F32_BIAS  0x7fll

#define RWLJ_F64_SHIFT (64 - 12)
#define RWLJ_F64_MASK  0x7ffll
#define RWLJ_F64_BIAS  0x3ffll

enum rwljFloat_Class {
    RWLJ_FLOAT_CLASS_NORMAL,
    RWLJ_FLOAT_CLASS_SUBNORMAL,
    RWLJ_FLOAT_CLASS_INFINITY,
    RWLJ_FLOAT_CLASS_NAN,
};
typedef isize rwljFloat_Class;

bsize rwlj_is_inf(f64 f);
bool rwlj_is_nan(f64 f);
bool rwlj_is_subnormal(f64 f);
rwljFloat_Class rwlj_classify(f64 f);

/*
 *  Memory
 */

#define rwlj_memory_compare(a, b, size)  memcmp(a, b, size)
#define rwlj_memory_copy(dst, src, size) memcpy(dst, src, size)
#define rwlj_memory_move(dst, src, size) memmove(dst, src, size)
#define rwlj_memory_set(mem, byte, size) memset(mem, byte, size)
void *rwlj_memory_swap(void *a, void *b, usize size);
#define rwlj_memory_zero(mem, size) rwlj_memory_set(mem, 0, size)

/*
 *  Atomics
 */

#define rwljAtomic _Atomic

enum rwljMemoryOrder {
    RWLJ_MEMORY_ORDER_RELAXED = memory_order_relaxed,
    RWLJ_MEMORY_ORDER_CONSUME = memory_order_consume,
    RWLJ_MEMORY_ORDER_ACQUIRE = memory_order_acquire,
    RWLJ_MEMORY_ORDER_RELEASE = memory_order_release,
    RWLJ_MEMORY_ORDER_ACQUIRE_RELEASE = memory_order_acq_rel,
    RWLJ_MEMORY_ORDER_SEQUENTIALLY_CONSISTENT = memory_order_seq_cst,
};
typedef i32 rwljMemoryOrder;

#define rwlj_atomic_init(atomic, desired) atomic_init(atomic, desired)

#define rwlj_atomic_is_lock_free(atomic) atomic_is_lock_free(atomic)

#define rwlj_atomic_store(atomic, desired) atomic_store(atomic, desired)
#define rwlj_atomic_store_explicit(atomic, desired, order)                     \
    atomic_store_explicit(atomic, desired, order)

#define rwlj_atomic_load(atomic) atomic_load(atomic)
#define rwlj_atomic_load_explicit(atomic, order)                               \
    atomic_load_explicit(atomic, order)

#define rwlj_atomic_add(atomic, var) atomic_fetch_add(atomic, var)
#define rwlj_atomic_add_explicit(atomic, var, order)                           \
    atomic_fetch_add_explicit(atomic, var, order)

#define rwlj_atomic_sub(atomic, var) atomic_fetch_sub(atomic, var)
#define rwlj_atomic_sub_explicit(atomic, var, order)                           \
    atomic_fetch_sub_explicit(atomic, var, order)

#define rwlj_atomic_and(atomic, var) atomic_fetch_and(atomic, var)
#define rwlj_atomic_and_explicit(atomic, var, order)                           \
    atomic_fetch_and_explicit(atomic, var, order)

#define rwlj_atomic_or(atomic, var) atomic_fetch_or(atomic, var)
#define rwlj_atomic_or_explicit(atomic, var, order)                            \
    atomic_fetch_or_explicit(atomic, var, order)

#define rwlj_atomic_xor(atomic, var) atomic_fetch_xor(atomic, var)
#define rwlj_atomic_xor_explicit(atomic, var, order)                           \
    atomic_fetch_xor_explicit(atomic, var, order)

#define rwlj_atomic_exchange(atomic, desired) atomic_exchange(atomic, desired)
#define rwlj_atomic_exchange_explicit(atomic, desired, order)                  \
    atomic_exchange_explicit(atomic, desired, order)

#define rwlj_atomic_compare_exchange_strong(atomic, expected, desired)         \
    atomic_compare_exchange_strong(atomic, expected)
#define rwlj_atomic_compare_exchange_strong_explicit(                          \
    atomic, expected, desired, order_success, order_fail                       \
)                                                                              \
    atomic_compare_exchange_strong_explicit(                                   \
        atomic, expected, order_success, order_fail                            \
    )

#define rwlj_atomic_compare_exchange_weak(atomic, expected, desired)           \
    atomic_compare_exchange_weak(atomic, expected)
#define rwlj_atomic_compare_exchange_weak_explicit(                            \
    atomic, expected, desired, order_success, order_fail                       \
)                                                                              \
    atomic_compare_exchange_weak_explicit(                                     \
        atomic, expected, order_success, order_fail                            \
    )

#define rwlj_atomic_thread_fence(order) atomic_thread_fence(order)

#define rwlj_atomic_signal_fence(order) atomic_signal_fence(order)

/*
 *  Virtual Memory Allocation
 */

usize rwlj_virtual_memory_page_size(void);
void *rwlj_virtual_memory_reserve(usize size);
void *rwlj_virtual_memory_commit(void *mem, usize size);
void rwlj_virtual_memory_decommit(void *mem, usize size);
void rwlj_virtual_memory_free(void *mem, usize size);

typedef struct rwljMemory_Buffer {
    usize total_size;
    usize reserve_size;
    usize commit_size;
    usize committed;
    usize used;
    struct rwljMemory_Buffer *prev;
} rwljMemory_Buffer;
#define RWLJ_MEMORY_BUFFER_HEADER rwlj_size_of(rwljMemory_Buffer)

rwljMemory_Buffer *
rwlj_memory_buffer_new(usize reserve_size, usize commit_size, usize alignment);
void *
rwlj_memory_buffer_alloc(rwljMemory_Buffer *m, usize size, usize alignment);
void rwlj_memory_buffer_free(rwljMemory_Buffer *m);

/*
 *  Memory Allocators
 */

/* allocator interface */

// TODO: Allocation error codes
enum rwljAllocation_Error {
    RWLJ_ALLOCATION_ERROR_NONE = 0,
};
typedef isize rwljAllocation_Error;

enum rwljAllocation_Type {
    RWLJ_ALLOCATION_TYPE_ALLOC,
    RWLJ_ALLOCATION_TYPE_RESIZE,
    RWLJ_ALLOCATION_TYPE_FREE,
    RWLJ_ALLOCATION_TYPE_FREE_ALL,
};
typedef isize rwljAllocation_Type;

#define RWLJ_ALLOCATOR_PROC(proc)                                              \
    void *proc(                                                                \
        void *allocator_data,                                                  \
        rwljAllocation_Type type,                                              \
        usize size,                                                            \
        usize alignment,                                                       \
        void *old_mem,                                                         \
        usize old_size                                                         \
    )
typedef RWLJ_ALLOCATOR_PROC(rwljAllocator_Proc);

typedef struct rwljAllocator {
    void *data;
    rwljAllocator_Proc *proc;
} rwljAllocator;

enum rwljAllocator_Kind {
    RWLJ_ALLOCATOR_KIND_UNKNOWN,
    RWLJ_ALLOCATOR_KIND_ARENA,
    RWLJ_ALLOCATOR_KIND_HEAP,
};
typedef isize rwljAllocator_Kind;

rwljAllocator_Kind rwlj_allocator_info(rwljAllocator alloc);
void *rwlj_alloc_aligned(rwljAllocator alloc, usize size, usize alignment);
void *rwlj_alloc(rwljAllocator alloc, usize size);
#define rwlj_alloc_slice(alloc, len, item_T)                                   \
    { rwlj_alloc((alloc), cast(usize)((len) * rwlj_size_of(item_T))), (len) }
void *rwlj_resize_aligned(
    rwljAllocator alloc,
    void *old_mem,
    usize old_size,
    usize new_size,
    usize alignment
);
void *
rwlj_resize(rwljAllocator alloc, void *old_mem, usize old_size, usize new_size);
void rwlj_free(rwljAllocator alloc, void *mem);
void rwlj_free_all(rwljAllocator alloc);

/* arena */

#define RWLJ_DEFAULT_ALIGNMENT RWLJ_WORD_SIZE

enum rwljArena_Kind {
    RWLJ_ARENA_STATIC,
    RWLJ_ARENA_GROWING,
    RWLJ_ARENA_BUFFER,
};
typedef isize rwljArena_Kind;

typedef struct rwljArena {
    rwljArena_Kind kind;
    rwljMemory_Buffer *buf;
    usize min_reserve;
    usize min_commit;
    usize total_used;
} rwljArena;

#define RWLJ_DEFAULT_ARENA_STATIC_RESERVE_SIZE  rwlj_gb(1)
#define RWLJ_DEFAULT_ARENA_STATIC_COMMIT_SIZE   rwlj_mb(2)
#define RWLJ_DEFAULT_ARENA_GROWING_RESERVE_SIZE rwlj_mb(8)
#define RWLJ_DEFAULT_ARENA_GROWING_COMMIT_SIZE  rwlj_mb(2)

struct rwljArena_Opts {
    usize alignment;
    usize reserve_size;
    usize commit_size;
};
void __rwlj_arena_init_opts(
    rwljArena *arena,
    rwljArena_Kind kind,
    struct rwljArena_Opts opts
);
#define rwlj_arena_init_growing(arena, ...)                                    \
    __rwlj_arena_init_opts(                                                    \
        (arena),                                                               \
        RWLJ_ARENA_GROWING,                                                    \
        (struct rwljArena_Opts){ .alignment = RWLJ_DEFAULT_ALIGNMENT,          \
                                 __VA_ARGS__ }                                 \
    )
#define rwlj_arena_init_static(arena, ...)                                     \
    __rwlj_arena_init_opts(                                                    \
        (arena),                                                               \
        RWLJ_ARENA_STATIC,                                                     \
        (struct rwljArena_Opts){ .alignment = RWLJ_DEFAULT_ALIGNMENT,          \
                                 __VA_ARGS__ }                                 \
    )

void
rwlj_arena_init_buffer(rwljArena *arena, void *backing_buf, usize buf_size);

RWLJ_ALLOCATOR_PROC(rwlj_arena_allocator_proc);

rwljAllocator rwlj_arena_allocator(rwljArena *arena);

void *rwlj_arena_alloc_aligned(rwljArena *arena, usize size, usize alignment);
void *rwlj_arena_alloc(rwljArena *arena, usize size);

#define rwlj_arena_alloc_slice(arena, len, item_T)                             \
    { rwlj_arena_alloc((arena), cast(usize)((len) * rwlj_size_of(item_T))),    \
      (len) }

void *rwlj_arena_resize_aligned(
    rwljArena *arena,
    void *old_mem,
    usize old_size,
    usize new_size,
    usize alignment
);
void *rwlj_arena_resize(
    rwljArena *arena,
    void *old_mem,
    usize old_size,
    usize new_size
);

void rwlj_arena_free_all(rwljArena *arena);
void rwlj_arena_destroy(rwljArena *arena);

typedef struct rwljArena_Temp {
    rwljArena *arena;
    rwljMemory_Buffer *buf;
    usize used;
    usize total_used;
} rwljArena_Temp;

rwljArena_Temp rwlj_arena_temp_begin(rwljArena *arena);
void rwlj_arena_temp_end(rwljArena_Temp arena_temp);

/* heap */

RWLJ_ALLOCATOR_PROC(rwlj_heap_allocator_proc);

rwljAllocator rwlj_heap_allocator(void);

/*
 *  Data Structures
 */

/* slices and dynamic arrays */

enum rwljArray_Kind {
    RWLJ_ARRAY_GROWING,
    RWLJ_ARRAY_FIXED,
};
typedef isize rwljArray_Kind;

#define GENERIC_ARRAY(T, name)                                                 \
    typedef struct rwlj_concat_(rwljArray, name) {                             \
        T *data;                                                               \
        isize len;                                                             \
        isize capacity;                                                        \
        rwljArray_Kind kind;                                                   \
        rwljAllocator alloc;                                                   \
        usize item_size;                                                       \
    } rwlj_concat_(rwljArray, name);                                           \
    typedef struct rwlj_concat_(rwljSlice, name) {                             \
        T *data;                                                               \
        isize len;                                                             \
    } rwlj_concat_(rwljSlice, name)
GENERIC_ARRAY(char, Char);
GENERIC_ARRAY(i8, I8);
GENERIC_ARRAY(i16, I16);
GENERIC_ARRAY(i32, I32);
GENERIC_ARRAY(i64, I64);
GENERIC_ARRAY(isize, Isize);
GENERIC_ARRAY(u8, U8);
GENERIC_ARRAY(u16, U16);
GENERIC_ARRAY(u32, U32);
GENERIC_ARRAY(u64, U64);
GENERIC_ARRAY(usize, Usize);
GENERIC_ARRAY(f32, F32);
GENERIC_ARRAY(f64, F64);
GENERIC_ARRAY(bool, Bool);
GENERIC_ARRAY(b8, B8);
GENERIC_ARRAY(b16, B16);
GENERIC_ARRAY(b32, B32);
GENERIC_ARRAY(b64, B64);
GENERIC_ARRAY(bsize, Bsize);
GENERIC_ARRAY(void, Void);

#define rwlj_slice_from_ptr(ptr, start, end)                                   \
    { &(ptr)[start], rwlj_max((end) - (start), 0) }
#define rwlj_slice(slice, start, end)                                          \
    rwlj_slice_from_ptr((slice)->data, (start), (end))

#define rwlj_slice_from_buf(buf) rwlj_slice_from_ptr(buf, 0, rwlj_count_of(buf))
#define rwlj_slice_from_array(array, start, end)                               \
    rwlj_slice_from_ptr(                                                       \
        (array)->data, (start), ((end) < (array)->len ? (end) : (array)->len)  \
    )

#define rwlj_slice_from_string(string, start, end)                             \
    cast(rwljSlice_U8) rwlj_slice_from_ptr(                                    \
        cast(u8 *)(string)->data,                                              \
        (start),                                                               \
        ((end) < (string)->len ? (end) : (string)->len)                        \
    )
#define rwlj_slice_from_string16(string, start, end)                           \
    cast(rwljSlice_U16) rwlj_slice_from_ptr(                                   \
        cast(u16 *)(string)->data,                                             \
        (start),                                                               \
        ((end) < (string)->len ? (end) : (string)->len)                        \
    )
#define rwlj_slice_from_string_builder(sb, start, end)                         \
    cast(rwljSlice_U8) rwlj_slice_from_ptr(                                    \
        cast(u8 *)(sb)->buf,                                                   \
        (start),                                                               \
        ((end) < (sb)->capacity ? (end) : (sb)->capacity)                      \
    )

#define rwlj_slice_get(slice, index)                                           \
    (index >= 0 && index < (slice)->len ? (slice)->data[index] : 0)
#define rwlj_slice_get_struct(item_T, slice, index)                            \
    (index >= 0 && index < (slice)->len ? (slice)->data[index] : (item_T){ 0 })

#define rwlj_slice_set(slice, index, value)                                    \
    (index >= 0 && index < (slice)->len                                        \
         ? ((slice)->data[index] = (value), true)                              \
         : false)

#define rwlj_slice_reverse(slice, item_T)                                      \
    do {                                                                       \
        for (isize __i = 0; __i < (slice)->len / 2; __i += 1) {                \
            rwlj_swap(                                                         \
                item_T,                                                        \
                (slice)->data[__i],                                            \
                (slice)->data[((slice)->len - __i - 1)]                        \
            );                                                                 \
        }                                                                      \
    } while (false)

#define rwlj_slice_clear(slice)                                                \
    do {                                                                       \
        rwlj_memory_zero(                                                      \
            &(slice)->data[0],                                                 \
            cast(usize)((slice)->len * rwlj_size_of((slice)->data[0]))         \
        );                                                                     \
    } while (false)

#define RWLJ_GROW_FORMULA(capacity) (8 + (capacity) * 2)

#define rwlj_array_init_reserve_with_kind(                                     \
    array, len_, capacity_, kind_, allocator                                   \
)                                                                              \
    do {                                                                       \
        (array)->alloc = (allocator);                                          \
        (array)->len = len_;                                                   \
        (array)->capacity = (capacity_);                                       \
        (array)->kind = (kind_);                                               \
        (array)->item_size = rwlj_size_of((array)->data[0]);                   \
        (array)->data = rwlj_alloc(                                            \
            (array)->alloc, cast(usize)(array)->capacity * (array)->item_size  \
        );                                                                     \
    } while (false)

#define rwlj_array_init_dynamic(array, allocator)                              \
    rwlj_array_init_reserve_with_kind(                                         \
        array, 0, RWLJ_GROW_FORMULA(0), RWLJ_ARRAY_GROWING, allocator          \
    )

#define rwlj_array_init_dynamic_reserve(array, capacity, allocator)            \
    rwlj_array_init_reserve_with_kind(                                         \
        array, 0, capacity, RWLJ_ARRAY_GROWING, allocator                      \
    )

#define rwlj_array_init_dynamic_reserve_len(array, capacity, len, allocator)   \
    rwlj_array_init_reserve_with_kind(                                         \
        array, len, capacity, RWLJ_ARRAY_GROWING, allocator                    \
    )

#define rwlj_array_init_fixed(array, fixed_array)                              \
    do {                                                                       \
        (array)->alloc = cast(rwljAllocator){ 0 };                             \
        (array)->len = 0;                                                      \
        (array)->capacity = rwlj_count_of(fixed_array);                        \
        (array)->kind = RWLJ_ARRAY_FIXED;                                      \
        (array)->item_size = rwlj_size_of((array)->data[0]);                   \
        (array)->data = (fixed_array);                                         \
    } while (false)

#define rwlj_array_init_fixed_from_slice(array, slice)                         \
    do {                                                                       \
        (array)->alloc = cast(rwljAllocator){ 0 };                             \
        (array)->len = 0;                                                      \
        (array)->capacity = (slice)->len;                                      \
        (array)->kind = RWLJ_ARRAY_FIXED;                                      \
        (array)->item_size = rwlj_size_of((array)->data[0]);                   \
        (array)->data = (slice)->data;                                         \
    } while (false)

#define rwlj_array_get(array, index) rwlj_slice_get(array, index)
#define rwlj_array_get_struct(item_T, array, index)                            \
    rwlj_slice_get_struct(item_T, array, index)

#define rwlj_array_set(array, index, value) rwlj_slice_set(array, index, value)

bool __rwlj_array_resize(rwljArray_I64 *array, isize new_capacity);

#define rwlj_array_resize(array, new_capacity)                                 \
    __rwlj_array_resize((rwljArray_I64 *)array, new_capacity)

#define rwlj_array_grow(array)                                                 \
    rwlj_array_resize(array, RWLJ_GROW_FORMULA((array)->capacity))

#define rwlj_array_reserve(array, new_capacity)                                \
    rwlj_array_resize(                                                         \
        array, new_capacity > (array)->capacity ? new_capacity : 0             \
    )

#define rwlj_array_shrink(array) rwlj_array_resize(array, (array)->len)

// Abusing short circuit to resize array (while also being an expression,
// that's the important part)
// Checks to see if the array is a growing one and has enough capacity or
// can be grown
#define rwlj_array_append(array, value)                                        \
    ((((array)->kind == RWLJ_ARRAY_GROWING &&                                  \
       (array)->len < (array)->capacity) ||                                    \
      rwlj_array_grow(array)) ||                                               \
             ((array)->kind == RWLJ_ARRAY_FIXED &&                             \
              (array)->len < (array)->capacity)                                \
         ? ((array)->data[((array)->len)] = (value), (array)->len += 1, true)  \
         : false)

#define rwlj_array_insert(array, index, value)                                 \
    ((((array)->kind == RWLJ_ARRAY_GROWING &&                                  \
       (array)->len < (array)->capacity) ||                                    \
      rwlj_array_grow(array)) ||                                               \
             ((array)->kind == RWLJ_ARRAY_FIXED &&                             \
              (array)->len < (array)->capacity)                                \
         ? (rwlj_memory_move(                                                  \
                &(array)->data[(index) + 1],                                   \
                &(array)->data[index],                                         \
                (cast(usize)(array)->len * (array)->item_size)                 \
            ),                                                                 \
            (array)->data[index] = (value),                                    \
            ((array)->len += 1),                                               \
            true)                                                              \
         : false)

#define rwlj_array_pop_nil(array, nil)                                         \
    ((array)->len > 0 ? ((array)->len -= 1, (array)->data[(array)->len]) : nil)

#define rwlj_array_pop(array) rwlj_array_pop_nil(array, 0)

#define rwlj_array_remove_unordered(array, index)                              \
    do {                                                                       \
        if (index == (array)->len - 1) {                                       \
            (array)->len -= 1;                                                 \
        }                                                                      \
                                                                               \
        if (index < (array)->len && index >= 0 && (array)->len > 0) {          \
            (array)->len -= 1;                                                 \
            (array)->data[index] = (array)->data[(array)->len];                \
        }                                                                      \
    } while (false)

#define rwlj_array_remove_ordered(array, index)                                \
    do {                                                                       \
        if (index == (array)->len - 1) {                                       \
            (array)->len -= 1;                                                 \
        }                                                                      \
                                                                               \
        if (index < (array)->len && index >= 0 && (array)->len > 0) {          \
            (array)->data[index] = (array)->data[(index) + 1];                 \
            rwlj_memory_move(                                                  \
                &(array)->data[index],                                         \
                &(array)->data[(index) + 1],                                   \
                cast(usize)((array)->len - (index)) * (array)->item_size       \
                                                                               \
            );                                                                 \
            (array)->len -= 1;                                                 \
        }                                                                      \
    } while (false)

/* hashmaps */

// hashing

#define RWLJ_MURMUR_DEFAULT_SEED 0x9747b28c

u64 rwlj_murmur_hash_64_seed(void const *data_, usize size, u64 seed);
u64 rwlj_murmur_hash_64(void const *data, usize size);

// I LOVE MACROS

#define RWLJ_MAP_LOAD_FACTOR 0.75

#define rwlj_map_concat_value(T, Type_Name)   T##_##Type_Name##_Value
#define rwlj_map_concat_key(T, Type_Name)     T##_##Type_Name##_Key
#define rwlj_map_proc_concat(type_name, proc) rwlj_map_##type_name##_##proc

// TODO: Support double arenas

// Snatched from Tsoding's map
enum rwljMap_Proc_Op {
    RWLJ_MAP_PROC_OP_HASH,
    RWLJ_MAP_PROC_OP_COMPARE,
};
typedef isize rwljMap_Proc_Op;

#define RWLJ_MAP_PROC(proc)                                                    \
    u64 proc(rwljMap_Proc_Op op, void const *a, void const *b, usize size)
typedef RWLJ_MAP_PROC(rwljMap_Proc);

// Default key hashing/comparison procedures
RWLJ_MAP_PROC(rwlj_map_proc_mem);
RWLJ_MAP_PROC(rwlj_map_proc_string);
RWLJ_MAP_PROC(rwlj_map_proc_cstring);

#define GENERIC_MAP(Key_T, Value_T, Type_Name, type_name)                      \
    typedef struct rwlj_concat_(rwljEntry, Type_Name) {                        \
        u64 hash;                                                              \
        isize next;                                                            \
        Key_T key;                                                             \
        Value_T value;                                                         \
    } rwlj_concat_(rwljEntry, Type_Name);                                      \
                                                                               \
    GENERIC_ARRAY(                                                             \
        rwlj_concat_(rwljEntry, Type_Name), rwlj_concat_(Entry, Type_Name)     \
    );                                                                         \
                                                                               \
    typedef struct rwlj_concat_(rwljMap, Type_Name) {                          \
        rwljAllocator allocator;                                               \
        isize capacity;                                                        \
        rwljSlice_Isize hashes;                                                \
        rwljMap_Proc *proc;                                                    \
        rwlj_concat_(rwljArray_Entry, Type_Name) entries;                      \
    } rwlj_concat_(rwljMap, Type_Name);                                        \
                                                                               \
    bool rwlj_map_proc_concat(type_name, init)(                                \
        rwlj_concat_(rwljMap, Type_Name) * map,                                \
        rwljMap_Proc * proc,                                                   \
        rwljAllocator alloc                                                    \
    );                                                                         \
    bool rwlj_map_proc_concat(type_name, init_reserve)(                        \
        rwlj_concat_(rwljMap, Type_Name) * map,                                \
        isize capacity,                                                        \
        rwljMap_Proc * proc,                                                   \
        rwljAllocator alloc                                                    \
    );                                                                         \
    bool rwlj_map_proc_concat(type_name, alloc)(                               \
        rwlj_concat_(rwljMap, Type_Name) * map, isize capacity                 \
    );                                                                         \
    bool rwlj_map_proc_concat(type_name, reserve)(                             \
        rwlj_concat_(rwljMap, Type_Name) * map, isize new_capacity             \
    );                                                                         \
    bool rwlj_map_proc_concat(type_name, grow)(                                \
        rwlj_concat_(rwljMap, Type_Name) * map                                 \
    );                                                                         \
    bool rwlj_map_proc_concat(type_name, is_full)(                             \
        rwlj_concat_(rwljMap, Type_Name) * map                                 \
    );                                                                         \
    bool rwlj_map_proc_concat(type_name, set)(                                 \
        rwlj_concat_(rwljMap, Type_Name) * map, Key_T key, Value_T value       \
    );                                                                         \
    Value_T *rwlj_map_proc_concat(type_name, get_ptr)(                         \
        rwlj_concat_(rwljMap, Type_Name) * map, Key_T key, bool *ok            \
    );                                                                         \
    Value_T rwlj_map_proc_concat(type_name, get)(                              \
        rwlj_concat_(rwljMap, Type_Name) * map, Key_T key, bool *ok            \
    );                                                                         \
    void rwlj_map_proc_concat(type_name, rehash)(                              \
        rwlj_concat_(rwljMap, Type_Name) * new,                                \
        rwlj_concat_(rwljMap, Type_Name) * old                                 \
    );                                                                         \
                                                                               \
    bool rwlj_map_proc_concat(type_name, init)(                                \
        rwlj_concat_(rwljMap, Type_Name) * map,                                \
        rwljMap_Proc * proc,                                                   \
        rwljAllocator alloc                                                    \
    )                                                                          \
    {                                                                          \
        isize capacity = RWLJ_GROW_FORMULA(0);                                 \
        return rwlj_map_proc_concat(type_name, init_reserve)(                  \
            map, capacity, proc, alloc                                         \
        );                                                                     \
    }                                                                          \
                                                                               \
    bool rwlj_map_proc_concat(type_name, init_reserve)(                        \
        rwlj_concat_(rwljMap, Type_Name) * map,                                \
        isize capacity,                                                        \
        rwljMap_Proc * proc,                                                   \
        rwljAllocator alloc                                                    \
    )                                                                          \
    {                                                                          \
        if (map == NULL) {                                                     \
            return false;                                                      \
        }                                                                      \
                                                                               \
        map->allocator = alloc;                                                \
        bool ok = rwlj_map_proc_concat(type_name, alloc)(map, capacity);       \
        map->proc = proc;                                                      \
                                                                               \
        return ok;                                                             \
    }                                                                          \
                                                                               \
    bool rwlj_map_proc_concat(type_name, alloc)(                               \
        rwlj_concat_(rwljMap, Type_Name) * map, isize capacity                 \
    )                                                                          \
    {                                                                          \
        if (map == NULL) {                                                     \
            return false;                                                      \
        }                                                                      \
                                                                               \
        rwljSlice_Isize hashes =                                               \
            rwlj_alloc_slice(map->allocator, capacity, isize);                 \
        if (hashes.data == NULL) {                                             \
            return false;                                                      \
        }                                                                      \
                                                                               \
        rwlj_concat_(rwljSlice_Entry, Type_Name) entries_slice =               \
            rwlj_alloc_slice(                                                  \
                map->allocator, capacity, rwlj_concat_(rwljEntry, Type_Name)   \
            );                                                                 \
        if (entries_slice.data == NULL) {                                      \
            return false;                                                      \
        }                                                                      \
                                                                               \
        rwlj_concat_(rwljArray_Entry, Type_Name) entries = { 0 };              \
        rwlj_array_init_fixed_from_slice(&entries, &entries_slice);            \
                                                                               \
        /* Reserved node representing invalid state */                         \
        rwlj_array_append(                                                     \
            &entries, (rwlj_concat_(rwljEntry, Type_Name)){ 0 }                \
        );                                                                     \
                                                                               \
        map->capacity = capacity;                                              \
        map->hashes = hashes;                                                  \
        map->entries = entries;                                                \
                                                                               \
        return true;                                                           \
    }                                                                          \
                                                                               \
    bool rwlj_map_proc_concat(type_name, reserve)(                             \
        rwlj_concat_(rwljMap, Type_Name) * map, isize new_capacity             \
    )                                                                          \
    {                                                                          \
        if (map == NULL || new_capacity < map->capacity) {                     \
            return false;                                                      \
        }                                                                      \
                                                                               \
        rwlj_concat_(rwljMap, Type_Name) new_map = { 0 };                      \
        bool ok = rwlj_map_proc_concat(type_name, init_reserve)(               \
            &new_map, new_capacity, map->proc, map->allocator                  \
        );                                                                     \
        if (!ok) {                                                             \
            return false;                                                      \
        }                                                                      \
                                                                               \
        rwlj_map_proc_concat(type_name, rehash)(&new_map, map);                \
        *map = new_map;                                                        \
                                                                               \
        return true;                                                           \
    }                                                                          \
                                                                               \
    bool rwlj_map_proc_concat(type_name, grow)(                                \
        rwlj_concat_(rwljMap, Type_Name) * map                                 \
    )                                                                          \
    {                                                                          \
        return rwlj_map_proc_concat(type_name, reserve)(                       \
            map, RWLJ_GROW_FORMULA(map->capacity)                              \
        );                                                                     \
    }                                                                          \
                                                                               \
    bool rwlj_map_proc_concat(type_name, is_full)(                             \
        rwlj_concat_(rwljMap, Type_Name) * map                                 \
    )                                                                          \
    {                                                                          \
        return cast(isize)(                                                    \
                   RWLJ_MAP_LOAD_FACTOR * cast(f64) map->entries.capacity      \
               ) < map->entries.len;                                           \
    }                                                                          \
                                                                               \
    bool rwlj_map_proc_concat(type_name, set)(                                 \
        rwlj_concat_(rwljMap, Type_Name) * map, Key_T key, Value_T value       \
    )                                                                          \
    {                                                                          \
        if (map == NULL) {                                                     \
            return false;                                                      \
        }                                                                      \
                                                                               \
        if (rwlj_map_proc_concat(type_name, is_full)(map)) {                   \
            bool ok = rwlj_map_proc_concat(type_name, grow)(map);              \
            if (!ok) {                                                         \
                return false;                                                  \
            }                                                                  \
        }                                                                      \
                                                                               \
        u64 hash = map->proc(RWLJ_MAP_PROC_OP_HASH, &key, NULL, sizeof(key));  \
        u64 slot = hash % cast(u64) map->hashes.len;                           \
        isize idx = map->hashes.data[slot];                                    \
                                                                               \
        bool found = false;                                                    \
        if (idx == 0) {                                                        \
            map->hashes.data[slot] = map->entries.len;                         \
        } else {                                                               \
            rwlj_concat_(rwljEntry, Type_Name) *entry =                        \
                &map->entries.data[idx];                                       \
            rwlj_concat_(rwljEntry, Type_Name) *last_bucket_entry = entry;     \
            for (; entry != &map->entries.data[0];                             \
                 entry = &map->entries.data[entry->next]) {                    \
                found = map->proc(                                             \
                    RWLJ_MAP_PROC_OP_COMPARE, &key, &entry->key, sizeof(key)   \
                );                                                             \
                if (found) {                                                   \
                    entry->value = value;                                      \
                                                                               \
                    break;                                                     \
                }                                                              \
                last_bucket_entry = entry;                                     \
            }                                                                  \
            if (!found) {                                                      \
                last_bucket_entry->next = map->entries.len;                    \
            }                                                                  \
        }                                                                      \
                                                                               \
        if (!found) {                                                          \
            rwlj_concat_(rwljEntry, Type_Name) entry = {                       \
                .hash = hash,                                                  \
                .key = key,                                                    \
                .value = value,                                                \
            };                                                                 \
            rwlj_array_append(&map->entries, entry);                           \
        }                                                                      \
                                                                               \
        return true;                                                           \
    }                                                                          \
                                                                               \
    Value_T *rwlj_map_proc_concat(type_name, get_ptr)(                         \
        rwlj_concat_(rwljMap, Type_Name) * map, Key_T key, bool *ok            \
    )                                                                          \
    {                                                                          \
        rwlj_assert(map != NULL);                                              \
                                                                               \
        bool _ok = true;                                                       \
        u64 hash = map->proc(RWLJ_MAP_PROC_OP_HASH, &key, NULL, sizeof(key));  \
        u64 slot = hash % cast(u64) map->hashes.len;                           \
        isize idx = map->hashes.data[slot];                                    \
                                                                               \
        bool found = false;                                                    \
        rwlj_concat_(rwljEntry, Type_Name) *entry = &map->entries.data[idx];   \
        Value_T *res = NULL;                                                   \
        for (; entry != &map->entries.data[0];                                 \
             entry = &map->entries.data[entry->next]) {                        \
            found = map->proc(                                                 \
                RWLJ_MAP_PROC_OP_COMPARE, &key, &entry->key, sizeof(key)       \
            );                                                                 \
            if (found) {                                                       \
                res = &entry->value;                                           \
                                                                               \
                break;                                                         \
            }                                                                  \
        }                                                                      \
                                                                               \
        if (!found) {                                                          \
            _ok = false;                                                       \
        }                                                                      \
                                                                               \
        if (ok != NULL) {                                                      \
            *ok = _ok;                                                         \
        }                                                                      \
                                                                               \
        return res;                                                            \
    }                                                                          \
                                                                               \
    Value_T rwlj_map_proc_concat(type_name, get)(                              \
        rwlj_concat_(rwljMap, Type_Name) * map, Key_T key, bool *ok            \
    )                                                                          \
    {                                                                          \
        rwlj_assert(map != NULL);                                              \
                                                                               \
        bool _ok = true;                                                       \
        Value_T *res = rwlj_map_proc_concat(type_name, get_ptr)(map, key, ok); \
        if (res == NULL) {                                                     \
            _ok = false;                                                       \
            res = &map->entries.data[0].value;                                 \
        }                                                                      \
                                                                               \
        if (ok != NULL) {                                                      \
            *ok = _ok;                                                         \
        }                                                                      \
                                                                               \
        return *res;                                                           \
    }                                                                          \
                                                                               \
    void rwlj_map_proc_concat(type_name, rehash)(                              \
        rwlj_concat_(rwljMap, Type_Name) * new,                                \
        rwlj_concat_(rwljMap, Type_Name) * old                                 \
    )                                                                          \
    {                                                                          \
        if (new == NULL || old == NULL) {                                      \
            return;                                                            \
        }                                                                      \
                                                                               \
        for (isize i = 1; i < old->entries.len; i += 1) {                      \
            rwlj_concat_(rwljEntry, Type_Name) old_entry =                     \
                old->entries.data[i];                                          \
            u64 slot = old_entry.hash % cast(u64) old->hashes.len;             \
            isize idx = old->hashes.data[slot];                                \
            if (idx == 0) {                                                    \
                continue;                                                      \
            }                                                                  \
                                                                               \
            old_entry.next = 0;                                                \
            u64 new_slot = old_entry.hash % cast(u64) new->hashes.len;         \
            isize new_idx = new->hashes.data[new_slot];                        \
            if (new_idx == 0) {                                                \
                new->hashes.data[new_slot] = new->entries.len;                 \
                rwlj_array_append(&new->entries, old_entry);                   \
                                                                               \
                continue;                                                      \
            }                                                                  \
                                                                               \
            rwlj_concat_(rwljEntry, Type_Name) *new_entry =                    \
                &new->entries.data[new_idx];                                   \
            while (new_entry->next != 0) {                                     \
                new_entry = &new->entries.data[new_entry->next];               \
            }                                                                  \
            new_entry->next = new->entries.len;                                \
            rwlj_array_append(&new->entries, old_entry);                       \
        }                                                                      \
    }

/*
 *  Sorting
 */

#define RWLJ_COMPARE_PROC(proc) b32 proc(void const *a, void const *b)
typedef RWLJ_COMPARE_PROC(rwljCompare_Proc);

void rwlj_sort(void *data, isize len, isize elem_size, rwljCompare_Proc proc);
void rwlj_insertion_sort(
    void *data,
    isize len,
    isize elem_size,
    rwljCompare_Proc proc
);
void
rwlj_quick_sort(void *data, isize len, isize elem_size, rwljCompare_Proc proc);

/*
 *  String Type
 */

typedef struct rwljString {
    char *data;
    isize len;
} rwljString;
typedef struct rwljString16 {
    u16 *data;
    isize len;
} rwljString16;
GENERIC_ARRAY(rwljString, String);
GENERIC_ARRAY(rwljString16, String16);

#define STRING(string) cast(rwljString){ string, rwlj_size_of(string) - 1 }

#define rwlj_string_from_ptr(ptr, start, end)                                  \
    cast(rwljString)                                                           \
    {                                                                          \
        cast(char *) & (ptr)[start], rwlj_max((end) - (start), 0)              \
    }
#define rwlj_string(string, start, end)                                        \
    rwlj_string_from_ptr((string)->data, start, end)
#define rwlj_string_from_slice(slice) rwlj_string(slice, 0, (slice)->len)
#define rwlj_string_is_empty(string)  ((string)->len == 0)

/*
 *  UTF-8
 */

typedef i32 rwljRune;
GENERIC_ARRAY(rwljRune, Rune);

#define RWLJ_RUNE_INVALID 0xFFFD
#define RWLJ_RUNE_MAX     0x10FFFF

// Maximum character representation per byte
#define RWLJ_UTF8_1BYTE_MAX (rwlj_bit(7) - 1)
#define RWLJ_UTF8_2BYTE_MAX (rwlj_bit(11) - 1)
#define RWLJ_UTF8_3BYTE_MAX (rwlj_bit(16) - 1)
#define RWLJ_UTF8_4BYTE_MAX RWLJ_RUNE_MAX

// Lower bits masks
#define RWLJ_UTF8_MASKL2  0x1F
#define RWLJ_UTF8_MASKL3  0x0F
#define RWLJ_UTF8_MASKL4  0x07
#define RWLJ_UTF8_MASKLCB 0x3F

// Higher bits masks
#define RWLJ_UTF8_MASKH2  0xC0
#define RWLJ_UTF8_MASKH3  0xE0
#define RWLJ_UTF8_MASKH4  0xF0
#define RWLJ_UTF8_MASKHCB 0x80

// Continuation bytes range
#define RWLJ_UTF8_CBLO 0x80
#define RWLJ_UTF8_CBHI 0xBF

// Surrogates range
// High-half
#define RWLJ_UTF16_SHILO 0xD800
#define RWLJ_UTF16_SHIHI 0xDBFF

// Low-half
#define RWLJ_UTF16_SLOLO 0xDC00
#define RWLJ_UTF16_SLOHI 0xDFFF

// Maximum character representation per byte
#define RWLJ_UTF16_2BYTE_MAX 0x010000
#define RWLJ_UTF16_4BYTE_MAX RWLJ_RUNE_MAX

#define RWLJ_UTF16_MASK 0x03FF

bool rwlj_unicode_is_surrogate(rwljRune rune);

bsize rwlj_utf8_rune_len(rwljRune rune);
isize rwlj_utf8_encode_rune(rwljSlice_U8 buf, rwljRune rune);
isize rwlj_utf8_decode_rune(rwljSlice_U8 s, rwljRune *rune);
isize rwlj_utf8_encode(rwljSlice_U8 dst, rwljSlice_Rune src);
isize rwlj_utf8_decode(rwljSlice_Rune dst, rwljSlice_U8 src);
bool rwlj_utf8_validate(rwljSlice_U8 s);

bsize rwlj_utf16_rune_len(rwljRune rune);
isize rwlj_utf16_encode_rune(rwljSlice_U16 buf, rwljRune rune);
isize rwlj_utf16_decode_rune(rwljSlice_U16 s, rwljRune *rune);
isize rwlj_utf16_encode(rwljSlice_U16 dst, rwljSlice_Rune src);
isize rwlj_utf16_decode(rwljSlice_Rune dst, rwljSlice_U16 src);
bool rwlj_utf16_validate(rwljSlice_U16 s);

isize rwlj_utf8_from_utf16(rwljSlice_U8 dst, rwljSlice_U16 src);
isize rwlj_utf16_from_utf8(rwljSlice_U16 dst, rwljSlice_U8 src);

/*
 *  IO
 */

enum rwljFile_Flags {
    RWLJ_FILE_WRITE = rwlj_bit(0),
    RWLJ_FILE_READ = rwlj_bit(1),
    RWLJ_FILE_APPEND = rwlj_bit(2),
    RWLJ_FILE_CREATE = rwlj_bit(3),      // open file, create if non-existent
    RWLJ_FILE_EXCL = rwlj_bit(4),        // create new file, errs if exists
    RWLJ_FILE_TRUNC = rwlj_bit(5),       // truncate existing
    RWLJ_FILE_INHERITABLE = rwlj_bit(6), // inheritable by child processes
};
typedef usize rwljFile_Flags;

typedef union rwljFile_Descriptor {
    void *p;
    uintptr u;
    i32 i;
} rwljFile_Descriptor;

typedef struct rwljFile {
    rwljFile_Descriptor fd;
    char *filepath;
} rwljFile;

enum rwljFile_Standard {
    RWLJ_STDIN,
    RWLJ_STDOUT,
    RWLJ_STDERR,
    RWLJ_FILE_STANDARD_COUNT,
};
typedef isize rwljFile_Standard;

enum rwljFile_Error {
    RWLJ_FILE_ERROR_NONE = 0,
#ifdef RWLJ_OS_LINUX
    RWLJ_FILE_ERROR_INTERRUPTED = EINTR,
    RWLJ_FILE_ERROR_ACCESS_DENIED = EACCES,
    RWLJ_FILE_ERROR_BAD_ADDRESS = EFAULT,
    RWLJ_FILE_ERROR_INVALID_ARGUMENT = EINVAL,
    RWLJ_FILE_ERROR_INVALID_ENCODING = EILSEQ,
    RWLJ_FILE_ERROR_TOO_MANY_OPEN_FILES = EMFILE,
    RWLJ_FILE_ERROR_BAD_HANDLE = EBADF,
    RWLJ_FILE_ERROR_ALREADY_EXISTS = EEXIST,
    RWLJ_FILE_ERROR_NOT_FOUND = ENOENT,
    RWLJ_FILE_ERROR_NOT_DIRECTORY = ENOTDIR,
    RWLJ_FILE_ERROR_NAME_TOO_LONG = ENAMETOOLONG,
    RWLJ_FILE_ERROR_RESOURCE_BUSY = EBUSY,
    RWLJ_FILE_ERROR_OUT_OF_MEMORY = ENOMEM,
    RWLJ_FILE_ERROR_NO_SPACE = ENOSPC,
    RWLJ_FILE_ERROR_READ_ONLY = EROFS,
    RWLJ_FILE_ERROR_FILE_TOO_LARGE = EFBIG,
    RWLJ_FILE_ERROR_QUOTA_EXCEEDED = EDQUOT,
    RWLJ_FILE_ERROR_TOO_MANY_SYMBOLIC_LINKS = ELOOP,
    RWLJ_FILE_ERROR_BROKEN_PIPE = EPIPE,
    RWLJ_FILE_ERROR_IO = EIO,
#else // RWLJ_OS_WINDOWS
    RWLJ_FILE_ERROR_INTERRUPTED = ERROR_OPERATION_ABORTED,
    RWLJ_FILE_ERROR_ACCESS_DENIED = ERROR_ACCESS_DENIED,
    RWLJ_FILE_ERROR_BAD_ADDRESS = ERROR_NOACCESS,
    RWLJ_FILE_ERROR_INVALID_ARGUMENT = ERROR_INVALID_PARAMETER,
    RWLJ_FILE_ERROR_INVALID_ENCODING = ERROR_NO_UNICODE_TRANSLATION,
    RWLJ_FILE_ERROR_TOO_MANY_OPEN_FILES = ERROR_TOO_MANY_OPEN_FILES,
    RWLJ_FILE_ERROR_BAD_HANDLE = ERROR_INVALID_HANDLE,
    RWLJ_FILE_ERROR_ALREADY_EXISTS = ERROR_FILE_EXISTS,
    RWLJ_FILE_ERROR_NOT_FOUND = ERROR_FILE_NOT_FOUND,
    RWLJ_FILE_ERROR_NOT_DIRECTORY = ERROR_DIRECTORY,
    RWLJ_FILE_ERROR_NAME_TOO_LONG = ERROR_FILENAME_EXCED_RANGE,
    RWLJ_FILE_ERROR_RESOURCE_BUSY = ERROR_SHARING_VIOLATION,
    RWLJ_FILE_ERROR_OUT_OF_MEMORY = ERROR_NOT_ENOUGH_MEMORY,
    RWLJ_FILE_ERROR_NO_SPACE = ERROR_DISK_FULL,
    RWLJ_FILE_ERROR_READ_ONLY = ERROR_WRITE_PROTECT,
    RWLJ_FILE_ERROR_FILE_TOO_LARGE = ERROR_FILE_TOO_LARGE,
    RWLJ_FILE_ERROR_QUOTA_EXCEEDED = ERROR_DISK_FULL,
    RWLJ_FILE_ERROR_TOO_MANY_SYMBOLIC_LINKS = ERROR_CANT_RESOLVE_FILENAME,
    RWLJ_FILE_ERROR_BROKEN_PIPE = ERROR_BROKEN_PIPE,
    RWLJ_FILE_ERROR_IO = ERROR_IO_DEVICE,
#endif
};
typedef i32 rwljFile_Error;

#ifdef RWLJ_OS_LINUX
#define rwlj_file_invalid()      { .fd.i = -1 }
#define rwlj_fd_invalid()        { .i = -1 }
#define rwlj_fd_get(fd)          ((fd).i)
#define rwlj_fd_is_valid(fd)     (rwlj_fd_get(fd) != -1)
#define rwlj_file_to_fd(file)    ((file).fd.i)
#define rwlj_file_is_valid(file) (rwlj_file_to_fd(file) != -1)
#else // RWLJ_OS_WINDOWS
#define rwlj_file_invalid()      { .fd.p = INVALID_HANDLE_VALUE }
#define rwlj_fd_invalid()        { .p = INVALID_HANDLE_VALUE }
#define rwlj_fd_get(fd)          ((fd).u)
#define rwlj_fd_is_valid(fd)     (rwlj_fd_get(fd) != INVALID_HANDLE_VALUE)
#define rwlj_file_to_fd(file)    ((file).fd.p)
#define rwlj_file_is_valid(file) (rwlj_file_to_fd(file) != INVALID_HANDLE_VALUE)
#endif

struct __rwljAllocator_Opt {
    rwljAllocator alloc;
};

rwljFile *rwlj_get_file_standard(rwljFile_Standard std);
rwljFile __rwlj_file_open(
    rwljString path,
    rwljFile_Flags flags,
    rwljFile_Error *error,
    struct __rwljAllocator_Opt alloc
);
#define rwlj_file_open(path, flags, error, ...)                                \
    __rwlj_file_open(                                                          \
        (path),                                                                \
        (flags),                                                               \
        (error),                                                               \
        (struct __rwljAllocator_Opt){ .alloc = rwlj_heap_allocator(),          \
                                      __VA_ARGS__ }                            \
    )
isize rwlj_file_write(rwljFile file, rwljSlice_U8 slice, rwljFile_Error *error);
isize rwlj_file_read(rwljFile file, rwljSlice_U8 slice, rwljFile_Error *error);
rwljFile_Error rwlj_file_close(rwljFile file);
rwljFile_Error
__rwlj_file_delete(rwljString path, struct __rwljAllocator_Opt alloc);
#define rwlj_file_delete(path, ...)                                            \
    __rwlj_file_delete(                                                        \
        (path),                                                                \
        (struct __rwljAllocator_Opt){ .alloc = rwlj_heap_allocator(),          \
                                      __VA_ARGS__ }                            \
    )

/*
 *  Sockets
 */

typedef struct rwljSocket_Unix {
    rwljFile_Descriptor fd;
} rwljSocket_Unix;

typedef struct rwljSocket_TCP {
    rwljFile_Descriptor fd;
} rwljSocket_TCP;

typedef struct rwljSocket_UDP {
    rwljFile_Descriptor fd;
} rwljSocket_UDP;

enum rwljSocket_Family {
    RWLJ_SOCKET_FAMILY_IPV4,
    RWLJ_SOCKET_FAMILY_IPV6,
    RWLJ_SOCKET_FAMILY_UNIX,
};
typedef isize rwljSocket_Family;

enum rwljSocket_Type {
    RWLJ_SOCKET_TYPE_STREAM,
    RWLJ_SOCKET_TYPE_DATAGRAM,
};
typedef isize rwljSocket_Type;

enum rwljSocket_Protocol {
    RWLJ_SOCKET_PROTOCOL_TCP,
    RWLJ_SOCKET_PROTOCOL_UDP,
};
typedef isize rwljSocket_Protocol;

enum rwljSocket_Shutdown {
    RWLJ_SOCKET_SHUTDOWN_RECV,
    RWLJ_SOCKET_SHUTDOWN_SEND,
    RWLJ_SOCKET_SHUTDOWN_BOTH,
};
typedef isize rwljSocket_Shutdown;

enum rwljSocket_Option {
    RWLJ_SOCKET_OPTION_BROADCAST = rwlj_bit(0),
    RWLJ_SOCKET_OPTION_KEEP_ALIVE = rwlj_bit(1),
    RWLJ_SOCKET_OPTION_LINGER = rwlj_bit(2),
    RWLJ_SOCKET_OPTION_REUSE_ADDRESS = rwlj_bit(3),
    RWLJ_SOCKET_OPTION_NON_BLOCKING = rwlj_bit(4),
    RWLJ_SOCKET_OPTION_CLOSE_ON_EXEC = rwlj_bit(5),
};
typedef isize rwljSocket_Option;

enum rwljSocket_Error {
    RWLJ_SOCKET_ERROR_NONE = 0,
#ifdef RWLJ_OS_LINUX
    RWLJ_SOCKET_ERROR_INTERRUPTED = EINTR,
    RWLJ_SOCKET_ERROR_ACCESS_DENIED = EACCES,
    RWLJ_SOCKET_ERROR_BAD_ADDRESS = EFAULT,
    RWLJ_SOCKET_ERROR_INVALID_ARGUMENT = EINVAL,
    RWLJ_SOCKET_ERROR_TOO_MANY_OPEN_FILES = EMFILE,
    RWLJ_SOCKET_ERROR_WOULD_BLOCK = EWOULDBLOCK,
    RWLJ_SOCKET_ERROR_IN_PROGRESS = EINPROGRESS,
    RWLJ_SOCKET_ERROR_ALREADY_IN_PROGRESS = EALREADY,
    RWLJ_SOCKET_ERROR_NOT_SOCKET = ENOTSOCK,
    RWLJ_SOCKET_ERROR_DESTINATION_REQUIRED = EDESTADDRREQ,
    RWLJ_SOCKET_ERROR_MESSAGE_TOO_LARGE = EMSGSIZE,
    RWLJ_SOCKET_ERROR_PROTOCOL_TYPE = EPROTOTYPE,
    RWLJ_SOCKET_ERROR_PROTOCOL_OPTION = ENOPROTOOPT,
    RWLJ_SOCKET_ERROR_PROTOCOL_NOT_SUPPORTED = EPROTONOSUPPORT,
    RWLJ_SOCKET_ERROR_SOCKET_TYPE_NOT_SUPPORTED = ESOCKTNOSUPPORT,
    RWLJ_SOCKET_ERROR_OPERATION_NOT_SUPPORTED = EOPNOTSUPP,
    RWLJ_SOCKET_ERROR_ADDRESS_FAMILY_NOT_SUPPORTED = EAFNOSUPPORT,
    RWLJ_SOCKET_ERROR_ADDRESS_IN_USE = EADDRINUSE,
    RWLJ_SOCKET_ERROR_ADDRESS_NOT_AVAILABLE = EADDRNOTAVAIL,
    RWLJ_SOCKET_ERROR_NETWORK_DOWN = ENETDOWN,
    RWLJ_SOCKET_ERROR_NETWORK_UNREACHABLE = ENETUNREACH,
    RWLJ_SOCKET_ERROR_NETWORK_RESET = ENETRESET,
    RWLJ_SOCKET_ERROR_CONNECTION_ABORTED = ECONNABORTED,
    RWLJ_SOCKET_ERROR_CONNECTION_RESET = ECONNRESET,
    RWLJ_SOCKET_ERROR_NO_BUFFER_SPACE = ENOBUFS,
    RWLJ_SOCKET_ERROR_IS_CONNECTED = EISCONN,
    RWLJ_SOCKET_ERROR_NOT_CONNECTED = ENOTCONN,
    RWLJ_SOCKET_ERROR_SHUTDOWN = ESHUTDOWN,
    RWLJ_SOCKET_ERROR_TOO_MANY_REFERENCES = ETOOMANYREFS,
    RWLJ_SOCKET_ERROR_TIMED_OUT = ETIMEDOUT,
    RWLJ_SOCKET_ERROR_CONNECTION_REFUSED = ECONNREFUSED,
    RWLJ_SOCKET_ERROR_HOST_DOWN = EHOSTDOWN,
    RWLJ_SOCKET_ERROR_HOST_UNREACHABLE = EHOSTUNREACH,
#else // RWLJ_OS_WINDOWS
    RWLJ_SOCKET_ERROR_INTERRUPTED = WSAEINTR,
    RWLJ_SOCKET_ERROR_ACCESS_DENIED = WSAEACCES,
    RWLJ_SOCKET_ERROR_BAD_ADDRESS = WSAEFAULT,
    RWLJ_SOCKET_ERROR_INVALID_ARGUMENT = WSAEINVAL,
    RWLJ_SOCKET_ERROR_TOO_MANY_OPEN_FILES = WSAEMFILE,
    RWLJ_SOCKET_ERROR_WOULD_BLOCK = WSAEWOULDBLOCK,
    RWLJ_SOCKET_ERROR_IN_PROGRESS = WSAEINPROGRESS,
    RWLJ_SOCKET_ERROR_ALREADY_IN_PROGRESS = WSAEALREADY,
    RWLJ_SOCKET_ERROR_NOT_SOCKET = WSAENOTSOCK,
    RWLJ_SOCKET_ERROR_DESTINATION_REQUIRED = WSAEDESTADDRREQ,
    RWLJ_SOCKET_ERROR_MESSAGE_TOO_LARGE = WSAEMSGSIZE,
    RWLJ_SOCKET_ERROR_PROTOCOL_TYPE = WSAEPROTOTYPE,
    RWLJ_SOCKET_ERROR_PROTOCOL_OPTION = WSAENOPROTOOPT,
    RWLJ_SOCKET_ERROR_PROTOCOL_NOT_SUPPORTED = WSAEPROTONOSUPPORT,
    RWLJ_SOCKET_ERROR_SOCKET_TYPE_NOT_SUPPORTED = WSAESOCKTNOSUPPORT,
    RWLJ_SOCKET_ERROR_OPERATION_NOT_SUPPORTED = WSAEOPNOTSUPP,
    RWLJ_SOCKET_ERROR_ADDRESS_FAMILY_NOT_SUPPORTED = WSAEAFNOSUPPORT,
    RWLJ_SOCKET_ERROR_ADDRESS_IN_USE = WSAEADDRINUSE,
    RWLJ_SOCKET_ERROR_ADDRESS_NOT_AVAILABLE = WSAEADDRNOTAVAIL,
    RWLJ_SOCKET_ERROR_NETWORK_DOWN = WSAENETDOWN,
    RWLJ_SOCKET_ERROR_NETWORK_UNREACHABLE = WSAENETUNREACH,
    RWLJ_SOCKET_ERROR_NETWORK_RESET = WSAENETRESET,
    RWLJ_SOCKET_ERROR_CONNECTION_ABORTED = WSAECONNABORTED,
    RWLJ_SOCKET_ERROR_CONNECTION_RESET = WSAECONNRESET,
    RWLJ_SOCKET_ERROR_NO_BUFFER_SPACE = WSAENOBUFS,
    RWLJ_SOCKET_ERROR_IS_CONNECTED = WSAEISCONN,
    RWLJ_SOCKET_ERROR_NOT_CONNECTED = WSAENOTCONN,
    RWLJ_SOCKET_ERROR_SHUTDOWN = WSAESHUTDOWN,
    RWLJ_SOCKET_ERROR_TOO_MANY_REFERENCES = WSAETOOMANYREFS,
    RWLJ_SOCKET_ERROR_TIMED_OUT = WSAETIMEDOUT,
    RWLJ_SOCKET_ERROR_CONNECTION_REFUSED = WSAECONNREFUSED,
    RWLJ_SOCKET_ERROR_HOST_DOWN = WSAEHOSTDOWN,
    RWLJ_SOCKET_ERROR_HOST_UNREACHABLE = WSAEHOSTUNREACH,
#endif
};
typedef i32 rwljSocket_Error;

struct rwljSocket_Option_Args {
    rwljSocket_Option options;
    i32 linger_seconds;
};

#define RWLJ_IPV6_MAX_ADDRESS_PORT_LEN 47
#define RWLJ_IPV4_MAX_ADDRESS_PORT_LEN 21
#define RWLJ_IPV6_MAX_ADDRESS_LEN      39
#define RWLJ_IPV4_MAX_ADDRESS_LEN      15

typedef struct rwljSocket_Endpoint {
    u16 port;
    rwljSocket_Family kind;
    union {
        union {
            u32 u32;
            u16 u16[2];
            u8 u8[4];
        } IPV4;
        union {
            u8 u8[16];
            u16 u16[8];
            u32 u32[4];
            u64 u64[2];
        } IPV6;
    };
} rwljSocket_Endpoint;

#define RWLJ_SOCKET_IPV4_LOOPBACK { 127, 0, 0, 1 }
#define RWLJ_SOCKET_IPV6_LOOPBACK { [7] = 1 }

void rwlj_socket_begin(void);
void rwlj_socket_end(void);

#define rwlj_socket_network_byte_order_u32(x) htonl(x)
#define rwlj_socket_host_byte_order_u32(x)    ntohl(x)
#define rwlj_socket_network_byte_order_u16(x) htons(x)
#define rwlj_socket_host_byte_order_u16(x)    ntohl(x)

#ifdef RWLJ_OS_LINUX
#define rwlj_socket_invalid()              { .fd.i = -1 }
#define rwlj_socket_to_fd(socket)          ((socket).fd.i)
#define rwlj_socket_assign_fd(socket, _fd) ((socket).fd.i = (_fd))
#define rwlj_socket_is_valid(socket)       (rwlj_socket_to_fd(socket) != -1)
#else // RWLJ_OS_WINDOWS
#define rwlj_socket_invalid()              { .fd.u = INVALID_SOCKET }
#define rwlj_socket_to_fd(socket)          ((socket).fd.u)
#define rwlj_socket_assign_fd(socket, _fd) ((socket).fd.u = (_fd))
#define rwlj_socket_is_valid(socket)                                           \
    (rwlj_socket_to_fd(socket) != INVALID_SOCKET)
#endif

rwljSocket_TCP __rwlj_socket_tcp_create(
    rwljSocket_Family family,
    rwljSocket_Error *error,
    struct rwljSocket_Option_Args args
);
#define rwlj_socket_tcp_create(family, error, ...)                             \
    __rwlj_socket_tcp_create(                                                  \
        family,                                                                \
        error,                                                                 \
        cast(struct rwljSocket_Option_Args){ .options = 0, __VA_ARGS__ }       \
    )

rwljSocket_UDP __rwlj_socket_udp_create(
    rwljSocket_Family family,
    rwljSocket_Error *error,
    struct rwljSocket_Option_Args args
);
#define rwlj_socket_udp_create(family, error, ...)                             \
    __rwlj_socket_udp_create(                                                  \
        family,                                                                \
        error,                                                                 \
        cast(struct rwljSocket_Option_Args){ .options = 0, __VA_ARGS__ }       \
    )

rwljSocket_Unix
rwlj_socket_unix_create(rwljSocket_Type type, rwljSocket_Error *error);

rwljSocket_Error __rwlj_socket_set_option(
    rwljFile_Descriptor socket_fd,
    struct rwljSocket_Option_Args
);
#define rwlj_socket_set_option(socket, ...)                                    \
    __rwlj_socket_set_option(                                                  \
        socket,                                                                \
        cast(struct rwljSocket_Option_Args){ .options = 0, __VA_ARGS__ }       \
    )

enum rwljSocket_Endpoint_Error {
    RWLJ_SOCKET_ENDPOINT_ERROR_NONE = 0,
    RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_ADDRESS,
    RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_PORT,
    RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_FAMILY,
};
typedef isize rwljSocket_Endpoint_Error;

rwljSocket_Endpoint_Error
rwlj_socket_endpoint_from_string(rwljString s, rwljSocket_Endpoint *endpoint);
rwljSocket_Endpoint_Error rwlj_socket_endpoint_from_string_port(
    rwljString s,
    u16 port,
    rwljSocket_Endpoint *endpoint
);
rwljSocket_Endpoint_Error rwlj_socket_endpoint_loopback(
    rwljSocket_Family family,
    u16 port,
    rwljSocket_Endpoint *endpoint
);

rwljSocket_Error
rwlj_socket_tcp_connect(rwljSocket_TCP socket, rwljSocket_Endpoint const *to);
rwljSocket_Error
rwlj_socket_udp_connect(rwljSocket_UDP socket, rwljSocket_Endpoint const *to);
// clang-format off
#define rwlj_socket_connect(socket, to)                                        \
    _Generic((socket),                                                         \
    rwljSocket_TCP: rwlj_socket_tcp_connect,                                   \
    rwljSocket_UDP: rwlj_socket_udp_connect                                    \
    )(socket, to)
// clang-format on

rwljSocket_Error
rwlj_socket_tcp_bind(rwljSocket_TCP socket, rwljSocket_Endpoint const *to);
rwljSocket_Error
rwlj_socket_udp_bind(rwljSocket_UDP socket, rwljSocket_Endpoint const *to);
// clang-format off
#define rwlj_socket_bind(socket, to)                                           \
    _Generic((socket),                                                         \
    rwljSocket_TCP: rwlj_socket_tcp_bind,                                      \
    rwljSocket_UDP: rwlj_socket_udp_bind                                       \
    )(socket, to)
// clang-format on

rwljSocket_Error
rwlj_socket_tcp_listen(rwljSocket_TCP socket, isize connections);

rwljSocket_TCP rwlj_socket_tcp_accept_peer(
    rwljSocket_TCP socket,
    rwljSocket_Endpoint *peer,
    rwljSocket_Error *error
);
rwljSocket_TCP
rwlj_socket_tcp_accept(rwljSocket_TCP socket, rwljSocket_Error *error);

isize rwlj_socket_tcp_recv(
    rwljSocket_TCP socket,
    rwljSlice_U8 buf,
    rwljSocket_Error *error
);
isize rwlj_socket_tcp_send(
    rwljSocket_TCP socket,
    rwljSlice_U8 buf,
    rwljSocket_Error *error
);

isize rwlj_socket_udp_recv(
    rwljSocket_UDP socket,
    rwljSlice_U8 buf,
    rwljSocket_Endpoint *from,
    rwljSocket_Error *error
);
isize rwlj_socket_udp_send(
    rwljSocket_UDP socket,
    rwljSlice_U8 buf,
    rwljSocket_Endpoint const *to,
    rwljSocket_Error *error
);

isize rwlj_socket_transmit(rwljFile_Descriptor dst, rwljFile src);

rwljSocket_Error
rwlj_socket_tcp_shutdown(rwljSocket_TCP socket, rwljSocket_Shutdown end);
rwljSocket_Error
rwlj_socket_udp_shutdown(rwljSocket_UDP socket, rwljSocket_Shutdown end);
// clang-format off
#define rwlj_socket_shutdown(socket, end)                                      \
    _Generic((socket),                                                         \
    rwljSocket_TCP: rwlj_socket_tcp_shutdown,                                  \
    rwljSocket_UDP: rwlj_socket_udp_shutdown                                   \
    )(socket, end)
// clang-format on

rwljSocket_Error rwlj_socket_tcp_close(rwljSocket_TCP socket);
rwljSocket_Error rwlj_socket_udp_close(rwljSocket_UDP socket);
// clang-format off
#define rwlj_socket_close(socket)                                              \
    _Generic((socket),                                                         \
    rwljSocket_TCP: rwlj_socket_tcp_close,                                     \
    rwljSocket_UDP: rwlj_socket_udp_close                                      \
    )(socket)
// clang-format on

/*
 *  rwljString procedures
 */

isize rwlj_string_write(rwljSlice_U8 buf, rwljString s);

bsize rwlj_string_compare(rwljString a, rwljString b);
bsize rwlj_string_compare_insensitive(rwljString a, rwljString b);

bool rwlj_string_are_equal(rwljString a, rwljString b);
bool rwlj_string_are_equal_insensitive(rwljString a, rwljString b);

bool rwlj_string_contains_insensitive(rwljString s, rwljString substr);
bool rwlj_string_contains(rwljString s, rwljString substr);

isize rwlj_string_index(rwljString s, rwljString substr);
isize rwlj_string_index_insensitive(rwljString s, rwljString substr);

isize rwlj_string_last_index(rwljString s, rwljString substr);
isize rwlj_string_last_index_insensitive(rwljString s, rwljString substr);

isize rwlj_string_count(rwljString s, rwljString substr);
isize rwlj_string_count_insensitive(rwljString s, rwljString substr);

rwljSlice_String
rwlj_string_split(rwljString s, rwljString sep, rwljAllocator alloc);
rwljSlice_String rwlj_string_split_insensitive(
    rwljString s,
    rwljString sep,
    rwljAllocator alloc
);

rwljString rwlj_string_clone(rwljString s, rwljAllocator alloc);

rwljString
rwlj_string_concatenate(rwljString a, rwljString b, rwljAllocator alloc);

rwljString rwlj_string_reverse(rwljString s, rwljAllocator alloc);

// C string procedures

char *rwlj_cstring_from_string(rwljString s, rwljAllocator alloc);
isize rwlj_cstring_len(const char *s, isize max_len);

isize __rwlj_cstring_compare(
    char const *a,
    char const *b,
    isize max_len,
    bool sensitive
);
#define rwlj_cstring_compare(a, b, max_len)                                    \
    __rwlj_cstring_compare(a, b, max_len, true)
#define rwlj_cstring_compare_insensitive(a, b, max_len)                        \
    __rwlj_cstring_compare(a, b, max_len, false)

bool __rwlj_cstring_are_equal(
    char const *a,
    char const *b,
    isize max_len,
    bool sensitive
);
#define rwlj_cstring_are_equal(a, b, max_len)                                  \
    __rwlj_cstring_are_equal(a, b, max_len, true)
#define rwlj_cstring_are_equal_insensitive(a, b, max_len)                      \
    __rwlj_cstring_are_equal(a, b, max_len, false)

// Conversion procedures

isize rwlj_conv_string_from_i64(rwljSlice_U8 buf, i64 number);
isize rwlj_conv_string_from_u64(rwljSlice_U8 buf, u64 number, u8 fmt);
isize
rwlj_conv_string_from_f64(rwljSlice_U8 buf, f64 number, u8 fmt, i64 precision);

i64 rwlj_conv_i64_from_string(rwljString buf, bool *ok);
u64 rwlj_conv_u64_from_string(rwljString s, u8 fmt, bool *ok);
u64 rwlj_conv_u64_from_string_prefix(rwljString buf, bool *ok);
f64 rwlj_conv_f64_from_string(rwljString buf, bool *ok);

// Formatting procudures

// TODO: Implement time formatting

internal isize __rwlj_bprintf_va(
    rwljSlice_U8 buf,
    bool has_new_line,
    const char *fmt,
    va_list args
);
isize rwlj_bprintf(rwljSlice_U8 buf, const char *fmt, ...);
isize rwlj_bprintfln(rwljSlice_U8 buf, const char *fmt, ...);

#define rwlj_string_from_fmt(slice, ...)                                       \
    cast(rwljString)                                                           \
    {                                                                          \
        cast(char *)(slice)->data, rwlj_bprintf(*(slice), __VA_ARGS__)         \
    }

internal isize __rwlj_fprintf_va(
    rwljFile file,
    bool has_new_line,
    char const *fmt,
    va_list ap
);
isize rwlj_fprintf(rwljFile file, char const *fmt, ...);
isize rwlj_fprintfln(rwljFile file, char const *fmt, ...);
isize rwlj_printf(char const *fmt, ...);
isize rwlj_printfln(char const *fmt, ...);
isize rwlj_eprintf(char const *fmt, ...);
isize rwlj_eprintfln(char const *fmt, ...);

isize rwlj_bprint(rwljSlice_U8 buf, rwljString s);
isize rwlj_bprintln(rwljSlice_U8 buf, rwljString s);
isize rwlj_fprint(rwljFile file, rwljString s);
isize rwlj_fprintln(rwljFile file, rwljString s);
isize rwlj_print(rwljString s);
isize rwlj_println(rwljString s);
isize rwlj_eprint(rwljString s);
isize rwlj_eprintln(rwljString s);

typedef struct rwljString_Builder {
    char *buf;
    isize len;
    isize capacity;
} rwljString_Builder;

void rwlj_string_builder_init(
    rwljString_Builder *sb,
    isize capacity,
    rwljAllocator alloc
);
rwljString rwlj_string_builder_write_i64(rwljString_Builder *sb, i64 number);
rwljString
rwlj_string_builder_write_u64(rwljString_Builder *sb, u64 number, u8 fmt);
rwljString rwlj_string_builder_write_f64(
    rwljString_Builder *sb,
    f64 number,
    u8 fmt,
    i64 precision
);
rwljString
rwlj_string_builder_write_string(rwljString_Builder *sb, rwljString s);
rwljString rwlj_string_builder_to_string(rwljString_Builder *sb);
rwljString
rwlj_string_builder_clone(rwljString_Builder *sb, rwljAllocator alloc);
void rwlj_string_builder_clear(rwljString_Builder *sb);

rwljString rwlj_sbprintf(rwljString_Builder *sb, char const *fmt, ...);
rwljString rwlj_sbprintfln(rwljString_Builder *sb, char const *fmt, ...);
rwljString rwlj_sbprint(rwljString_Builder *sb, rwljString s);
rwljString rwlj_sbprintln(rwljString_Builder *sb, rwljString s);

/*
 *  Time
 */

typedef i64 rwljDuration;
typedef i64 rwljTime;

#define RWLJ_TIME_NANOSECOND  (1ll)
#define RWLJ_TIME_MICROSECOND (1ll * 1000ll)
#define RWLJ_TIME_MILLISECOND (1000ll * 1000ll)
#define RWLJ_TIME_SECOND      (1000000ll * 1000ll)
#define RWLJ_TIME_MINUTE      (1000000000ll * 60ll)
#define RWLJ_TIME_HOUR        (60000000000ll * 60ll)
#define RWLJ_TIME_DAY         (3600000000000ll * 24ll)

rwljTime rwlj_time_now(void);
rwljDuration rwlj_time_diff(rwljTime t1, rwljTime t2);
rwljDuration rwlj_time_since(rwljTime time);
i64 rwlj_time_unix_now(void);
i64 rwlj_time_unix_diff(i64 t1, i64 t2);
i64 rwlj_time_unix_since(i64 time);
rwljDuration rwlj_time_sleep(rwljDuration time);

/*
 *  Platform-specific
 */

#endif // RWLJ_H

#define RWLJ_IMPLEMENTATION
#if defined(RWLJ_IMPLEMENTATION) && !defined(RWLJ_IMPLEMENTAITON_DONE)
#define RWLJ_IMPLEMENTATION_DONE

/*
 *
 *  IMPLEMENTATION
 *
 */

/*
 *  Memory
 */

void *
rwlj_memory_swap(void *a, void *b, usize size)
{
    if (a == b || size == 0) {
        return a;
    }

    if (size == 1) {
        rwlj_swap(u8, *cast(u8 *) a, *cast(u8 *) b);
    } else if (size == 2) {
        rwlj_swap(u16, *cast(u16 *) a, *cast(u16 *) b);
    } else if (size == 4) {
        rwlj_swap(u32, *cast(u32 *) a, *cast(u32 *) b);
    } else if (size == 8) {
        rwlj_swap(u64, *cast(u64 *) a, *cast(u64 *) b);
    } else if (size < sizeof(u64)) {
        u8 tmp[8] = { 0 };
        rwlj_memory_copy(tmp, a, size);
        rwlj_memory_copy(a, b, size);
        rwlj_memory_copy(b, tmp, size);
    } else {
#define BUF_SIZE 256
        u8 tmp[BUF_SIZE] = { 0 };
        u8 *a2 = a;
        u8 *b2 = b;
        while (size > 0) {
            usize sz = rwlj_min(size, BUF_SIZE);

            rwlj_memory_copy(tmp, a2, sz);
            rwlj_memory_copy(a2, b2, sz);
            rwlj_memory_copy(b2, tmp, sz);
            a2 += sz;
            b2 += sz;
            size -= sz;
        }
#undef BUF_SIZE
    }

    return b;
}

/*
 *  Math
 */

bsize
rwlj_is_inf(f64 f)
{
    if (f * 0.5 + 1 == f) {
        return (f > 0) ? 1 : -1;
    }

    return false;
}

bool
rwlj_is_nan(f64 f)
{
    return f != f;
}

bool
rwlj_is_subnormal(f64 f)
{
    return !(transmute(f, f64, i64) & (RWLJ_F64_MASK << RWLJ_F64_SHIFT));
}

rwljFloat_Class
rwlj_classify(f64 f)
{
    rwljFloat_Class class = 0;
    if (rwlj_is_inf(f)) {
        class = RWLJ_FLOAT_CLASS_INFINITY;
    } else if (rwlj_is_nan(f)) {
        class = RWLJ_FLOAT_CLASS_NAN;
    } else if (rwlj_is_subnormal(f)) {
        class = RWLJ_FLOAT_CLASS_SUBNORMAL;
    }

    return class;
}

/*
 *  Sorting
 */

// TODO: Port some sorting algorithm later (libc ones suck)

void
rwlj_sort(void *data, isize len, isize size, rwljCompare_Proc proc)
{
    if (data == NULL || len <= 1 || size == 0 || proc == NULL) {
        return;
    }
    if (len <= 8) {
        return rwlj_insertion_sort(data, len, size, proc);
    }

    return rwlj_quick_sort(data, len, size, proc);
}

void
rwlj_insertion_sort(void *data, isize len, isize size, rwljCompare_Proc proc)
{
    if (data == NULL || len <= 1 || size == 0 || proc == NULL) {
        return;
    }

    u8 *buf = data;
    isize buf_size = len * size;

    for (isize i = size; i < buf_size; i += size) {
        for (isize j = i - size, key = i;
             j >= 0 && proc(&buf[j], &buf[key]) > 0;
             j -= size, key -= size) {
            rwlj_memory_swap(&buf[j], &buf[key], cast(usize) size);
        }
    }
}

void
rwlj_quick_sort(void *data, isize len, isize size, rwljCompare_Proc proc)
{
    return qsort(data, cast(usize) len, cast(usize) size, proc);
}

/*
 *  Virtual Memory Allocation
 */

#ifdef RWLJ_OS_LINUX
usize
rwlj_virtual_memory_page_size(void)
{
    isize page_size = sysconf(_SC_PAGESIZE);
    rwlj_assert(page_size > 0 && rwlj_is_pow2(page_size));

    return cast(usize) page_size;
}

void *
rwlj_virtual_memory_reserve(usize size)
{
    void *allocation =
        mmap(NULL, size, PROT_NONE, MAP_PRIVATE | MAP_ANON, -1, 0);
    rwlj_assert(
        allocation != NULL &&
        rwlj_align_pow2(cast(intptr) allocation, RWLJ_DEFAULT_ALIGNMENT)
    );

    return allocation;
}

void *
rwlj_virtual_memory_commit(void *mem, usize size)
{
    rwlj_assert(
        mem != NULL && rwlj_align_pow2(cast(intptr) mem, RWLJ_DEFAULT_ALIGNMENT)
    );
    mprotect(mem, size, PROT_READ | PROT_WRITE);

    return mem;
}

void
rwlj_virtual_memory_decommit(void *mem, usize size)
{
    mprotect(mem, size, PROT_NONE);

    // NOTE: Revisit (MADV_FREE||MADV_DONTNEET) in the future
    // If I keep using only arenas, dontneed is fine
    madvise(mem, size, MADV_FREE);
}

void
rwlj_virtual_memory_free(void *mem, usize size)
{
    munmap(mem, size);
}
#elif defined(RWLJ_OS_WINDOWS)
usize
rwlj_virtual_memory_page_size(void)
{
    SYSTEM_INFO sysinfo = { 0 };
    GetSystemInfo(&sysinfo);
    usize page_size = sysinfo.dwPageSize;
    rwlj_assert(page_size > 0 && rwlj_is_pow2(page_size));

    return page_size;
}

void *
rwlj_virtual_memory_reserve(usize size)
{
    void *allocation = VirtualAlloc(NULL, size, MEM_RESERVE, PAGE_READWRITE);
    rwlj_assert(
        allocation != NULL &&
        rwlj_align_pow2(cast(intptr) allocation, RWLJ_DEFAULT_ALIGNMENT)
    );

    return allocation;
}

void *
rwlj_virtual_memory_commit(void *mem, usize size)
{
    void *allocation = VirtualAlloc(mem, size, MEM_COMMIT, PAGE_READWRITE);
    rwlj_assert(
        allocation != NULL &&
        rwlj_align_pow2(cast(intptr) allocation, RWLJ_DEFAULT_ALIGNMENT)
    );

    return allocation;
}

void
rwlj_virtual_memory_decommit(void *mem, usize size)
{
    VirtualFree(mem, size, MEM_DECOMMIT);
}

void
rwlj_virtual_memory_free(void *mem, usize size)
{
    rwlj_unused(size);
    VirtualFree(mem, 0, MEM_RELEASE);
}
#endif // RWLJ_OS_LINUX

rwljMemory_Buffer *
rwlj_memory_buffer_new(usize reserve_size, usize commit_size, usize alignment)
{
    rwlj_assert(reserve_size != 0 && commit_size != 0);
    rwlj_assert(alignment <= commit_size);

    usize page_size = rwlj_virtual_memory_page_size();
    reserve_size =
        rwlj_max(rwlj_align_pow2(reserve_size, page_size), page_size);
    commit_size =
        rwlj_min(rwlj_align_pow2(commit_size, page_size), reserve_size);

    usize total_size =
        reserve_size +
        cast(usize) rwlj_align_pow2(RWLJ_MEMORY_BUFFER_HEADER, alignment);

    void *mem = rwlj_virtual_memory_reserve(total_size);
    rwlj_virtual_memory_commit(mem, commit_size);

    rwljMemory_Buffer *buf = mem;
    buf->total_size = total_size;
    buf->reserve_size = reserve_size;
    buf->commit_size = commit_size;
    buf->committed = buf->commit_size;
    buf->used =
        cast(usize) rwlj_align_pow2(RWLJ_MEMORY_BUFFER_HEADER, alignment);

    return buf;
}

void
rwlj_memory_buffer_free(rwljMemory_Buffer *m)
{
    if (m != NULL) {
        rwlj_virtual_memory_free(m, m->total_size);
    }
}

void *
rwlj_memory_buffer_alloc(rwljMemory_Buffer *m, usize size, usize alignment)
{
    rwlj_assert(m != NULL);

    if (size == 0) {
        return NULL;
    }

    u8 *mem = cast(u8 *) m;
    usize offset = rwlj_align_pow2(m->used, alignment);
    usize new_offset = offset + size;
    if (new_offset > m->reserve_size) {
        return NULL;
    }

    if (new_offset > m->committed) {
        usize commit_size = rwlj_min(
            rwlj_align_pow2(size, m->commit_size),
            m->reserve_size - m->committed
        );
        if (commit_size) {
            rwlj_virtual_memory_commit(&mem[m->committed], commit_size);
            m->committed += commit_size;
        }
    }
    m->used = new_offset;

    return &mem[offset];
}

/*
 *  Memory Allocators
 */

/* allocator interface */

rwljAllocator_Kind
rwlj_allocator_info(rwljAllocator alloc)
{
    if (alloc.proc == rwlj_arena_allocator_proc) {
        return RWLJ_ALLOCATOR_KIND_ARENA;
    } else if (alloc.proc == rwlj_heap_allocator_proc) {
        return RWLJ_ALLOCATOR_KIND_HEAP;
    }

    return RWLJ_ALLOCATOR_KIND_UNKNOWN;
}

void *
rwlj_alloc_aligned(rwljAllocator alloc, usize size, usize alignment)
{
    void *mem = NULL;
    if (alloc.proc != NULL) {
        mem = alloc.proc(
            alloc.data, RWLJ_ALLOCATION_TYPE_ALLOC, size, alignment, NULL, 0
        );
    }

    return mem;
}

void *
rwlj_alloc(rwljAllocator alloc, usize size)
{
    return rwlj_alloc_aligned(alloc, size, RWLJ_DEFAULT_ALIGNMENT);
}

void *
rwlj_resize_aligned(
    rwljAllocator alloc,
    void *old_mem,
    usize old_size,
    usize new_size,
    usize alignment
)
{
    void *mem = NULL;
    if (alloc.proc != NULL) {
        mem = alloc.proc(
            alloc.data,
            RWLJ_ALLOCATION_TYPE_RESIZE,
            new_size,
            alignment,
            old_mem,
            old_size
        );
    }

    return mem;
}

void *
rwlj_resize(rwljAllocator alloc, void *old_mem, usize old_size, usize new_size)
{
    return rwlj_resize_aligned(
        alloc, old_mem, old_size, new_size, RWLJ_DEFAULT_ALIGNMENT
    );
}

void
rwlj_free(rwljAllocator alloc, void *mem)
{
    if (alloc.proc != NULL) {
        alloc.proc(alloc.data, RWLJ_ALLOCATION_TYPE_FREE, 0, 0, mem, 0);
    }
}

void
rwlj_free_all(rwljAllocator alloc)
{
    if (alloc.proc != NULL) {
        alloc.proc(alloc.data, RWLJ_ALLOCATION_TYPE_FREE_ALL, 0, 0, NULL, 0);
    }
}

/* arena */

void
__rwlj_arena_init(
    rwljArena *arena,
    rwljArena_Kind kind,
    usize reserve_size,
    usize commit_size,
    void *backing_buf,
    usize alignment
)
{
    rwlj_assert(arena != NULL);
    rwlj_assert(commit_size == 0 || alignment <= commit_size);

    switch (cast(enum rwljArena_Kind) kind) {
    default: {
        rwlj_panic("invalid Arena_Kind: %ld", kind);
    }
    case RWLJ_ARENA_STATIC: {
        if (reserve_size == 0) {
            reserve_size = RWLJ_DEFAULT_ARENA_STATIC_RESERVE_SIZE;
        }
        if (commit_size == 0) {
            commit_size = RWLJ_DEFAULT_ARENA_STATIC_COMMIT_SIZE;
        }

        arena->kind = kind;
        arena->buf =
            rwlj_memory_buffer_new(reserve_size, commit_size, alignment);
        arena->min_commit = arena->buf->commit_size;
        arena->total_used = arena->buf->used;
        arena->min_reserve = arena->buf->reserve_size;

        break;
    }
    case RWLJ_ARENA_GROWING: {
        if (reserve_size == 0) {
            reserve_size = RWLJ_DEFAULT_ARENA_GROWING_RESERVE_SIZE;
        }
        if (commit_size == 0) {
            commit_size = RWLJ_DEFAULT_ARENA_GROWING_COMMIT_SIZE;
        }

        arena->kind = kind;
        arena->buf =
            rwlj_memory_buffer_new(reserve_size, commit_size, alignment);
        arena->min_commit = arena->buf->commit_size;
        arena->total_used = arena->buf->used;
        arena->min_reserve = arena->buf->reserve_size;

        break;
    }
    case RWLJ_ARENA_BUFFER: {
        rwlj_assert(backing_buf != NULL);
        rwlj_assert(reserve_size >= RWLJ_MEMORY_BUFFER_HEADER);

        arena->kind = kind;
        arena->buf = backing_buf;
        arena->buf->used = arena->total_used = RWLJ_MEMORY_BUFFER_HEADER;
        arena->buf->reserve_size = arena->min_reserve = reserve_size;
        arena->buf->commit_size = arena->min_commit = reserve_size;
        arena->buf->committed = arena->min_commit;
        arena->buf->prev = NULL;

        break;
    }
    }
}

void
__rwlj_arena_init_opts(
    rwljArena *arena,
    rwljArena_Kind kind,
    struct rwljArena_Opts opts
)
{
    rwlj_assert(kind == RWLJ_ARENA_GROWING || kind == RWLJ_ARENA_STATIC);
    __rwlj_arena_init(
        arena, kind, opts.reserve_size, opts.commit_size, NULL, opts.alignment
    );
}

void
rwlj_arena_init_buffer(rwljArena *arena, void *backing_buf, usize buf_size)
{
    __rwlj_arena_init(
        arena,
        RWLJ_ARENA_BUFFER,
        buf_size,
        0,
        backing_buf,
        RWLJ_DEFAULT_ALIGNMENT
    );
}

RWLJ_ALLOCATOR_PROC(rwlj_arena_allocator_proc)
{
    rwlj_assert(allocator_data != NULL);

    rwljArena *arena = allocator_data;

    switch (cast(enum rwljAllocation_Type) type) {
    case RWLJ_ALLOCATION_TYPE_ALLOC: {
        return rwlj_arena_alloc_aligned(arena, size, alignment);
    }
    case RWLJ_ALLOCATION_TYPE_RESIZE: {
        return rwlj_arena_resize_aligned(
            arena, old_mem, old_size, size, alignment
        );
    }
    case RWLJ_ALLOCATION_TYPE_FREE: {
        rwlj_no_op();
        break;
    }
    case RWLJ_ALLOCATION_TYPE_FREE_ALL: {
        rwlj_arena_free_all(arena);
        break;
    }
    }

    return NULL;
}

rwljAllocator
rwlj_arena_allocator(rwljArena *arena)
{
    rwljAllocator allocator = { 0 };
    if (arena == NULL) {
        return allocator;
    }
    allocator.data = arena;
    allocator.proc = rwlj_arena_allocator_proc;

    return allocator;
}

void *
rwlj_arena_alloc_aligned(rwljArena *arena, usize size, usize alignment)
{
    rwlj_assert(arena != NULL);
    rwlj_assert(alignment <= arena->min_commit);

    if (size == 0) {
        return NULL;
    }

    usize previously_used = arena->buf->used;
    void *allocation = rwlj_memory_buffer_alloc(arena->buf, size, alignment);
    switch (cast(enum rwljArena_Kind) arena->kind) {
    default: {
        rwlj_panic("Invalid rwljArena_Kind");

        break;
    }
    case RWLJ_ARENA_STATIC: {
        if (allocation != NULL) {
            arena->total_used = arena->buf->used;
        }

        break;
    }
    case RWLJ_ARENA_GROWING: {
        usize alloc_size = 0;
        if (allocation == NULL) {
            usize reserve_size = arena->min_reserve;
            usize commit_size = arena->min_commit;
            usize page_size = rwlj_virtual_memory_page_size();
            if (size > reserve_size) {
                reserve_size = rwlj_align_pow2(
                    size + RWLJ_MEMORY_BUFFER_HEADER, page_size
                );
                commit_size = reserve_size;
            } else if (size > commit_size) {
                commit_size = rwlj_align_pow2(size, page_size);
            }

            rwljMemory_Buffer *new_mem_block =
                rwlj_memory_buffer_new(reserve_size, commit_size, alignment);
            if (new_mem_block == NULL) {
                break;
            }
            new_mem_block->prev = arena->buf;
            arena->buf = new_mem_block;

            allocation = rwlj_memory_buffer_alloc(arena->buf, size, alignment);
            if (allocation == NULL) {
                break;
            }
            alloc_size = arena->buf->used;
        } else {
            // Mostly to avoid overflow
            if (previously_used > arena->buf->used) {
                alloc_size = previously_used - arena->buf->used;
            } else {
                alloc_size = arena->buf->used - previously_used;
            }
        }
        arena->total_used += alloc_size;

        break;
    }
    case RWLJ_ARENA_BUFFER: {
        if (allocation != NULL) {
            arena->total_used = arena->buf->used;
        }

        break;
    }
    }

    if (allocation != NULL) {
        rwlj_memory_zero(allocation, size);
    }

    return allocation;
}

void *
rwlj_arena_alloc(rwljArena *arena, usize size)
{
    return rwlj_arena_alloc_aligned(arena, size, RWLJ_DEFAULT_ALIGNMENT);
}

void *
rwlj_arena_resize_aligned(
    rwljArena *arena,
    void *old_memory,
    usize old_size,
    usize new_size,
    usize alignment
)
{
    rwlj_assert(arena != NULL);
    rwlj_assert(alignment <= arena->min_commit);

    if (old_memory == NULL || old_size == 0) {
        return rwlj_arena_alloc_aligned(arena, new_size, alignment);
    }

    if (old_size == new_size) {
        return old_memory;
    }

    // Sanity check
    if (new_size == 0 ||
        arena->buf->used - RWLJ_MEMORY_BUFFER_HEADER < old_size) {
        return NULL;
    }

    u8 *old_mem = old_memory;
    u8 *mem = cast(u8 *) arena->buf;
    usize offset = arena->buf->used - old_size;

    // Out of bounds
    if (old_mem < mem || old_mem >= &mem[arena->buf->reserve_size] ||
        old_mem != &mem[offset] || old_size > arena->buf->reserve_size) {
        return NULL;
    }

    if (offset + new_size > arena->buf->reserve_size) {
        return rwlj_arena_alloc_aligned(arena, new_size, alignment);
    }

    usize committed = arena->buf->committed;
    if (offset + new_size > committed) {
        usize commit_size = rwlj_min(
            rwlj_align_pow2(new_size - old_size, arena->min_commit),
            arena->buf->reserve_size - committed
        );
        if (commit_size) {
            rwlj_virtual_memory_commit(&mem[committed], commit_size);
            arena->buf->committed += commit_size;
        }
    }

    arena->buf->used = arena->buf->used + new_size - old_size;
    arena->total_used = arena->total_used + new_size - old_size;

    return old_mem;
}

void *
rwlj_arena_resize(
    rwljArena *arena,
    void *old_mem,
    usize old_size,
    usize new_size
)
{
    return rwlj_arena_resize_aligned(
        arena, old_mem, old_size, new_size, RWLJ_DEFAULT_ALIGNMENT
    );
}

void
rwlj_arena_free_all(rwljArena *arena)
{
    rwlj_assert(arena != NULL);

    rwljMemory_Buffer *buf = arena->buf;
    if (buf == NULL) {
        return;
    }

    if (arena->kind != RWLJ_ARENA_BUFFER) {
        while (buf != NULL && buf->prev != NULL) {
            rwljMemory_Buffer *freed = buf;
            buf = buf->prev;
            rwlj_memory_buffer_free(freed);
        }

        u8 *mem = cast(u8 *) buf;
        rwlj_virtual_memory_decommit(
            &mem[arena->min_commit], buf->committed - arena->min_commit
        );
        buf->committed = buf->commit_size = arena->min_commit;
        arena->buf = buf;
    }

    arena->total_used = buf->used = RWLJ_MEMORY_BUFFER_HEADER;
}

void
rwlj_arena_destroy(rwljArena *arena)
{
    rwlj_assert(arena != NULL);

    if (arena->kind != RWLJ_ARENA_BUFFER) {
        rwlj_arena_free_all(arena);
        rwlj_memory_buffer_free(arena->buf);
        arena->buf = NULL;
    }

    arena->kind = -1;
    arena->min_reserve = arena->min_commit = arena->total_used = 0;
}

rwljArena_Temp
rwlj_arena_temp_begin(rwljArena *arena)
{
    rwlj_assert(arena != NULL);

    return (rwljArena_Temp){
        .arena = arena,
        .buf = arena->buf,
        .used = arena->buf->used,
        .total_used = arena->total_used,
    };
}

void
rwlj_arena_temp_end(rwljArena_Temp temp_arena)
{
    rwlj_assert(temp_arena.arena != NULL);

    rwljMemory_Buffer *buf = temp_arena.arena->buf;
    if (buf == NULL) {
        return;
    }

    bool found = false;
    for (; buf != NULL; buf = buf->prev) {
        found = buf == temp_arena.buf;
        if (found) {
            buf->used = temp_arena.used;
            temp_arena.arena->total_used = temp_arena.total_used;
            temp_arena.arena->buf = buf;

            break;
        }

        rwljMemory_Buffer *freed = buf;
        rwlj_memory_buffer_free(freed);
    }
}

/* heap */

// >aligned_malloc
// >no aligned_realloc
// >mfw
RWLJ_ALLOCATOR_PROC(rwlj_heap_allocator_proc)
{
    rwlj_unused(alignment);
    rwlj_unused(allocator_data);
    rwlj_unused(old_size);

    switch (cast(enum rwljAllocation_Type) type) {
    case RWLJ_ALLOCATION_TYPE_ALLOC: {
        return malloc(size);
    }
    case RWLJ_ALLOCATION_TYPE_RESIZE: {
        return realloc(old_mem, size);
    }
    case RWLJ_ALLOCATION_TYPE_FREE: {
        free(old_mem);
        break;
    }
    case RWLJ_ALLOCATION_TYPE_FREE_ALL: {
        rwlj_no_op();
        break;
    }
    }

    return NULL;
}

rwljAllocator
rwlj_heap_allocator(void)
{
    rwljAllocator allocator = { .proc = rwlj_heap_allocator_proc };

    return allocator;
}

/*
 *  Data Structures
 */

/* slices and dynamic arrays */

bool
__rwlj_array_resize(rwljArray_I64 *array, isize new_capacity)
{
    if (new_capacity == 0) {
        return false;
    }

    if (array->kind == RWLJ_ARRAY_FIXED) {
        // Reserve is a no op
        if (new_capacity > array->capacity || new_capacity < 0) {
            return false;
        }
        array->capacity = new_capacity;
        return true;
    }

    void *curr_data = array->data;
    usize array_curr_size = cast(usize) array->capacity * array->item_size;
    isize array_new_capacity = new_capacity;
    usize array_new_size = cast(usize) array_new_capacity * array->item_size;

    if (rwlj_allocator_info(array->alloc) == RWLJ_ALLOCATOR_KIND_ARENA) {
        rwljArena *arena = array->alloc.data;
        rwljMemory_Buffer *buf = arena->buf;
        usize arena_new_used_size =
            buf->used - array_curr_size + array_new_size;
        if (arena_new_used_size > buf->reserve_size) {
            usize rest = buf->reserve_size - buf->used;
            array_new_capacity =
                array->capacity + cast(isize)(rest / array->item_size);

            // Array doesn't get resized
            if (array_new_capacity == array->capacity) {
                return false;
            }
            array_new_size = cast(usize) array_new_capacity * array->item_size;
        }
    }

    array->data =
        rwlj_resize(array->alloc, array->data, array_curr_size, array_new_size);
    rwlj_assert(array->data != NULL);

    array->capacity = array_new_capacity;
    if (curr_data != NULL && array->data != curr_data) {
        rwlj_memory_move(
            array->data, curr_data, cast(usize) array->len * array->item_size
        );
    }

    return true;
}

/* hashmaps */

// hashing

u64
rwlj_murmur_hash_64_seed(void const *data_, usize size, u64 seed)
{
    u64 const m = 0xc6a4a7935bd1e995ULL;
    i32 const r = 47;

    u64 h = seed ^ (size * m);

    u64 const *data = cast(u64 const *) data_;
    u8 const *data2 = cast(u8 const *) data_;
    u64 const *end = data + (size / 8);

    while (data != end) {
        u64 k = *data++;

        k *= m;
        k ^= k >> r;
        k *= m;

        h ^= k;
        h *= m;
    }

    switch (size & 7) {
    case 7:
        h ^= cast(u64)(data2[6]) << 48;
        // fallthrough
    case 6:
        h ^= cast(u64)(data2[5]) << 40;
        // fallthrough
    case 5:
        h ^= cast(u64)(data2[4]) << 32;
        // fallthrough
    case 4:
        h ^= cast(u64)(data2[3]) << 24;
        // fallthrough
    case 3:
        h ^= cast(u64)(data2[2]) << 16;
        // fallthrough
    case 2:
        h ^= cast(u64)(data2[1]) << 8;
        // fallthrough
    case 1:
        h ^= cast(u64)(data2[0]);
        h *= m;
    };

    h ^= h >> r;
    h *= m;
    h ^= h >> r;

    return h;
}

u64
rwlj_murmur_hash_64(void const *data, usize size)
{
    return rwlj_murmur_hash_64_seed(data, size, RWLJ_MURMUR_DEFAULT_SEED);
}

RWLJ_MAP_PROC(rwlj_map_proc_mem)
{
    u64 res = 0;
    switch (cast(enum rwljMap_Proc_Op) op) {
    default:
        rwlj_not_implemented();
    case RWLJ_MAP_PROC_OP_HASH:
        if (a != NULL) {
            u8 *mem = cast(u8 *) a;
            res = rwlj_murmur_hash_64(mem, size);
        }

        break;
    case RWLJ_MAP_PROC_OP_COMPARE:
        if (a != NULL && b != NULL) {
            res = !rwlj_memory_compare(a, b, size);
        }

        break;
    }

    return res;
}

RWLJ_MAP_PROC(rwlj_map_proc_string)
{
    rwlj_unused(size);

    u64 res = 0;
    switch (cast(enum rwljMap_Proc_Op) op) {
    default:
        rwlj_not_implemented();
    case RWLJ_MAP_PROC_OP_HASH:
        if (a != NULL) {
            rwljString *s = cast(rwljString *) a;
            res = rwlj_murmur_hash_64(s->data, cast(usize) s->len);
        }

        break;
    case RWLJ_MAP_PROC_OP_COMPARE:
        if (a != NULL && b != NULL) {
            rwljString *as = cast(rwljString *) a;
            rwljString *bs = cast(rwljString *) b;
            res = rwlj_string_are_equal(*as, *bs);
        }

        break;
    }

    return res;
}

RWLJ_MAP_PROC(rwlj_map_proc_cstring)
{
    rwlj_unused(size);

    u64 res = 0;
    switch (cast(enum rwljMap_Proc_Op) op) {
    default:
        rwlj_not_implemented();
    case RWLJ_MAP_PROC_OP_HASH:
        if (a != NULL) {
            char *s = *cast(char **) a;
            res = rwlj_murmur_hash_64(s, cast(usize) rwlj_cstring_len(s, -1));
        }

        break;
    case RWLJ_MAP_PROC_OP_COMPARE:
        if (a != NULL && b != NULL) {
            char *as = *cast(char **) a;
            char *bs = *cast(char **) b;
            res = rwlj_cstring_are_equal(as, bs, 0);
        }

        break;
    }

    return res;
}

/*
 *  Unicode
 */

bool
rwlj_unicode_is_surrogate(rwljRune rune)
{
    return rwlj_is_between(cast(u32) rune, RWLJ_UTF16_SHILO, RWLJ_UTF16_SLOHI);
}

// clang-format off

// Leading byte table lookup. If 0xC1, it's an ASCII byte. If 0xF1, it's a
// invalid byte. Otherwise, a byte whose valid range and codepoint size is
// encoded in the first and last 4 bits respectively
u8 const __rwlj_leading_type[256] = {
	[0x00] = 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1,
	[0x10] = 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1,
	[0x20] = 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1,
	[0x30] = 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1,
	[0x40] = 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1,
	[0x50] = 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1,
	[0x60] = 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1,
	[0x70] = 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1, 0xC1,
	[0x80] = 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1,
	[0x90] = 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1,
	[0xA0] = 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1,
	[0xB0] = 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1,
	[0xC0] = 0xF1, 0xF1, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
	[0xD0] = 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
	[0xE0] = 0x13, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x23, 0x03, 0x03,
	[0xF0] = 0x34, 0x04, 0x04, 0x04, 0x44, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1, 0xF1,
};
// clang-format on

rwljRange_U8 __rwlj_utf8_valid_ranges[] = {
    { .min = RWLJ_UTF8_CBLO, .max = RWLJ_UTF8_CBHI },
    { .min = 0xA0, .max = RWLJ_UTF8_CBHI },
    { .min = RWLJ_UTF8_CBLO, .max = 0x9F },
    { .min = 0x90, .max = RWLJ_UTF8_CBHI },
    { .min = RWLJ_UTF8_CBLO, .max = 0x8F },
};

bsize
rwlj_utf8_rune_len(rwljRune rune)
{
    u32 cp = cast(u32) rune;
    isize len = -1;

    if (cp <= RWLJ_UTF8_1BYTE_MAX) {
        len = 1;
    } else if (cp <= RWLJ_UTF8_2BYTE_MAX) {
        len = 2;
    } else if (rwlj_unicode_is_surrogate(rune)) {
        // Invalid codepoint
    } else if (cp <= RWLJ_UTF8_3BYTE_MAX) {
        len = 3;
    } else if (cp <= RWLJ_UTF8_4BYTE_MAX) {
        len = 4;
    }

    return len;
}

isize
rwlj_utf8_encode_rune(rwljSlice_U8 buf, rwljRune rune)
{
    u8 buffer[4] = { 0 };
    isize len = rwlj_utf8_rune_len(rune);
    u32 cp = cast(u32) rune;

    if (len == 1) {
        // ASCII

        buffer[0] = cast(u8) cp;
    } else if (len == 2) {
        buffer[0] = cast(u8)(cp >> 6) | RWLJ_UTF8_MASKH2;
        buffer[1] = cast(u8)(cp & RWLJ_UTF8_MASKLCB) | RWLJ_UTF8_MASKHCB;
    } else if (len == 3) {
        buffer[0] = cast(u8)(cp >> 12) | RWLJ_UTF8_MASKH3;
        buffer[1] = cast(u8)((cp >> 6) & RWLJ_UTF8_MASKLCB) | RWLJ_UTF8_MASKHCB;
        buffer[2] = cast(u8)(cp & RWLJ_UTF8_MASKLCB) | RWLJ_UTF8_MASKHCB;
    } else if (len == 4) {
        buffer[0] = cast(u8)(cp >> 18) | RWLJ_UTF8_MASKH4;
        buffer[1] =
            cast(u8)((cp >> 12) & RWLJ_UTF8_MASKLCB) | RWLJ_UTF8_MASKHCB;
        buffer[2] = cast(u8)((cp >> 6) & RWLJ_UTF8_MASKLCB) | RWLJ_UTF8_MASKHCB;
        buffer[3] = cast(u8)(cp & RWLJ_UTF8_MASKLCB) | RWLJ_UTF8_MASKHCB;
    } else {
        // Invalid

        len = 3;
        buffer[0] = (RWLJ_RUNE_INVALID >> 12) | RWLJ_UTF8_MASKH3;
        buffer[1] =
            ((RWLJ_RUNE_INVALID >> 6) & RWLJ_UTF8_MASKLCB) | RWLJ_UTF8_MASKHCB;
        buffer[2] = (RWLJ_RUNE_INVALID & RWLJ_UTF8_MASKLCB) | RWLJ_UTF8_MASKHCB;
    }
    len = rwlj_min(len, buf.len);
    rwlj_memory_copy(buf.data, buffer, cast(usize) len);

    return len;
}

isize
rwlj_utf8_decode_rune(rwljSlice_U8 buf, rwljRune *rune)
{
    *rune = RWLJ_RUNE_INVALID;
    isize len = 1;

    if (buf.len < 1) {
        return len;
    }

    // Map leading byte
    u8 b0 = buf.data[0];
    u8 leading = __rwlj_leading_type[b0];

    // Invalid codepoint, skip
    if (leading == 0xF1) {
        return len;
    }
    // ASCII codepoint, skip
    if (leading == 0xC1) {
        *rune = b0;
        return len;
    }

    isize size = cast(isize)(leading & 0x07);
    if (size > buf.len) {
        return len;
    }

    rwljRange_U8 range = __rwlj_utf8_valid_ranges[leading >> 4];

    // Extract continuation bytes
    u8 b1 = buf.data[1];
    if (!rwlj_is_between(b1, range.min, range.max)) {
        return len;
    }
    if (size == 2) {
        *rune = cast(rwljRune)(
            (b0 & RWLJ_UTF8_MASKL2) << 6 | (b1 & RWLJ_UTF8_MASKLCB)
        );
        return size;
    }

    u8 b2 = buf.data[2];
    if (!rwlj_is_between(b2, RWLJ_UTF8_CBLO, RWLJ_UTF8_CBHI)) {
        return len;
    }
    if (size == 3) {
        *rune = cast(rwljRune)(
            (b0 & RWLJ_UTF8_MASKL3) << 12 | (b1 & RWLJ_UTF8_MASKLCB) << 6 |
            (b2 & RWLJ_UTF8_MASKLCB)
        );
        return size;
    }

    u8 b3 = buf.data[3];
    if (!rwlj_is_between(b3, RWLJ_UTF8_CBLO, RWLJ_UTF8_CBHI)) {
        return len;
    }
    if (size == 4) {
        *rune = cast(rwljRune)(
            (b0 & RWLJ_UTF8_MASKL4) << 18 | (b1 & RWLJ_UTF8_MASKLCB) << 12 |
            (b2 & RWLJ_UTF8_MASKLCB) << 6 | (b3 & RWLJ_UTF8_MASKLCB)
        );
        return size;
    }

    return len;
}

isize
rwlj_utf8_encode(rwljSlice_U8 dst, rwljSlice_Rune src)
{
    isize dst_len = 0;
    isize src_len = 0;
    while (dst_len < dst.len && src_len < src.len) {
        // ASCII
        if (src.data[src_len] <= cast(u8) RWLJ_UTF8_1BYTE_MAX) {
            dst.data[dst_len] = cast(u8) src.data[src_len];
            dst_len += 1;
            src_len += 1;

            continue;
        }

        dst_len += rwlj_utf8_encode_rune(
            cast(rwljSlice_U8) rwlj_slice(&dst, dst_len, dst.len),
            src.data[src_len]
        );
        src_len += 1;
    }

    return dst_len;
}

isize
rwlj_utf8_decode(rwljSlice_Rune dst, rwljSlice_U8 src)
{
    isize dst_len = 0;
    isize src_len = 0;
    while (dst_len < dst.len && src_len < src.len) {
        // ASCII
        if (src.data[src_len] <= cast(u8) RWLJ_UTF8_1BYTE_MAX) {
            dst.data[dst_len] = src.data[src_len];
            src_len += 1;
            dst_len += 1;

            continue;
        }

        src_len += rwlj_utf8_decode_rune(
            cast(rwljSlice_U8) rwlj_slice(&src, src_len, src.len),
            &dst.data[dst_len]
        );
        dst_len += 1;
    }

    return dst_len;
}

bool
rwlj_utf8_validate(rwljSlice_U8 s)
{
    isize i = 0;
    while (i < s.len) {
        u8 b0 = cast(u8) s.data[i];
        u8 leading = __rwlj_leading_type[b0];
        if (leading == 0xF1) {
            return false;
        }
        if (leading == 0xC1) {
            i += 1;

            continue;
        }
        isize size = cast(isize)(leading & 0x07);
        if (i + size > s.len) {
            return false;
        }

        rwljRange_U8 range = __rwlj_utf8_valid_ranges[leading >> 4];

        u8 b1 = cast(u8) s.data[i + 1];
        if (!rwlj_is_between(b1, range.min, range.max)) {
            return false;
        }
        if (size == 2) {
            i += size;

            continue;
        }

        u8 b2 = cast(u8) s.data[i + 2];
        if (!rwlj_is_between(b2, RWLJ_UTF8_CBLO, RWLJ_UTF8_CBHI)) {
            return false;
        }
        if (size == 3) {
            i += size;

            continue;
        }

        u8 b3 = cast(u8) s.data[i + 3];
        if (!rwlj_is_between(b3, RWLJ_UTF8_CBLO, RWLJ_UTF8_CBHI)) {
            return false;
        }
        if (size == 4) {
            i += size;

            continue;
        }

        return false;
    }

    return true;
}

bsize
rwlj_utf16_rune_len(rwljRune rune)
{
    u32 cp = cast(u32) rune;
    isize len = -1;

    if (rwlj_unicode_is_surrogate(rune)) {
        // Invalid codepoint
    } else if (cp < RWLJ_UTF16_2BYTE_MAX) {
        len = 1;
    } else if (cp <= RWLJ_UTF16_4BYTE_MAX) {
        len = 2;
    }

    return len;
}

isize
rwlj_utf16_encode_rune(rwljSlice_U16 buf, rwljRune rune)
{
    u16 buffer[2] = { 0 };
    isize len = rwlj_utf16_rune_len(rune);
    u32 cp = cast(u32) rune;

    if (len == 1) {
        buffer[0] = cast(u16) cp;
    } else if (len == 2) {
        cp -= RWLJ_UTF16_2BYTE_MAX;
        buffer[0] = ((cp >> 10) & RWLJ_UTF16_MASK) | RWLJ_UTF16_SHILO;
        buffer[1] = (cp & RWLJ_UTF16_MASK) | RWLJ_UTF16_SLOLO;
    } else {
        len = 1;
        buffer[0] = cast(u16) RWLJ_RUNE_INVALID;
    }
    len = rwlj_min(len, buf.len);
    rwlj_memory_copy(buf.data, buffer, cast(usize) len * 2);

    return len;
}

isize
rwlj_utf16_decode_rune(rwljSlice_U16 s, rwljRune *rune)
{
    *rune = RWLJ_RUNE_INVALID;
    isize len = 1;
    if (s.len < 1) {
        return len;
    }

    u16 w1 = rwlj_slice_get(&s, 0);
    u16 w2 = rwlj_slice_get(&s, 1);
    if (!rwlj_unicode_is_surrogate(cast(rwljRune) w1)) {
        *rune = cast(rwljRune) w1;
    } else if (
        rwlj_is_between(w1, RWLJ_UTF16_SHILO, RWLJ_UTF16_SHIHI) &&
        rwlj_is_between(w2, RWLJ_UTF16_SLOLO, RWLJ_UTF16_SLOHI - 1)
    ) {
        *rune = cast(rwljRune)(
            ((w1 - RWLJ_UTF16_SHILO) << 10 | (w2 - RWLJ_UTF16_SLOLO)) +
            RWLJ_UTF16_2BYTE_MAX
        );
        len = 2;
    }

    return len;
}

isize
rwlj_utf16_encode(rwljSlice_U16 dst, rwljSlice_Rune src)
{
    isize dst_len = 0;
    isize src_len = 0;

    while (dst_len < dst.len && src_len < src.len) {
        if (src.data[src_len] < RWLJ_UTF16_2BYTE_MAX) {
            dst.data[dst_len] = cast(u16) src.data[src_len];
            dst_len += 1;
            src_len += 1;

            continue;
        }

        dst_len += rwlj_utf16_encode_rune(
            cast(rwljSlice_U16) rwlj_slice(&dst, dst_len, dst.len),
            src.data[src_len]
        );
        src_len += 1;
    }

    return dst_len;
}

isize
rwlj_utf16_decode(rwljSlice_Rune dst, rwljSlice_U16 src)
{
    isize dst_len = 0;
    isize src_len = 0;
    while (dst_len < dst.len && src_len < src.len) {
        if (!rwlj_unicode_is_surrogate(cast(rwljRune) src.data[src_len])) {
            dst.data[dst_len] = cast(rwljRune) src.data[src_len];
            src_len += 1;
            dst_len += 1;

            continue;
        }

        src_len += rwlj_utf16_decode_rune(
            cast(rwljSlice_U16) rwlj_slice(&src, src_len, src.len),
            &dst.data[dst_len]
        );
        dst_len += 1;
    }

    return dst_len;
}

bool
rwlj_utf16_validate(rwljSlice_U16 s)
{
    isize i = 0;
    while (i < s.len) {
        u16 w1 = rwlj_slice_get(&s, i);
        u16 w2 = rwlj_slice_get(&s, i + 1);
        if (!rwlj_unicode_is_surrogate(cast(rwljRune) w1)) {
            i += 1;
        } else if (
            rwlj_is_between(w1, RWLJ_UTF16_SHILO, RWLJ_UTF16_SHIHI) &&
            rwlj_is_between(w2, RWLJ_UTF16_SLOLO, RWLJ_UTF16_SLOHI - 1)
        ) {
            i += 2;
        } else {
            return false;
        }
    }

    return true;
}

isize
rwlj_utf8_from_utf16(rwljSlice_U8 dst, rwljSlice_U16 src)
{
    isize dst_len = 0;
    isize src_len = 0;
    rwljRune rune = 0;
    while (dst_len < dst.len && src_len < src.len) {
        while (src.data[src_len] <= cast(u16) RWLJ_UTF8_1BYTE_MAX) {
            dst.data[dst_len] = cast(u8) src.data[src_len];
            src_len += 1;
            dst_len += 1;
        }

        src_len += rwlj_utf16_decode_rune(
            cast(rwljSlice_U16) rwlj_slice(&src, src_len, src.len), &rune
        );
        dst_len += rwlj_utf8_encode_rune(
            cast(rwljSlice_U8) rwlj_slice(&dst, dst_len, dst.len), rune
        );
    }

    return dst_len;
}

isize
rwlj_utf16_from_utf8(rwljSlice_U16 dst, rwljSlice_U8 src)
{
    isize dst_len = 0;
    isize src_len = 0;
    rwljRune rune = 0;

    while (dst_len < dst.len && src_len < src.len) {
        if (src.data[src_len] <= cast(u8) RWLJ_UTF8_1BYTE_MAX) {
            dst.data[dst_len] = cast(u16) src.data[src_len];
            src_len += 1;
            dst_len += 1;

            continue;
        }

        src_len += rwlj_utf8_decode_rune(
            cast(rwljSlice_U8) rwlj_slice(&src, src_len, src.len), &rune
        );
        dst_len += rwlj_utf16_encode_rune(
            cast(rwljSlice_U16) rwlj_slice(&dst, dst_len, dst.len), rune
        );
    }

    return dst_len;
}

/*
 *  IO
 */

// TODO: Some way to allocate relevant file info without destroying CPU cache

rwljFile __rwlj_file_standard[RWLJ_FILE_STANDARD_COUNT] = { 0 };
bool __rwlj_file_standard_is_set = false;

#ifdef RWLJ_OS_LINUX
rwljFile *
rwlj_get_file_standard(rwljFile_Standard std)
{
    if (!__rwlj_file_standard_is_set) {
        __rwlj_file_standard[RWLJ_STDIN].fd.i = RWLJ_STDIN;
        __rwlj_file_standard[RWLJ_STDOUT].fd.i = RWLJ_STDOUT;
        __rwlj_file_standard[RWLJ_STDERR].fd.i = RWLJ_STDERR;
    }

    return &__rwlj_file_standard[std];
}

rwljFile
__rwlj_file_open(
    rwljString path,
    rwljFile_Flags flags,
    rwljFile_Error *error,
    struct __rwljAllocator_Opt alloc
)
{
    rwljAllocator allocator = alloc.alloc;
    rwljFile file = rwlj_file_invalid();

    if (path.data == NULL || path.len == 0) {
        if (error != NULL) {
            *error = RWLJ_FILE_ERROR_BAD_ADDRESS;
        }

        return file;
    }

    i32 file_flags = 0;
    if (flags & RWLJ_FILE_READ && flags & RWLJ_FILE_WRITE) {
        file_flags = O_RDWR;
    } else if (flags & RWLJ_FILE_WRITE) {
        file_flags = O_WRONLY;
    } else if (flags & RWLJ_FILE_READ) {
        file_flags = O_RDONLY;
    }

    if (flags & RWLJ_FILE_TRUNC) {
        file_flags |= O_TRUNC;
    }
    if (flags & RWLJ_FILE_CREATE) {
        file_flags |= O_CREAT;
        if (flags & RWLJ_FILE_EXCL) {
            file_flags |= O_EXCL;
            file_flags &= ~O_TRUNC;
        }
    }
    if (flags & RWLJ_FILE_APPEND) {
        file_flags |= O_APPEND;
        if (flags & RWLJ_FILE_READ) {
            file_flags |= O_RDWR;
        } else {
            file_flags |= O_WRONLY;
        }
    }

    char *filepath = rwlj_cstring_from_string(path, allocator);
    rwlj_assert(filepath != NULL);

    rwljFile_Error err = 0;
    file.fd.i = open(filepath, file_flags, 0644);
    if (!rwlj_file_is_valid(file)) {
        err = errno;
        rwlj_free(allocator, filepath);
    }

    if (!err) {
        file.filepath = filepath;
    }

    if (error != NULL) {
        *error = err;
    }

    return file;
}

isize
rwlj_file_write(rwljFile file, rwljSlice_U8 slice, rwljFile_Error *error)
{
    if (slice.data == NULL || slice.len < 0) {
        if (error != NULL) {
            *error = RWLJ_FILE_ERROR_BAD_ADDRESS;
        }

        return 0;
    }

    rwljFile_Error err = 0;
    isize res = write(file.fd.i, slice.data, cast(usize) slice.len);
    if (res == -1) {
        err = errno;
        res = 0;
    }

    if (error != NULL) {
        *error = err;
    }

    return res;
}

isize
rwlj_file_read(rwljFile file, rwljSlice_U8 slice, rwljFile_Error *error)
{
    if (slice.data == NULL || slice.len < 0) {
        if (error != NULL) {
            *error = RWLJ_FILE_ERROR_BAD_ADDRESS;
        }

        return 0;
    }

    rwljFile_Error err = 0;
    isize res = read(file.fd.i, slice.data, cast(usize) slice.len);
    if (res == -1) {
        err = errno;
        res = 0;
    }

    if (error != NULL) {
        *error = err;
    }

    return res;
}

rwljFile_Error
rwlj_file_close(rwljFile file)
{
    rwljFile_Error err = 0;
    rwlj_free(allocator, file.filepath);
    i32 res = close(file.fd.i);
    if (res == -1) {
        err = errno;
    }

    return err;
}

rwljFile_Error
__rwlj_file_delete(rwljString path, struct __rwljAllocator_Opt alloc)
{
    rwljAllocator allocator = alloc.alloc;
    char *filename = rwlj_cstring_from_string(path, allocator);

    rwljFile_Error err = 0;
    i32 res = unlink(filename);
    if (res == -1) {
        err = errno;
    }
    rwlj_free(allocator, filename);

    return err;
}
#else // RWLJ_OS_WINDOWS
rwljFile *
rwlj_get_file_standard(rwljFile_Standard std)
{
    if (!__rwlj_file_standard_is_set) {
        __rwlj_file_standard[RWLJ_STDIN].fd.p = GetStdHandle(STD_INPUT_HANDLE);
        __rwlj_file_standard[RWLJ_STDOUT].fd.p =
            GetStdHandle(STD_OUTPUT_HANDLE);
        __rwlj_file_standard[RWLJ_STDERR].fd.p = GetStdHandle(STD_ERROR_HANDLE);
    }

    return &__rwlj_file_standard[std];
}

rwljFile
__rwlj_file_open(
    rwljString path,
    rwljFile_Flags flags,
    rwljFile_Error *error,
    struct __rwljAllocator_Opt alloc
)
{
    rwljAllocator allocator = alloc.alloc;
    rwljFile_Error = 0;
    rwljFile file = rwlj_file_invalid();

    if (path.data == NULL || path.len == 0) {
        if (error != NULL) {
            *error = RWLJ_FILE_ERROR_BAD_ADDRESS;
        }

        return file;
    }

    DWORD desired_access = 0;
    DWORD share_mode = FILE_SHARE_READ;
    SECURITY_ATTRIBUTES security_attributes = {
        sizeof(security_attributes),
        NULL,
        false,
    };
    DWORD creation_disposition = OPEN_EXISTING;

    if (flags & RWLJ_FILE_WRITE) {
        desired_access = GENERIC_WRITE;
        share_mode = FILE_SHARE_READ;
    }
    if (flags & RWLJ_FILE_APPEND) {
        desired_access = FILE_APPEND_DATA;
        share_mode = FILE_SHARE_READ;
    }
    if (flags & RWLJ_FILE_READ) {
        desired_access |= GENERIC_READ;
        share_mode = FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE;
    }

    if (flags & RWLJ_FILE_TRUNC) {
        creation_disposition = TRUNCATE_EXISTING;
    }
    if (flags & RWLJ_FILE_CREATE) {
        creation_disposition = OPEN_ALWAYS;
        if (flags & RWLJ_FILE_EXCL) {
            creation_disposition = CREATE_NEW;
        }
        if (flags & RWLJ_FILE_TRUNC) {
            creation_disposition = CREATE_ALWAYS;
        }
    }
    if (flags & RWLJ_FILE_INHERITABLE) {
        security_attributes.bInheritHandle = true;
    }

    i32 len =
        MultiByteToWideChar(CP_UTF8, 0, path.data, cast(i32) path.len, NULL, 0);
    if (len > 0) {
        WCHAR *filepath = rwlj_alloc(allocator, cast(usize) len + 1);
        rwlj_assert(filepath != NULL);

        MultiByteToWideChar(
            CP_UTF8, 0, path.data, cast(i32) path.len, filepath, len + 1
        );
        filepath[len] = '\0';

        file.fd.p = CreateFileW(
            filepath,
            desired_access,
            share_mode,
            &security_attributes,
            creation_disposition,
            0,
            NULL
        );
        if (!rwlj_file_is_valid(file)) {
            err = GetLastError();
        }

        rwlj_free(allocator, filepath);
    }

    if (!err) {
        file.filepath = rwlj_cstring_from_string(path, allocator);
        rwlj_assert(file.filepath != NULL);
    }

    if (error != NULL) {
        *error = err;
    }

    return file;
}

isize
rwlj_file_write(rwljFile file, rwljSlice_U8 slice, rwljFile_Error *error)
{
    if (slice.data == NULL || slice.len < 0) {
        if (error != NULL) {
            *error = RWLJ_FILE_ERROR_BAD_ADDRESS;
        }

        return 0;
    }

    rwljFile_Error err = 0;
    DWORD bytes_written = 0;
    if (!WriteFile(
            file.fd.p, slice.data, cast(DWORD) slice.len, &bytes_written, NULL
        )) {
        err = GetLastError();
    }

    if (error != NULL) {
        *error = err;
    }

    return bytes_written;
}

isize
rwlj_file_read(rwljFile file, rwljSlice_U8 slice)
{
    if (slice.data == NULL || slice.len < 0) {
        if (error != NULL) {
            *error = RWLJ_FILE_ERROR_BAD_ADDRESS;
        }

        return 0;
    }

    rwljFile_Error err = 0;
    DWORD bytes_read = 0;
    if (!ReadFile(
            rwlj_file_to_fd(file),
            slice.data,
            cast(DWORD) slice.len,
            &bytes_read,
            NULL
        )) {
        err = GetLastError();
    }

    if (error != NULL) {
        *error = err;
    }

    return bytes_read;
}

rwljFile_Error
rwlj_file_close(rwljFile file)
{
    rwljFile_Error err = 0;
    if (!CloseHandle(rwlj_file_to_fd(file))) {
        err = GetLastError();
    }

    return err;
}

rwljFile_Error
__rwlj_file_delete(rwljString path, struct __rwljAllocator_Opt alloc)
{
    rwljAllocator allocator = alloc.alloc;
    rwljFile_Error err = 0;
    i32 len =
        MultiByteToWideChar(CP_UTF8, 0, path.data, cast(i32) path.len, NULL, 0);
    if (len > 0) {
        WCHAR *filepath = rwlj_alloc(allocator, cast(usize) len + 1);
        rwlj_assert(filepath != NULL);

        MultiByteToWideChar(
            CP_UTF8, 0, path.data, cast(i32) path.len, filepath, len + 1
        );
        filepath[len] = '\0';

        if (!DeleteFileW(filepath)) {
            err = GetLastError();
        }

        rwlj_free(allocator, filepath);
    }

    return err;
}
#endif

/*
 *  Sockets
 */

// TODO: Propagate socket inheritability to connection sockets (is this a
// good idea?)

rwljSocket_Endpoint_Error
__rwlj_socket_extract_address(rwljString s, rwljSocket_Endpoint *address)
{
    switch (cast(enum rwljSocket_Family) address->kind) {
    case RWLJ_SOCKET_FAMILY_IPV4: {
        isize start = 0;
        isize port_start = rwlj_string_last_index(s, STRING(":"));
        if (port_start != -1) {
            s = rwlj_string(&s, 0, port_start);
        }

        isize parts_num = 4;
        for (isize i = 0; i < parts_num; i += 1) {
            isize end =
                rwlj_string_index(rwlj_string(&s, start, s.len), STRING("."));

            if (end == -1) {
                // Last part that doesn't end with a '.' separator
                end = s.len - start;
            }

            rwljString part = rwlj_string(&s, start, start + end);
            if (part.len > 3) {
                return RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_ADDRESS;
            }

            bool ok = false;
            u64 x = rwlj_conv_u64_from_string(part, 'u', &ok);
            if (x > RWLJ_U8_MAX || !ok) {
                return RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_ADDRESS;
            }
            address->IPV4.u8[i] = cast(u8) x;
            start += end + 1;
        }

        break;
    }
    case RWLJ_SOCKET_FAMILY_IPV6: {
        rwljString backing_parts[9] = { 0 };
        rwljArray_String parts_arr = { 0 };
        rwlj_array_init_fixed(&parts_arr, backing_parts);

        // Unspecified address
        if (rwlj_string_are_equal(s, STRING("::"))) {
            address->IPV6.u64[0] = 0;
            address->IPV6.u64[1] = 0;

            break;
        }

        // Skip address disambiguator
        if (s.data[0] == '[') {
            isize port_start = rwlj_string_last_index(s, STRING("]"));
            s = rwlj_string(&s, 1, port_start);
        }

        // Split address
        isize start = 0;
        bool has_finished = false;
        while (!has_finished) {
            isize end =
                rwlj_string_index(rwlj_string(&s, start, s.len), STRING(":"));
            // Last part that doesn't end with a ':' separator
            if (end == -1) {
                has_finished = true;
                end = s.len - start;
            }

            rwljString part = rwlj_string(&s, start, start + end);
            if (part.len > 4 || !rwlj_array_append(&parts_arr, part)) {
                return RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_ADDRESS;
            }

            start += end + 1;
        }

        // Skip parts zero compressed at boundaries
        rwljSlice_String parts = rwlj_slice(&parts_arr, 0, parts_arr.len);
        if (parts.len < 3) {
            return RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_ADDRESS;
        }
        if (rwlj_string_is_empty(&parts.data[0]) &&
            rwlj_string_is_empty(&parts.data[1])) {
            parts = cast(rwljSlice_String) rwlj_slice(&parts, 1, parts.len);
        }
        if (rwlj_string_is_empty(&parts.data[parts.len - 2]) &&
            rwlj_string_is_empty(&parts.data[parts.len - 1])) {
            parts = cast(rwljSlice_String) rwlj_slice(&parts, 0, parts.len - 1);
        }
        if (parts.len > 8) {
            return RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_ADDRESS;
        }

        // Sum parts
        isize zero_compressed = 0;
        for (isize i = 0, j = 0; i < parts.len && j < 8;) {
            // Zero compression (i.e. xx::xx...)
            //                          ^
            if (rwlj_string_is_empty(&parts.data[i])) {
                zero_compressed += 1;

                // Double zero compression, invalid address
                if (zero_compressed >= 2) {
                    return RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_ADDRESS;
                }

                isize parts_non_zeroed = parts.len - 1;
                isize parts_zeroed = 8 - parts_non_zeroed;
                j += parts_zeroed;
                i += 1;

                continue;
            }

            bool ok = false;
            u64 doublet = rwlj_conv_u64_from_string(parts.data[i], 'x', &ok);
            // Is this even possible?
            if (doublet > RWLJ_U16_MAX || !ok) {
                return RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_ADDRESS;
            }

            // Network byte order
            u16 x = cast(u16)(doublet >> 8 | doublet << 8);
            address->IPV6.u16[j] = x;
            i += 1;
            j += 1;
        }

        break;
    }
    case RWLJ_SOCKET_FAMILY_UNIX:
        rwlj_not_implemented();
    }

    return RWLJ_SOCKET_ENDPOINT_ERROR_NONE;
}

rwljSocket_Endpoint_Error
rwlj_socket_endpoint_from_string(rwljString s, rwljSocket_Endpoint *endpoint)
{
    if (s.len <= 0 || s.len > RWLJ_IPV6_MAX_ADDRESS_PORT_LEN) {
        return RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_ADDRESS;
    }

    if (rwlj_string_count(s, STRING(":")) >= 2) {
        endpoint->kind = RWLJ_SOCKET_FAMILY_IPV6;
    } else {
        endpoint->kind = RWLJ_SOCKET_FAMILY_IPV4;
        if (s.len > RWLJ_IPV4_MAX_ADDRESS_PORT_LEN) {
            return RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_ADDRESS;
        }
    }

    isize port_start = rwlj_string_last_index(s, STRING(":"));
    bool ok = false;
    usize port = rwlj_conv_u64_from_string(
        rwlj_string(&s, port_start + 1, s.len), 'u', &ok
    );
    if (port > RWLJ_U16_MAX || port == 0 || !ok) {
        return RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_PORT;
    }
    endpoint->port = rwlj_socket_network_byte_order_u16(cast(u16) port);

    return __rwlj_socket_extract_address(
        rwlj_string(&s, 0, port_start), endpoint
    );
}

rwljSocket_Endpoint_Error
rwlj_socket_endpoint_from_string_port(
    rwljString s,
    u16 port,
    rwljSocket_Endpoint *endpoint
)
{
    if (s.len <= 0 || s.len > RWLJ_IPV6_MAX_ADDRESS_LEN) {
        return RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_ADDRESS;
    }

    if (rwlj_string_count(s, STRING(":")) >= 2) {
        endpoint->kind = RWLJ_SOCKET_FAMILY_IPV6;
    } else {
        endpoint->kind = RWLJ_SOCKET_FAMILY_IPV4;
        if (s.len > RWLJ_IPV4_MAX_ADDRESS_LEN) {
            return RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_ADDRESS;
        }
    }

    if (port == 0) {
        return RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_PORT;
    }
    endpoint->port = rwlj_socket_network_byte_order_u16(port);

    return __rwlj_socket_extract_address(s, endpoint);
}

rwljSocket_Endpoint_Error
rwlj_socket_endpoint_loopback(
    rwljSocket_Family family,
    u16 port,
    rwljSocket_Endpoint *endpoint
)
{
    switch (family) {
    case RWLJ_SOCKET_FAMILY_IPV4: {
        u8 loopback[] = RWLJ_SOCKET_IPV4_LOOPBACK;
        for (isize i = 0, n = rwlj_count_of(loopback); i < n; i += 1) {
            endpoint->IPV4.u8[i] = loopback[i];
        }

        break;
    }
    case RWLJ_SOCKET_FAMILY_IPV6: {
        u16 loopback[8] = RWLJ_SOCKET_IPV6_LOOPBACK;
        for (isize i = 0, n = rwlj_count_of(loopback); i < n; i += 1) {
            endpoint->IPV4.u16[i] = loopback[i];
        }

        break;
    }
    default:
        return RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_FAMILY;
    }

    endpoint->port = rwlj_socket_network_byte_order_u16(port);
    endpoint->kind = family;

    return RWLJ_SOCKET_ENDPOINT_ERROR_NONE;
}

rwljSocket_Endpoint_Error
__rwlj_fill_sockaddr(
    struct sockaddr_storage *addr,
    rwljSocket_Endpoint const *endpoint
)
{
    switch (cast(enum rwljSocket_Family) endpoint->kind) {
    case RWLJ_SOCKET_FAMILY_IPV4: {
        struct sockaddr_in *addr_in = cast(struct sockaddr_in *) addr;
        addr_in->sin_family = AF_INET;
        addr_in->sin_port = endpoint->port;
        addr_in->sin_addr = (struct in_addr){ .s_addr = endpoint->IPV4.u32 };

        break;
    }
    case RWLJ_SOCKET_FAMILY_IPV6: {
        struct sockaddr_in6 *addr_in = cast(struct sockaddr_in6 *) addr;
        addr_in->sin6_family = AF_INET6;
        addr_in->sin6_port = endpoint->port;
        rwlj_memory_copy(addr_in->sin6_addr.s6_addr, endpoint->IPV6.u8, 16);

        break;
    }
    default: {
        return RWLJ_SOCKET_ENDPOINT_ERROR_INVALID_FAMILY;
    }
    }

    return RWLJ_SOCKET_ENDPOINT_ERROR_NONE;
}

rwljSocket_Error
__rwlj_socket_connect(rwljFile_Descriptor socket, rwljSocket_Endpoint const *to)
{
    if (to == NULL) {
        return RWLJ_SOCKET_ERROR_BAD_ADDRESS;
    }

    // I wish I had good unions in this language
    struct sockaddr_storage addr = { 0 };
    if (__rwlj_fill_sockaddr(&addr, to) != RWLJ_SOCKET_ENDPOINT_ERROR_NONE) {
        return RWLJ_SOCKET_ERROR_BAD_ADDRESS;
    }

    rwljSocket_Error err = 0;
    i32 res = connect(
        rwlj_fd_get(socket),
        cast(struct sockaddr *) & addr,
        cast(socklen_t) rwlj_size_of(addr)
    );
    if (res == -1) {
        err = errno;
    }

    return err;
}

rwljSocket_Error
rwlj_socket_tcp_connect(rwljSocket_TCP socket, rwljSocket_Endpoint const *to)
{
    return __rwlj_socket_connect(socket.fd, to);
}

rwljSocket_Error
rwlj_socket_udp_connect(rwljSocket_UDP socket, rwljSocket_Endpoint const *to)
{
    return __rwlj_socket_connect(socket.fd, to);
}

rwljSocket_Error
__rwlj_socket_bind(rwljFile_Descriptor socket, rwljSocket_Endpoint const *to)
{
    if (to == NULL) {
        return RWLJ_SOCKET_ERROR_BAD_ADDRESS;
    }

    struct sockaddr_storage addr = { 0 };
    if (__rwlj_fill_sockaddr(&addr, to) != RWLJ_SOCKET_ENDPOINT_ERROR_NONE) {
        return RWLJ_SOCKET_ERROR_BAD_ADDRESS;
    }

    rwljSocket_Error err = 0;
    i32 res = bind(
        rwlj_fd_get(socket),
        cast(struct sockaddr *) & addr,
        cast(socklen_t) rwlj_size_of(addr)
    );
    if (res == -1) {
        err = errno;
    }

    return err;
}

rwljSocket_Error
rwlj_socket_tcp_bind(rwljSocket_TCP socket, rwljSocket_Endpoint const *to)
{
    return __rwlj_socket_bind(socket.fd, to);
}
rwljSocket_Error
rwlj_socket_udp_bind(rwljSocket_UDP socket, rwljSocket_Endpoint const *to)
{
    return __rwlj_socket_bind(socket.fd, to);
}

rwljSocket_Error
rwlj_socket_tcp_listen(rwljSocket_TCP socket, isize connections)
{
    i32 _connections = cast(i32) connections;
    if (connections < 0) {
        _connections = RWLJ_I32_MAX;
    }

    rwljSocket_Error err = 0;
    i32 res = listen(rwlj_socket_to_fd(socket), _connections);
    if (res == -1) {
        err = errno;
    }

    return err;
}

rwljSocket_TCP
rwlj_socket_tcp_accept_peer(
    rwljSocket_TCP socket,
    rwljSocket_Endpoint *peer,
    rwljSocket_Error *error
)
{
    rwljSocket_Error err = 0;
    rwljSocket_TCP connection_socket = { 0 };
    if (peer == NULL) {
        rwlj_socket_assign_fd(
            connection_socket, accept(rwlj_socket_to_fd(socket), NULL, NULL)
        );
    } else {
        struct sockaddr_in addr = { 0 };
        socklen_t addrlen = cast(socklen_t) rwlj_size_of(addr);
        rwlj_socket_assign_fd(
            connection_socket,
            accept(
                rwlj_socket_to_fd(socket),
                cast(struct sockaddr *) & addr,
                &addrlen
            )
        );

        peer->kind = RWLJ_SOCKET_FAMILY_IPV4;
        peer->port = addr.sin_port;
        peer->IPV4.u32 = addr.sin_addr.s_addr;
    }

    if (!rwlj_socket_is_valid(connection_socket)) {
        err = errno;
    }

    if (error != NULL) {
        *error = err;
    }

    return connection_socket;
}

rwljSocket_TCP
rwlj_socket_tcp_accept(rwljSocket_TCP socket, rwljSocket_Error *error)
{
    return rwlj_socket_tcp_accept_peer(socket, NULL, error);
}

isize
rwlj_socket_tcp_recv(
    rwljSocket_TCP socket,
    rwljSlice_U8 buf,
    rwljSocket_Error *error
)
{
#ifdef RWLJ_OS_LINUX
    u8 *data = buf.data;
    usize len = cast(usize) buf.len;
#else // RWLJ_OS_WINDOWS
    char *data = cast(char *) buf.data;
    i32 len = cast(i32) buf.len;
#endif

    isize res = recv(rwlj_socket_to_fd(socket), data, len, 0);
    if (res == -1 && error != NULL) {
        *error = errno;
    }

    return res;
}

isize
rwlj_socket_tcp_send(
    rwljSocket_TCP socket,
    rwljSlice_U8 buf,
    rwljSocket_Error *error
)
{
#ifdef RWLJ_OS_LINUX
    u8 *data = buf.data;
    usize len = cast(usize) buf.len;
#else // RWLJ_OS_WINDOWS
    char *data = cast(char *) buf.data;
    i32 len = cast(i32) buf.len;
#endif

    isize res = send(rwlj_socket_to_fd(socket), data, len, 0);
    if (res == -1 && error != NULL) {
        *error = errno;
    }

    return res;
}

isize
rwlj_socket_udp_recv(
    rwljSocket_UDP socket,
    rwljSlice_U8 buf,
    rwljSocket_Endpoint *from,
    rwljSocket_Error *error
)
{
#ifdef RWLJ_OS_LINUX
    u8 *data = buf.data;
    usize len = cast(usize) buf.len;
#else // RWLJ_OS_WINDOWS
    char *data = cast(char *) buf.data;
    i32 len = cast(i32) buf.len;
#endif

    isize res = 0;
    if (from == NULL) {
        res = recvfrom(rwlj_socket_to_fd(socket), data, len, 0, NULL, NULL);
    } else {
        struct sockaddr_storage addr = { 0 };
        socklen_t addrlen = cast(socklen_t) rwlj_size_of(addr);
        res = recvfrom(
            rwlj_socket_to_fd(socket),
            data,
            len,
            0,
            cast(struct sockaddr *) & addr,
            &addrlen
        );

        if (addrlen == cast(socklen_t) rwlj_size_of(struct sockaddr_in)) {
            struct sockaddr_in *addr_in = cast(struct sockaddr_in *) & addr;
            from->kind = RWLJ_SOCKET_FAMILY_IPV4;
            from->port = addr_in->sin_port;
            from->IPV4.u32 = addr_in->sin_addr.s_addr;
        } else if (
            addrlen == cast(socklen_t) rwlj_size_of(struct sockaddr_in6)
        ) {
            struct sockaddr_in6 *addr_in6 = cast(struct sockaddr_in6 *) & addr;
            from->kind = RWLJ_SOCKET_FAMILY_IPV6;
            from->port = addr_in6->sin6_port;
            rwlj_memory_copy(from->IPV6.u8, addr_in6->sin6_addr.s6_addr, 16);
        }
    }

    if (res == -1 && error != NULL) {
        *error = errno;
    }

    return res;
}

isize
rwlj_socket_udp_send(
    rwljSocket_UDP socket,
    rwljSlice_U8 buf,
    rwljSocket_Endpoint const *to,
    rwljSocket_Error *error
)
{
#ifdef RWLJ_OS_LINUX
    u8 *data = buf.data;
    usize len = cast(usize) buf.len;
#else // RWLJ_OS_WINDOWS
    char *data = cast(char *) buf.data;
    i32 len = cast(i32) buf.len;
#endif

    isize res = 0;
    if (to == NULL) {
        res = sendto(rwlj_socket_to_fd(socket), data, len, 0, NULL, 0);
    } else {
        struct sockaddr_storage addr = { 0 };
        socklen_t addrlen = cast(socklen_t) rwlj_size_of(struct sockaddr_in);
        __rwlj_fill_sockaddr(&addr, to);
        res = sendto(
            rwlj_socket_to_fd(socket),
            data,
            len,
            0,
            cast(struct sockaddr *) & addr,
            addrlen
        );
    }

    if (res == -1 && error != NULL) {
        *error = errno;
    }

    return res;
}

#ifdef RWLJ_OS_LINUX

void
rwlj_socket_begin(void)
{
    rwlj_no_op();
}

void
rwlj_socket_end(void)
{
    rwlj_no_op();
}

rwljFile_Descriptor
__rwlj_socket_create(
    rwljSocket_Family family,
    rwljSocket_Type type,
    rwljSocket_Error *error,
    struct rwljSocket_Option_Args args
)
{
    i32 _family = 0;
    i32 _type = 0;
    rwljSocket_Error err = 0;

    switch (family) {
    case RWLJ_SOCKET_FAMILY_IPV4:
        _family = AF_INET;
        break;
    case RWLJ_SOCKET_FAMILY_IPV6:
        _family = AF_INET6;
        break;
    case RWLJ_SOCKET_FAMILY_UNIX:
        _family = AF_UNIX;
        break;
    default:
        rwlj_not_implemented();
    }

    switch (type) {
    case RWLJ_SOCKET_TYPE_STREAM:
        _type = SOCK_STREAM;
        break;
    case RWLJ_SOCKET_TYPE_DATAGRAM:
        _type = SOCK_DGRAM;
        break;
    default:
        rwlj_not_implemented();
    }

    if (args.options & RWLJ_SOCKET_OPTION_NON_BLOCKING) {
        _type |= SOCK_NONBLOCK;
    }
    if (args.options & RWLJ_SOCKET_OPTION_CLOSE_ON_EXEC) {
        _type |= SOCK_CLOEXEC;
    }

    i32 fd = socket(_family, _type, 0);
    rwljFile_Descriptor socket_fd = { .i = fd };
    if (!rwlj_fd_is_valid(socket_fd)) {
        err = errno;
    }

    if (err == RWLJ_SOCKET_ERROR_NONE &&
        __rwlj_socket_set_option(socket_fd, args) == -1) {
        err = errno;
    }

    if (error != NULL) {
        *error = err;
    }

    return socket_fd;
}

rwljSocket_Error
__rwlj_socket_set_option(
    rwljFile_Descriptor socket_fd,
    struct rwljSocket_Option_Args args
)
{
    rwljSocket_Error err = 0;

    // Options that share the same optval
    struct __rwljOption_Map {
        rwljSocket_Option option;
        i32 define_value;
    };
    struct __rwljOption_Map mappings[] = {
        { RWLJ_SOCKET_OPTION_BROADCAST, SO_BROADCAST },
        { RWLJ_SOCKET_OPTION_KEEP_ALIVE, SO_KEEPALIVE },
        { RWLJ_SOCKET_OPTION_REUSE_ADDRESS, SO_REUSEADDR },
    };
    for (isize i = 0, n = rwlj_count_of(mappings); i < n; i += 1) {
        struct __rwljOption_Map map = mappings[i];
        if (err == RWLJ_SOCKET_ERROR_NONE && args.options & map.option) {
            i32 optval = 1;
            i32 res = setsockopt(
                rwlj_fd_get(socket_fd),
                SOL_SOCKET,
                map.define_value,
                &optval,
                cast(socklen_t) rwlj_size_of(optval)
            );
            if (res == -1) {
                err = errno;
                break;
            }
        }
    }

    if (err == RWLJ_SOCKET_ERROR_NONE &&
        args.options & RWLJ_SOCKET_OPTION_LINGER) {
        struct linger optval = { 1, args.linger_seconds };
        i32 res = setsockopt(
            rwlj_fd_get(socket_fd),
            SOL_SOCKET,
            SO_LINGER,
            &optval,
            cast(socklen_t) rwlj_size_of(optval)
        );
        if (res == -1) {
            err = errno;
        }
    }

    return err;
}

isize
rwlj_socket_transmit(rwljFile_Descriptor dst, rwljFile src)
{
    rwlj_unused(dst);
    rwlj_unused(src);
    rwlj_not_implemented();

    return 0;
}

rwljSocket_Error
__rwlj_socket_shutdown(rwljFile_Descriptor socket, rwljSocket_Shutdown manner)
{
    i32 how = 0;

    switch (cast(enum rwljSocket_Shutdown) manner) {
    case RWLJ_SOCKET_SHUTDOWN_RECV:
        how = SHUT_RD;
        break;
    case RWLJ_SOCKET_SHUTDOWN_SEND:
        how = SHUT_WR;
        break;
    case RWLJ_SOCKET_SHUTDOWN_BOTH:
        how = SHUT_RDWR;
        break;
    }

    rwljSocket_Error err = 0;
    i32 res = shutdown(rwlj_fd_get(socket), how);
    if (res == -1) {
        err = errno;
    }

    return err;
}

rwljSocket_Error
__rwlj_socket_close(rwljFile_Descriptor socket)
{
    rwljSocket_Error err = 0;
    i32 res = close(rwlj_fd_get(socket));
    if (res == -1) {
        err = errno;
    }

    return err;
}

#else // RWLJ_OS_WINDOWS

void
rwlj_socket_begin(void)
{
    WSADATA wsaData = { 0 };
    WSAStartup(MAKEWORD(2, 2), &wsaData);
}

void
rwlj_socket_end(void)
{
    WSACleanup();
}

rwljFile_Descriptor
__rwlj_socket_create(
    rwljSocket_Family family,
    rwljSocket_Type type,
    rwljSocket_Error *error,
    struct rwljSocket_Option_Args args
)
{
    i32 _family = 0;
    i32 _type = 0;
    DWORD flags = 0;
    rwljSocket_Error err = 0;

    switch (family) {
    case RWLJ_SOCKET_FAMILY_IPV4:
        _family = AF_INET;
        break;
    case RWLJ_SOCKET_FAMILY_IPV6:
        _family = AF_INET6;
        break;
    case RWLJ_SOCKET_FAMILY_UNIX:
        _family = AF_UNIX;
    default:
        rwlj_not_implemented();
    }

    switch (type) {
    case RWLJ_SOCKET_TYPE_STREAM:
        _type = SOCK_STREAM;
        break;
    case RWLJ_SOCKET_TYPE_DATAGRAM:
        _type = SOCK_DGRAM;
        break;
    default:
        rwlj_not_implemented();
    }

    if (args.options & RWLJ_SOCKET_OPTION_CLOSE_ON_EXEC) {
        flags = WSA_FLAG_NO_HANDLE_INHERIT;
    }

    SOCKET fd = WSASocketW(_family, _type, 0, NULL, 0, flags);
    rwljFile_Descriptor socket_fd = { .u = fd };
    if (socket_fd.u == INVALID_SOCKET) {
        err = errno;
    }

    if (err == RWLJ_SOCKET_ERROR_NONE &&
        args.options & RWLJ_SOCKET_OPTION_NON_BLOCKING) {
        u_long arg = 1;
        bool ok = !ioctlsocket(socket_fd.u, FIONBIO, &arg);
        if (!ok) {
            err = WSAGetLastError();
        }
    }

    if (err == RWLJ_SOCKET_ERROR_NONE &&
        __rwlj_socket_set_option(socket_fd, args) == -1) {
        err = errno;
    }

    if (error != NULL) {
        *error = err;
    }

    return socket_fd;
}

rwljSocket_Error
__rwlj_socket_set_option(
    rwljFile_Descriptor socket_fd,
    struct rwljSocket_Option_Args args
)
{
    rwljSocket_Error err = 0;

    // Options that share the same optval
    struct __rwljOption_Map {
        rwljSocket_Option option;
        i32 define_value;
    };
    struct __rwljOption_Map mappings[] = {
        { RWLJ_SOCKET_OPTION_BROADCAST, SO_BROADCAST },
        { RWLJ_SOCKET_OPTION_KEEP_ALIVE, SO_KEEPALIVE },
        { RWLJ_SOCKET_OPTION_REUSE_ADDRESS, SO_REUSEADDR },
    };
    for (isize i = 0, n = rwlj_count_of(mappings); i < n; i += 1) {
        struct __rwljOption_Map map = mappings[i];
        if (err == RWLJ_SOCKET_ERROR_NONE && args.options & map.option) {
            i32 optval = 1;
            i32 res = setsockopt(
                rwlj_fd_get(socket_fd),
                SOL_SOCKET,
                map.define_value,
                cast(char *) & optval,
                cast(socklen_t) rwlj_size_of(optval)
            );
            if (res == -1) {
                err = errno;
                break;
            }
        }
    }

    if (err == RWLJ_SOCKET_ERROR_NONE &&
        args.options & RWLJ_SOCKET_OPTION_LINGER) {
        struct linger optval = { cast(u_short) 1,
                                 cast(u_short) args.linger_seconds };
        i32 res = setsockopt(
            rwlj_fd_get(socket_fd),
            SOL_SOCKET,
            SO_LINGER,
            cast(char *) & optval,
            cast(socklen_t) rwlj_size_of(optval)
        );
        if (res == -1) {
            err = errno;
        }
    }

    return err;
}

isize
rwlj_socket_transmit(rwljFile_Descriptor dst, rwljFile src)
{
    rwlj_unused(dst);
    rwlj_unused(src);
    rwlj_not_implemented();

    return 0;
}

rwljSocket_Error
__rwlj_socket_shutdown(rwljFile_Descriptor socket, rwljSocket_Shutdown manner)
{
    i32 how = 0;
    switch (cast(enum rwljSocket_Shutdown) manner) {
    case RWLJ_SOCKET_SHUTDOWN_RECV:
        how = SD_RECEIVE;
        break;
    case RWLJ_SOCKET_SHUTDOWN_SEND:
        how = SD_SEND;
        break;
    case RWLJ_SOCKET_SHUTDOWN_BOTH:
        how = SD_BOTH;
        break;
    }

    rwljSocket_Error err = 0;
    i32 res = shutdown(rwlj_fd_get(socket), how);
    if (res == -1) {
        err = errno;
    }

    return err;
}

rwljSocket_Error
__rwlj_socket_close(rwljFile_Descriptor socket)
{
    rwljSocket_Error err = 0;
    i32 res = closesocket(rwlj_fd_get(socket));
    if (res == -1) {
        err = errno;
    }

    return err;
}

#endif

rwljSocket_TCP
__rwlj_socket_tcp_create(
    rwljSocket_Family family,
    rwljSocket_Error *error,
    struct rwljSocket_Option_Args args
)
{
    return cast(rwljSocket_TCP){
        .fd = __rwlj_socket_create(family, RWLJ_SOCKET_TYPE_STREAM, error, args)
    };
}

rwljSocket_UDP
__rwlj_socket_udp_create(
    rwljSocket_Family family,
    rwljSocket_Error *error,
    struct rwljSocket_Option_Args args
)
{
    return cast(rwljSocket_UDP){
        .fd =
            __rwlj_socket_create(family, RWLJ_SOCKET_TYPE_DATAGRAM, error, args)
    };
}

rwljSocket_Error
rwlj_socket_tcp_shutdown(rwljSocket_TCP socket, rwljSocket_Shutdown end)
{
    return __rwlj_socket_shutdown(socket.fd, end);
}

rwljSocket_Error
rwlj_socket_udp_shutdown(rwljSocket_UDP socket, rwljSocket_Shutdown end)
{
    return __rwlj_socket_shutdown(socket.fd, end);
}

rwljSocket_Error
rwlj_socket_tcp_close(rwljSocket_TCP socket)
{
    return __rwlj_socket_close(socket.fd);
}

rwljSocket_Error
rwlj_socket_udp_close(rwljSocket_UDP socket)
{
    return __rwlj_socket_close(socket.fd);
}

/*
 *  rwljString procedures
 */

isize
rwlj_string_write(rwljSlice_U8 buf, rwljString str)
{
    isize len = rwlj_min(buf.len, str.len);
    if (len == 0 || buf.data == NULL || str.data == NULL) {
        return 0;
    }
    rwlj_memory_copy(buf.data, str.data, cast(usize) len);

    return len;
}

bsize
__rwlj_string_compare(rwljString a, rwljString b, bool sensitive)
{
    for (isize i = 0; i < a.len && i < b.len && sensitive; i += 1) {
        char x = a.data[i];
        char y = b.data[i];
        if (x != y) {
            return x - y;
        }
    }
    for (isize i = 0; i < a.len && i < b.len && !sensitive; i += 1) {
        char x = rwlj_to_lower(a.data[i]);
        char y = rwlj_to_lower(b.data[i]);
        if (x != y) {
            return x - y;
        }
    }

    return 0;
}

bsize
rwlj_string_compare(rwljString a, rwljString b)
{

    return __rwlj_string_compare(a, b, true);
}

bsize
rwlj_string_compare_insensitive(rwljString a, rwljString b)
{

    return __rwlj_string_compare(a, b, false);
}

bool
__rwlj_string_are_equal(rwljString a, rwljString b, bool sensitive)
{
    return !(a.len != b.len || (__rwlj_string_compare(a, b, sensitive)));
}

bool
rwlj_string_are_equal(rwljString a, rwljString b)
{
    return __rwlj_string_are_equal(a, b, true);
}

bool
rwlj_string_are_equal_insensitive(rwljString a, rwljString b)
{
    return __rwlj_string_are_equal(a, b, false);
}

bool
__rwlj_string_contains(rwljString s, rwljString substr, bool sensitive)
{
    if (substr.len == 0) {
        return true;
    }

    for (isize i = 0, n = s.len - substr.len; i <= n; i += 1) {
        if (!__rwlj_string_compare(
                rwlj_string(&s, i, s.len), substr, sensitive
            )) {
            return true;
        }
    }

    return false;
}

bool
rwlj_string_contains(rwljString s, rwljString substr)
{
    return __rwlj_string_contains(s, substr, true);
}

bool
rwlj_string_contains_insensitive(rwljString s, rwljString substr)
{
    return __rwlj_string_contains(s, substr, false);
}

isize
__rwlj_string_index(rwljString s, rwljString substr, bool sensitive)
{
    if (substr.len == 0) {
        return 0;
    }

    for (isize i = 0, n = s.len - substr.len; i <= n; i += 1) {
        if (!__rwlj_string_compare(
                rwlj_string(&s, i, s.len), substr, sensitive
            )) {
            return i;
        }
    }

    return -1;
}

isize
rwlj_string_index(rwljString s, rwljString substr)
{
    return __rwlj_string_index(s, substr, true);
}

isize
rwlj_string_index_insensitive(rwljString s, rwljString substr)
{
    return __rwlj_string_index(s, substr, false);
}

isize
__rwlj_string_last_index(rwljString s, rwljString substr, bool sensitive)
{
    if (substr.len == 0) {
        return 0;
    }

    for (isize i = s.len - substr.len; i >= 0; i -= 1) {
        if (!__rwlj_string_compare(
                rwlj_string(&s, i, s.len), substr, sensitive
            )) {
            return i;
        }
    }

    return -1;
}

isize
rwlj_string_last_index(rwljString s, rwljString substr)
{
    return __rwlj_string_last_index(s, substr, true);
}

isize
rwlj_string_last_index_insensitive(rwljString s, rwljString substr)
{
    return __rwlj_string_last_index(s, substr, false);
}

isize
__rwlj_string_count(rwljString s, rwljString substr, bool sensitive)
{
    if (substr.len == 0) {
        return s.len + 1;
    }

    isize count = 0;
    for (isize i = 0, n = s.len - substr.len; i <= n; i += 1) {
        if (!__rwlj_string_compare(
                rwlj_string(&s, i, s.len), substr, sensitive
            )) {
            count += 1;
            i += (substr.len - 1);
        }
    }

    return count;
}

isize
rwlj_string_count(rwljString s, rwljString substr)
{
    return __rwlj_string_count(s, substr, true);
}

isize
rwlj_string_count_insensitive(rwljString s, rwljString substr)
{
    return __rwlj_string_count(s, substr, false);
}

rwljSlice_String
__rwlj_string_split(
    rwljString s,
    rwljString separator,
    bool sensitive,
    rwljAllocator alloc
)
{
    rwljArray_String parts = { 0 };

    if (s.len == 0 && s.data[0] == '\0') {
        return (rwljSlice_String){ parts.data, parts.len };
    }

    if (separator.len == 0 && separator.data[0] == '\0') {
        rwlj_array_init_dynamic_reserve(&parts, s.len, alloc);
        for (isize i = 0; i < s.len; i += 1) {
            rwlj_array_append(&parts, rwlj_string(&s, i, i + 1));
        }

        return (rwljSlice_String){ parts.data, parts.len };
    }

    isize n = __rwlj_string_count(s, separator, sensitive) + 1;
    if (n <= 0) {
        return (rwljSlice_String){ 0 };
    }

    rwlj_array_init_dynamic_reserve(&parts, n, alloc);
    if (n == 1) {
        rwlj_array_append(&parts, s);
        return (rwljSlice_String){ parts.data, parts.len };
    }

    isize index = 0;
    isize start = 0;
    for (isize i = 0; i < n; i += 1) {
        isize res = __rwlj_string_index(
            rwlj_string(&s, index, s.len), separator, sensitive
        );
        index = res == -1 ? s.len : index + res;
        rwljString part = rwlj_string(&s, start, index);
        rwlj_array_append(&parts, part);
        start = index = rwlj_min(index + separator.len, s.len);
    }

    return (rwljSlice_String){ parts.data, parts.len };
}

rwljSlice_String
rwlj_string_split(rwljString s, rwljString sep, rwljAllocator alloc)
{
    return __rwlj_string_split(s, sep, true, alloc);
}

rwljSlice_String
rwlj_string_split_insensitive(rwljString s, rwljString sep, rwljAllocator alloc)
{
    return __rwlj_string_split(s, sep, false, alloc);
}

rwljString
rwlj_string_clone(rwljString s, rwljAllocator alloc)
{
    rwljString cloned = rwlj_alloc_slice(alloc, s.len, char);
    if (cloned.data == NULL || s.data == NULL) {
        return cloned;
    }
    cloned.len = s.len;
    rwlj_memory_copy(cloned.data, s.data, cast(usize) s.len);

    return cloned;
}

rwljString
rwlj_string_concatenate(rwljString a, rwljString b, rwljAllocator alloc)
{
    rwljSlice_U8 buf = rwlj_alloc_slice(alloc, a.len + b.len, u8);
    if (buf.data == NULL) {
        return STRING("");
    }

    isize i = 0;
    for (; i < a.len; i += 1) {
        buf.data[i] = cast(u8) a.data[i];
    }
    for (isize j = 0; j < b.len && i < buf.len; j += 1, i += 1) {
        buf.data[i] = cast(u8) b.data[j];
    }

    return rwlj_string_from_slice(&buf);
}

rwljString
rwlj_string_reverse(rwljString s, rwljAllocator alloc)
{
    rwljString clone = rwlj_string_clone(s, alloc);
    if (clone.data == NULL || s.data == NULL) {
        return clone;
    }

    rwljSlice_U8 slice = rwlj_slice_from_string(&clone, 0, clone.len);
    rwlj_slice_reverse(&slice, u8);

    return clone;
}

// C string procedures

char *
rwlj_cstring_from_string(rwljString s, rwljAllocator alloc)
{
    rwljSlice_U8 buf = rwlj_alloc_slice(alloc, cast(isize) s.len + 1, u8);
    rwlj_memory_copy(buf.data, s.data, cast(usize) s.len);

    return cast(char *) buf.data;
}

isize
rwlj_cstring_len(char const *s, isize max_len)
{
    if (max_len == -1) {
        max_len = RWLJ_I64_MAX;
    }

    isize len = 0;
    for (; s[len] && len < max_len; len += 1) {
        rwlj_no_op();
    }

    return len;
}

isize
__rwlj_cstring_compare(
    char const *a,
    char const *b,
    isize max_len,
    bool sensitive
)
{
    if (max_len == -1) {
        max_len = RWLJ_I64_MAX;
    }

    for (isize i = 0; i < max_len && a[i] && b[i] && sensitive; i += 1) {
        char x = a[i];
        char y = b[i];
        if (x != y) {
            return x - y;
        }
    }
    for (isize i = 0; i < max_len && a[i] && b[i] && !sensitive; i += 1) {
        char x = rwlj_to_lower(a[i]);
        char y = rwlj_to_lower(b[i]);
        if (x != y) {
            return x - y;
        }
    }

    return 0;
}

bool
__rwlj_cstring_are_equal(
    char const *a,
    char const *b,
    isize max_len,
    bool sensitive
)
{
    return !__rwlj_cstring_compare(a, b, max_len, sensitive);
}

// Conversion procudures

isize
rwlj_conv_string_from_i64(rwljSlice_U8 buf, i64 number)
{
    i64 base = 10;
    isize bytes_written = 0;

    isize start = 0;
    if (number < 0) {
        if (rwlj_slice_set(&buf, bytes_written, '-')) {
            bytes_written += 1;
            start = bytes_written;
        }

        // Sanitizer complains of overflow
        if (number == RWLJ_I64_MIN) {
            buf.data[bytes_written] = cast(u8)(rwlj_abs(number % base) + '0');
            number /= base;
            bytes_written += 1;
        }
    }

    i64 n = rwlj_abs(number);
    do {
        buf.data[bytes_written] = cast(u8)(n % base + '0');
        n /= base;
        bytes_written += 1;
    } while (bytes_written < buf.len && n > 0);

    rwljSlice_U8 slice = rwlj_slice(&buf, start, bytes_written);
    rwlj_slice_reverse(&slice, u8);

    return bytes_written;
}

isize
rwlj_conv_string_from_u64(rwljSlice_U8 buf, u64 number, u8 fmt)
{
    isize bytes_written = 0;
    usize base = 10;
    switch (fmt) {
    default:
        rwlj_not_implemented();
    case 'b':
        base = 2;
        break;
    case 'o':
        base = 8;
        break;
    case 'u':
        break;
    case 'X':
    case 'x':
        base = 16;
        break;
    }
    isize start = bytes_written;

    if (base == 10) {
        do {
            buf.data[bytes_written] = cast(u8)(number % 10 + '0');
            number /= 10;
            bytes_written += 1;
        } while (bytes_written < buf.len && number > 0);
    } else if (base == 16) {
        char *digit_table =
            fmt != 'X' ? "0123456789abcdef" : "0123456789ABCDEF";
        usize mask = base - 1;

        do {
            buf.data[bytes_written] = cast(u8) digit_table[number & mask];
            number >>= 4;
            bytes_written += 1;
        } while (bytes_written < buf.len && number > 0);
    } else {
        usize mask = base - 1;
        usize shift = base == 8 ? 3 : 1;

        do {
            buf.data[bytes_written] = cast(u8)((number & mask) + '0');
            number >>= shift;
            bytes_written += 1;
        } while (bytes_written < buf.len && number > 0);
    }

    rwljSlice_U8 slice = rwlj_slice(&buf, start, bytes_written);
    rwlj_slice_reverse(&slice, u8);

    return bytes_written;
}

// This whole floating-point section was adapted from
// https://github.com/renatowljacob/ftoa.h which is also an adaptation of
// stb's sprintf float code (https://github.com/nothings/stb)

#define __RWLJ_LEFTJUST       1
#define __RWLJ_LEADINGPLUS    2
#define __RWLJ_LEADINGSPACE   4
#define __RWLJ_LEADINGZERO    16
#define __RWLJ_TRIPLET_COMMA  64
#define __RWLJ_NEGATIVE       128
#define __RWLJ_METRIC_SUFFIX  256
#define __RWLJ_METRIC_NOSPACE 1024
#define __RWLJ_METRIC_1024    2048
#define __RWLJ_METRIC_JEDEC   4096

// define this before inclusion to force stbsp_sprintf to always use aligned
// accesses
#ifdef __RWLJ_SPRINTF_NOUNALIGNED
#define __RWLJ_UNALIGNED(code)
#else
#define __RWLJ_UNALIGNED(code) code
#endif

#define __RWLJ_SPECIAL 0x7000

struct {
    i16 temp; // force next field to be 2-byte aligned
    char pair[201];
} __rwlj_digitpair = { 0,
                       "00010203040506070809101112131415161718192021222324"
                       "25262728293031323334353637383940414243444546474849"
                       "50515253545556575859606162636465666768697071727374"
                       "75767778798081828384858687888990919293949596979899" };

f64 const __rwlj_bot[23] = { 1e+000, 1e+001, 1e+002, 1e+003, 1e+004, 1e+005,
                             1e+006, 1e+007, 1e+008, 1e+009, 1e+010, 1e+011,
                             1e+012, 1e+013, 1e+014, 1e+015, 1e+016, 1e+017,
                             1e+018, 1e+019, 1e+020, 1e+021, 1e+022 };
f64 const __rwlj_negbot[22] = { 1e-001, 1e-002, 1e-003, 1e-004, 1e-005, 1e-006,
                                1e-007, 1e-008, 1e-009, 1e-010, 1e-011, 1e-012,
                                1e-013, 1e-014, 1e-015, 1e-016, 1e-017, 1e-018,
                                1e-019, 1e-020, 1e-021, 1e-022 };
f64 const __rwlj_negboterr[22] = {
    -5.551115123125783e-018,  -2.0816681711721684e-019,
    -2.0816681711721686e-020, -4.7921736023859299e-021,
    -8.1803053914031305e-022, 4.5251888174113741e-023,
    4.5251888174113739e-024,  -2.0922560830128471e-025,
    -6.2281591457779853e-026, -3.6432197315497743e-027,
    6.0503030718060191e-028,  2.0113352370744385e-029,
    -3.0373745563400371e-030, 1.1806906454401013e-032,
    -7.7705399876661076e-032, 2.0902213275965398e-033,
    -7.1542424054621921e-034, -7.1542424054621926e-035,
    2.4754073164739869e-036,  5.4846728545790429e-037,
    9.2462547772103625e-038,  -4.8596774326570872e-039
};
f64 const __rwlj_top[13] = { 1e+023, 1e+046, 1e+069, 1e+092, 1e+115,
                             1e+138, 1e+161, 1e+184, 1e+207, 1e+230,
                             1e+253, 1e+276, 1e+299 };
f64 const __rwlj_negtop[13] = { 1e-023, 1e-046, 1e-069, 1e-092, 1e-115,
                                1e-138, 1e-161, 1e-184, 1e-207, 1e-230,
                                1e-253, 1e-276, 1e-299 };
f64 const __rwlj_toperr[13] = { 8388608,
                                6.8601809640529717e+028,
                                -7.253143638152921e+052,
                                -4.3377296974619174e+075,
                                -1.5559416129466825e+098,
                                -3.2841562489204913e+121,
                                -3.7745893248228135e+144,
                                -1.7356668416969134e+167,
                                -3.8893577551088374e+190,
                                -9.9566444326005119e+213,
                                6.3641293062232429e+236,
                                -5.2069140800249813e+259,
                                -5.2504760255204387e+282 };
f64 const __rwlj_negtoperr[13] = {
    3.9565301985100693e-040,  -2.299904345391321e-063,
    3.6506201437945798e-086,  1.1875228833981544e-109,
    -5.0644902316928607e-132, -6.7156837247865426e-155,
    -2.812077463003139e-178,  -5.7778912386589953e-201,
    7.4997100559334532e-224,  -4.6439668915134491e-247,
    -6.3691100762962136e-270, -9.436808465446358e-293,
    8.0970921678014997e-317
};

#if defined(_MSC_VER) && (_MSC_VER <= 1200)
u64 const __rwlj_powten[20] = { 1,
                                10,
                                100,
                                1000,
                                10000,
                                100000,
                                1000000,
                                10000000,
                                100000000,
                                1000000000,
                                10000000000,
                                100000000000,
                                1000000000000,
                                10000000000000,
                                100000000000000,
                                1000000000000000,
                                10000000000000000,
                                100000000000000000,
                                1000000000000000000,
                                10000000000000000000u };
#define __rwlj_tento19th (cast(u64) 1000000000000000000)
#else
u64 const __rwlj_powten[20] = { 1,
                                10,
                                100,
                                1000,
                                10000,
                                100000,
                                1000000,
                                10000000,
                                100000000,
                                1000000000,
                                10000000000ull,
                                100000000000ull,
                                1000000000000ull,
                                10000000000000ull,
                                100000000000000ull,
                                1000000000000000ull,
                                10000000000000000ull,
                                100000000000000000ull,
                                1000000000000000000ull,
                                10000000000000000000ull };
#define __rwlj_tento19th (1000000000000000000ull)
#endif

#define __rwlj_ddmulthi(oh, ol, xh, yh)                                        \
    {                                                                          \
        oh = xh * yh;                                                          \
        i64 bt = transmute(xh, f64, i64);                                      \
        bt &= cast(i64)((~0llu) << 27);                                        \
        f64 ahi = transmute(bt, i64, f64);                                     \
        f64 alo = (xh) - ahi;                                                  \
        bt = transmute(yh, f64, i64);                                          \
        bt &= cast(i64)((~0llu) << 27);                                        \
        f64 bhi = transmute(bt, i64, f64);                                     \
        f64 blo = (yh) - bhi;                                                  \
        ol = ((ahi * bhi - (oh)) + ahi * blo + alo * bhi) + alo * blo;         \
    }

#define __rwlj_ddtoS64(ob, xh, xl)                                             \
    {                                                                          \
        ob = cast(i64) xh;                                                     \
        f64 vh = cast(f64) ob;                                                 \
        f64 ahi = ((xh) - vh);                                                 \
        f64 t = (ahi - (xh));                                                  \
        f64 alo = ((xh) - (ahi - t)) - (vh + t);                               \
        ob += cast(i64)(ahi + alo + (xl));                                     \
    }

#define __rwlj_ddrenorm(oh, ol)                                                \
    {                                                                          \
        f64 s = (oh) + (ol);                                                   \
        ol = (ol) - (s - (oh));                                                \
        oh = s;                                                                \
    }

#define __rwlj_ddmultlo(oh, ol, xh, xl, yh, yl)                                \
    ol = (ol) + ((xh) * (yl) + (xl) * (yh));

#define __rwlj_ddmultlos(oh, ol, xh, yl) ol = (ol) + ((xh) * (yl));

internal void
__rwlj_raise_to_power10(
    f64 *ohi,
    f64 *olo,
    f64 d,
    i64 power
) // power can be -323 to +350
{
    f64 ph = 0;
    f64 pl = 0;

    if ((power >= 0) && (power <= 22)) {
        __rwlj_ddmulthi(ph, pl, d, __rwlj_bot[power]);
    } else {
        f64 p2h = 0;
        f64 p2l = 0;

        i64 e = power;
        if (power < 0) {
            e = -e;
        }
        i64 et = (e * 0x2c9) >> 14; /* %23 */
        if (et > 13) {
            et = 13;
        }
        i64 eb = e - (et * 23);

        ph = d;
        pl = 0.0;
        if (power < 0) {
            if (eb) {
                eb -= 1;
                __rwlj_ddmulthi(ph, pl, d, __rwlj_negbot[eb]);
                __rwlj_ddmultlos(ph, pl, d, __rwlj_negboterr[eb]);
            }
            if (et) {
                __rwlj_ddrenorm(ph, pl);
                et -= 1;
                __rwlj_ddmulthi(p2h, p2l, ph, __rwlj_negtop[et]);
                __rwlj_ddmultlo(
                    p2h, p2l, ph, pl, __rwlj_negtop[et], __rwlj_negtoperr[et]
                );
                ph = p2h;
                pl = p2l;
            }
        } else {
            if (eb) {
                e = eb;
                if (eb > 22) {
                    eb = 22;
                }
                e -= eb;
                __rwlj_ddmulthi(ph, pl, d, __rwlj_bot[eb]);
                if (e) {
                    __rwlj_ddrenorm(ph, pl);
                    __rwlj_ddmulthi(p2h, p2l, ph, __rwlj_bot[e]);
                    __rwlj_ddmultlos(p2h, p2l, __rwlj_bot[e], pl);
                    ph = p2h;
                    pl = p2l;
                }
            }
            if (et) {
                __rwlj_ddrenorm(ph, pl);
                et -= 1;
                __rwlj_ddmulthi(p2h, p2l, ph, __rwlj_top[et]);
                __rwlj_ddmultlo(
                    p2h, p2l, ph, pl, __rwlj_top[et], __rwlj_toperr[et]
                );
                ph = p2h;
                pl = p2l;
            }
        }
    }
    __rwlj_ddrenorm(ph, pl);
    *ohi = ph;
    *olo = pl;
}

internal i64
__rwlj_real_to_parts(i64 *bits, i64 *expo, f64 value)
{
    // load value and round at the frac_digits
    f64 d = value;
    i64 b = transmute(d, f64, i64);

    *bits = b & cast(i64)((1llu << 52) - 1);
    *expo = ((b >> 52) & 2047) - 1023;

    return b >> 63;
}

internal i32
__rwlj_real_to_str(
    char const **start,
    i64 *len,
    char *out,
    i64 *decimal_pos,
    f64 value,
    u32 frac_digits
)
{
    f64 d = value;
    i64 bits = transmute(d, f64, i64);
    i64 expo = (bits >> 52) & 2047;
    i32 is_negative = cast(i32)(cast(u64) bits >> 63);

    if (is_negative) {
        d = -d;
    }

    if (expo == 2047) // is nan or inf?
    {
        *start = (cast(u64) bits & (((1llu) << 52) - 1)) ? "NaN" : "Inf";
        *decimal_pos = __RWLJ_SPECIAL;
        *len = 3;

        return is_negative;
    }

    if (expo == 0) // is zero or denormal
    {
        if ((cast(u64) bits << 1) == 0) // do zero
        {
            *decimal_pos = 1;
            *start = out;
            out[0] = '0';
            *len = 1;

            return is_negative;
        }
        // find the right expo for denormals
        {
            i64 v = (1llu) << 51;
            while ((bits & v) == 0) {
                --expo;
                v >>= 1;
            }
        }
    }

    // find the decimal exponent as well as the decimal bits of the value
    i64 tens = 0;
    {
        // log10 estimate - very specifically tweaked to hit or undershoot
        // by no more than 1 of log10 of all expos 1..2046
        tens = expo - 1023;
        tens =
            (tens < 0) ? ((tens * 617) / 2048) : (((tens * 1233) / 4096) + 1);

        // move the significant bits into position and stick them into an
        // int
        f64 ph = 0;
        f64 pl = 0;
        __rwlj_raise_to_power10(&ph, &pl, d, 18 - tens);

        // get full as much precision from double-double as possible
        __rwlj_ddtoS64(bits, ph, pl);

        // check if we undershot
        if ((cast(u64) bits) >= __rwlj_tento19th) {
            tens += 1;
        }
    }

    // now do the rounding in integer land
    i64 e = 0;
    frac_digits = (frac_digits & 0x80000000) ? ((frac_digits & 0x7ffffff) + 1)
                                             : (cast(u32) tens + frac_digits);
    if ((frac_digits < 24)) {
        u32 dg = 1;
        if (cast(u64) bits >= __rwlj_powten[9]) {
            dg = 10;
        }

        while (cast(u64) bits >= __rwlj_powten[dg]) {
            dg += 1;
            if (dg == 20) {
                goto noround;
            }
        }

        if (frac_digits < dg) {
            // add 0.5 at the right position and round
            e = cast(i32)(dg - frac_digits);
            if (cast(u32) e >= 24) {
                goto noround;
            }
            u64 r = __rwlj_powten[e];
            bits = bits + cast(i64)(r / 2);
            if (cast(u64) bits >= __rwlj_powten[dg]) {
                tens += 1;
            }
            bits = cast(i64)(cast(u64) bits / r);
        }
    noround:;
    }

    // kill long trailing runs of zeros
    if (bits) {
        while (true) {
            if (bits <= 0xffffffff) {
                break;
            }
            if (bits % 1000) {
                goto donez;
            }
            bits /= 1000;
        }
        u32 n = cast(u32) bits;
        while ((n % 1000) == 0) {
            n /= 1000;
        }
        bits = n;
    donez:;
    }

    // convert to string
    out += 64;
    e = 0;
    while (true) {
        u32 n = 0;
        char *o = out - 8;
        // do the conversion in chunks of U32s (avoid most 64-bit divides,
        // worth it, constant denomiators be damned)
        if (bits >= 100000000) {
            n = cast(u32)(bits % 100000000);
            bits /= 100000000;
        } else {
            n = cast(u32) bits;
            bits = 0;
        }
        while (n) {
            out -= 2;
            *(u16 *)out = *(u16 *)&__rwlj_digitpair.pair[(n % 100) * 2];
            n /= 100;
            e += 2;
        }
        if (bits == 0) {
            if (e && out[0] == '0') {
                out += 1;
                e -= 1;
            }
            break;
        }
        while (out != o) {
            out -= 1;
            *out = '0';
            e += 1;
        }
    }

    *decimal_pos = tens;
    *start = out;
    *len = cast(u32) e;
    return is_negative;
}

internal void
__rwlj_lead_sign(u32 fl, char *sign)
{
    sign[0] = 0;
    if (fl & __RWLJ_NEGATIVE) {
        sign[0] = 1;
        sign[1] = '-';
    } else if (fl & __RWLJ_LEADINGSPACE) {
        sign[0] = 1;
        sign[1] = ' ';
    } else if (fl & __RWLJ_LEADINGPLUS) {
        sign[0] = 1;
        sign[1] = '+';
    }
}

isize
rwlj_conv_string_from_f64(rwljSlice_U8 buf, f64 number, u8 fmt, i64 precision)
{
    persistent char hex[] = "0123456789abcdefxp";
    persistent char hexu[] = "0123456789ABCDEFXP";

    char *bf = cast(char *) buf.data;

    isize remaining_whitespace = 0;
    isize prec = precision != -1 ? precision : 6;
    u32 flags = 0;
    isize trailing_zeros = 0;

    switch (cast(enum rwljFloat_Class) rwlj_classify(number)) {
    case RWLJ_FLOAT_CLASS_INFINITY: {
        rwljString s = STRING("nan");
        return rwlj_string_write(buf, s);
    }
    case RWLJ_FLOAT_CLASS_NAN: {
        rwljString s = STRING("inf");
        return rwlj_string_write(buf, s);
    }
    case RWLJ_FLOAT_CLASS_SUBNORMAL:
    case RWLJ_FLOAT_CLASS_NORMAL:
        break;
    }

    // Use our own buffer
#define __RWLJ_NUMSZ 512 // big enough for e308 (with commas) or e-307
    char num[__RWLJ_NUMSZ];
    char lead[8] = { 0 };
    char tail[8] = { 0 };

    char *s = NULL;
    char const *h = NULL;
    char const *sn = NULL;

    isize len = 0;
    isize n = 0;
    u32 cs = 0;
    u64 n64 = 0;

    isize decimal_point = 0;
    // handle each replacement
    switch (fmt) {

    case 'A': // hex float
    case 'a': // hex float
        h = (fmt == 'A') ? hexu : hex;
        // read the double into a string
        if (__rwlj_real_to_parts(cast(i64 *) & n64, &decimal_point, number))
            flags |= __RWLJ_NEGATIVE;

        s = num + 64;

        __rwlj_lead_sign(flags, lead);

        if (decimal_point == -1023) {
            decimal_point = (n64) ? -1022 : 0;
        } else {
            n64 |= ((1llu) << 52);
        }
        n64 <<= (64 - 56);
        if (prec < 15) {
            n64 += ((8llu << 56) >> (prec * 4));
        }
        // add leading chars

        // Take these things off, we do it outside ftoa
#ifdef STB_SPRINTF_MSVC_MODE
        *s++ = '0';
        *s++ = 'x';
#else
        lead[1 + lead[0]] = '0';
        lead[2 + lead[0]] = 'x';
        lead[0] += 2;
#endif
        *s = h[(n64 >> 60) & 15];
        s += 1;
        n64 <<= 4;
        if (prec) {
            *s = '.';
            s += 1;
        }
        sn = s;

        // print the bits
        n = prec;
        if (n > 13) {
            n = 13;
        }
        if (prec > n) {
            trailing_zeros = prec - n;
        }
        prec = 0;
        while (n) {
            n -= 1;
            *s = h[(n64 >> 60) & 15];
            s += 1;
            n64 <<= 4;
        }

        // print the expo
        tail[1] = h[17];
        if (decimal_point < 0) {
            tail[2] = '-';
            decimal_point = -decimal_point;
        } else {
            tail[2] = '+';
        }
        n = decimal_point >= 1000
                ? 6
                : (decimal_point >= 100 ? 5 : (decimal_point >= 10 ? 4 : 3));
        tail[0] = cast(char) n;
        while (true) {
            tail[n] = cast(char)('0' + decimal_point % 10);
            if (n <= 3) {
                break;
            }
            n -= 1;
            decimal_point /= 10;
        }

        decimal_point = cast(isize)(s - sn);
        len = cast(isize)(s - (num + 64));
        s = num + 64;
        cs = 1 + (3 << 24);
        goto scopy;

    case 'G': // float
    case 'g': // float
        h = (fmt == 'G') ? hexu : hex;

        // default is 6
        if (prec == 0) {
            prec = 1;
        }
        // read the double into a string
        if (__rwlj_real_to_str(
                &sn,
                &len,
                num,
                &decimal_point,
                number,
                cast(u32)((prec - 1) | 0x80000000)
            ))
            flags |= __RWLJ_NEGATIVE;

        // clamp the precision and delete extra zeros after clamp
        n = prec;
        if (len > prec) {
            len = prec;
        }
        while (len > 1 && prec && sn[len - 1] == '0') {
            prec -= 1;
            len -= 1;
        }

        // should we use %e
        if (decimal_point <= -4 || decimal_point > n) {
            if (prec > len) {
                prec = len - 1;
            } else if (prec) {
                prec -= 1; // when using %e, there is one digit before the
                           // decimal
            }
            goto doexpfromg;
        }
        // this is the insane action to get the pr to match %g semantics for
        // %f
        if (decimal_point > 0) {
            prec = (decimal_point < len) ? len - decimal_point : 0;
        } else {
            prec = -decimal_point + ((prec > len) ? len : prec);
        }
        goto dofloatfromg;

    case 'E': // float
    case 'e': // float
        h = (fmt == 'E') ? hexu : hex;
        // read the double into a string
        if (__rwlj_real_to_str(
                &sn,
                &len,
                num,
                &decimal_point,
                number,
                cast(u32)(prec | 0x80000000)
            )) {
            flags |= __RWLJ_NEGATIVE;
        }
    doexpfromg:
        tail[0] = 0;
        __rwlj_lead_sign(flags, lead);
        if (decimal_point == __RWLJ_SPECIAL) {
            s = cast(char *) sn;
            cs = 0;
            prec = 0;
            goto scopy;
        }
        s = num + 64;
        // handle leading chars
        *s = sn[0];
        s += 1;

        if (prec) {
            *s = '.';
            s += 1;
        }

        // handle after decimal
        if (len - 1 > prec) {
            len = prec + 1;
        }
        for (n = 1; n < len; n++) {
            *s = sn[n];
            s += 1;
        }
        trailing_zeros = prec - (len - 1);
        prec = 0;
        // dump expo
        tail[1] = h[0xe];
        decimal_point -= 1;
        if (decimal_point < 0) {
            tail[2] = '-';
            decimal_point = -decimal_point;
        } else {
            tail[2] = '+';
        }
#ifdef STB_SPRINTF_MSVC_MODE
        n = 5;
#else
        n = (decimal_point >= 100) ? 5 : 4;
#endif
        tail[0] = cast(char) n;
        while (true) {
            tail[n] = cast(char)('0' + decimal_point % 10);
            if (n <= 3) {
                break;
            }
            n -= 1;
            decimal_point /= 10;
        }
        cs = 1 + (3 << 24); // how many tens
        goto flt_lead;

    case 'f': // float
    doafloat:
        // do kilos
        if (flags & __RWLJ_METRIC_SUFFIX) {
            f64 divisor = 1000.0;
            if (flags & __RWLJ_METRIC_1024) {
                divisor = 1024.0;
            }
            while (flags < 0x4000000) {
                if ((number < divisor) && (number > -divisor)) {
                    break;
                }
                number /= divisor;
                flags += 0x1000000;
            }
        }
        // read the double into a string
        if (__rwlj_real_to_str(
                &sn, &len, num, &decimal_point, number, cast(u32) prec
            )) {
            flags |= __RWLJ_NEGATIVE;
        }
    dofloatfromg:
        tail[0] = 0;
        __rwlj_lead_sign(flags, lead);
        if (decimal_point == __RWLJ_SPECIAL) {
            s = cast(char *) sn;
            cs = 0;
            prec = 0;
            goto scopy;
        }
        s = num + 64;

        // handle the three decimal varieties
        if (decimal_point <= 0) {
            // handle 0.000*000xxxx
            *s = '0';
            s += 1;
            if (prec) {
                *s = '.';
                s += 1;
            }

            n = -decimal_point;
            if (n > prec) {
                n = prec;
            }
            isize i = n;
            while (i) {
                if (((cast(uintptr) s) & 3) == 0) {
                    break;
                }
                *s = '0';
                s += 1;
                i -= 1;
            }
            while (i >= 4) {
                *cast(u32 *) s = 0x30303030;
                s += 4;
                i -= 4;
            }
            while (i) {
                *s = '0';
                s += 1;
                i -= 1;
            }
            if (len + n > prec) {
                len = prec - n;
            }
            i = len;
            while (i) {
                *s = *sn;
                s += 1;
                sn += 1;
                i -= 1;
            }
            trailing_zeros = prec - (n + len);
            cs = 1 + (3 << 24); // how many tens did we write (for commas below)
        } else {
            cs = (flags & __RWLJ_TRIPLET_COMMA)
                     ? cast(u32)((600 - decimal_point) % 3)
                     : 0;
            if (decimal_point >= len) {
                // handle xxxx000*000.0
                n = 0;
                while (true) {
                    cs += 1;
                    if ((flags & __RWLJ_TRIPLET_COMMA) && (cs == 4)) {
                        cs = 0;
                        *s = ',';
                        s += 1;
                    } else {
                        *s = sn[n];
                        s += 1;
                        n += 1;
                        if (n >= len) {
                            break;
                        }
                    }
                }
                if (n < decimal_point) {
                    n = decimal_point - n;
                    if ((flags & __RWLJ_TRIPLET_COMMA) == 0) {
                        while (n) {
                            if (((cast(uintptr) s) & 3) == 0) {
                                break;
                            }

                            *s = '0';
                            s += 1;
                            n -= 1;
                        }
                        while (n >= 4) {
                            *cast(u32 *) s = 0x30303030;
                            s += 4;
                            n -= 4;
                        }
                    }
                    while (n) {
                        cs += 1;
                        if ((flags & __RWLJ_TRIPLET_COMMA) && (cs == 4)) {
                            cs = 0;
                            *s = ',';
                            s += 1;
                        } else {
                            *s = '0';
                            s += 1;
                            n -= 1;
                        }
                    }
                }
                // cs is how many tens
                cs = cast(u32)(s - (num + 64)) + (3 << 24);
                if (prec) {
                    *s = '.';
                    s += 1;
                    trailing_zeros = prec;
                }
            } else {
                // handle xxxxx.xxxx000*000
                n = 0;
                while (true) {
                    cs += 1;
                    if ((flags & __RWLJ_TRIPLET_COMMA) && (cs == 4)) {
                        cs = 0;
                        *s = ',';
                        s += 1;
                    } else {
                        *s = sn[n];
                        s += 1;
                        n += 1;
                        if (n >= decimal_point) {
                            break;
                        }
                    }
                }
                // cs is how many tens
                cs = cast(u32)(s - (num + 64)) + (3 << 24);
                if (prec) {
                    *s = '.';
                    s += 1;
                }
                if ((len - decimal_point) > prec) {
                    len = prec + decimal_point;
                }
                while (n < len) {
                    *s = sn[n];
                    s += 1;
                    n += 1;
                }
                trailing_zeros = prec - (len - decimal_point);
            }
        }
        prec = 0;

        // handle k,m,g,t
        if (flags & __RWLJ_METRIC_SUFFIX) {
            char idx = 1;
            if (flags & __RWLJ_METRIC_NOSPACE) {
                idx = 0;
            }
            tail[0] = idx;
            tail[1] = ' ';
            {
                // SI kilo is 'k', JEDEC and SI kibits are 'K'.
                if (flags >> 24) {
                    if (flags & __RWLJ_METRIC_1024) {
                        tail[idx + 1] = "_KMGT"[flags >> 24];
                    } else {
                        tail[idx + 1] = "_kMGT"[flags >> 24];
                    }
                    idx += 1;
                    // If printing kibits and not in jedec, add the 'i'.
                    if (flags & __RWLJ_METRIC_1024 &&
                        !(flags & __RWLJ_METRIC_JEDEC)) {
                        tail[idx + 1] = 'i';
                        idx += 1;
                    }
                    tail[0] = idx;
                }
            }
        };

    flt_lead:
        // get the length that we copied
        len = s - (num + 64);
        s = num + 64;
        goto scopy;

        if (flags & __RWLJ_METRIC_SUFFIX) {
            if (n64 < 1024) {
                prec = 0;
            } else if (prec == -1) {
                prec = 1;
            }
            number = cast(f64) cast(i64) n64;
            goto doafloat;
        }

        // convert to string
        s = num + __RWLJ_NUMSZ;
        len = 0;

        while (true) {
            // do in 32-bit chunks (avoid lots of 64-bit divides even with
            // constant denominators)
            char *o = s - 8;
            if (n64 >= 100000000) {
                n = cast(isize)(n64 % 100000000);
                n64 /= 100000000;
            } else {
                n = cast(isize) n64;
                n64 = 0;
            }
            if ((flags & __RWLJ_TRIPLET_COMMA) == 0) {
                do {
                    s -= 2;
                    *cast(u16 *) s =
                        *cast(u16 *) & __rwlj_digitpair.pair[(n % 100) * 2];
                    n /= 100;
                } while (n);
            }
            while (n) {
                if ((flags & __RWLJ_TRIPLET_COMMA) && (len++ == 3)) {
                    len = 0;
                    s -= 1;
                    *s = ',';
                    o -= 1;
                } else {
                    s -= 1;
                    *s = cast(char)(n % 10) + '0';
                    n /= 10;
                }
            }
            if (n64 == 0) {
                if ((s[0] == '0') && (s != (num + __RWLJ_NUMSZ))) {
                    s += 1;
                }
                break;
            }
            while (s != o) {
                if ((flags & __RWLJ_TRIPLET_COMMA) && (len++ == 3)) {
                    len = 0;
                    s -= 1;
                    *s = ',';
                    o -= 1;
                } else {
                    s -= 1;
                    *s = '0';
                }
            }
        }

        tail[0] = 0;
        __rwlj_lead_sign(flags, lead);

        // get the length that we copied
        len = (num + __RWLJ_NUMSZ) - s;
        if (len == 0) {
            s -= 1;
            *s = '0';
            len = 1;
        }
        cs = cast(u32)(len + (3 << 24));
        if (prec < 0) {
            prec = 0;
        }

    scopy:
        // get remaining_whitespace=leading/trailing space, prec=leading
        // zeros
        if (prec < len) {
            prec = len;
        }
        n = prec + lead[0] + tail[0] + trailing_zeros;
        if (remaining_whitespace < n) {
            remaining_whitespace = n;
        }
        remaining_whitespace -= n;
        prec -= len;

        // handle right justify and leading zeros
        if ((flags & __RWLJ_LEFTJUST) == 0) {
            // if leading zeros, everything is in pr
            if (flags & __RWLJ_LEADINGZERO) {
                prec =
                    (remaining_whitespace > prec) ? remaining_whitespace : prec;
                remaining_whitespace = 0;
            } else {
                // if no leading zeros, then no commas
                flags &= cast(u32) ~__RWLJ_TRIPLET_COMMA;
            }
        }

        // copy the spaces and/or zeros
        if (remaining_whitespace + prec) {
            isize i = 0;
            u32 c = 0;

            // copy leading spaces (or when doing %8.4d stuff)
            if ((flags & __RWLJ_LEFTJUST) == 0) {
                while (remaining_whitespace > 0) {
                    i = remaining_whitespace;
                    remaining_whitespace -= i;
                    while (i) {
                        if (((cast(uintptr) bf) & 3) == 0) {
                            break;
                        }

                        *bf = ' ';
                        bf += 1;
                        i -= 1;
                    }
                    while (i >= 4) {
                        *cast(u32 *) bf = 0x20202020;
                        bf += 4;
                        i -= 4;
                    }
                    while (i) {
                        *bf = ' ';
                        bf += 1;
                        i -= 1;
                    }
                }
            }

            // copy leader
            sn = lead + 1;
            while (lead[0]) {
                i = lead[0];
                lead[0] -= cast(char) i;
                while (i) {
                    *bf = *sn;
                    bf += 1;
                    sn += 1;
                    i -= 1;
                }
            }

            // copy leading zeros
            c = cs >> 24;
            cs &= 0xffffff;
            cs = (flags & __RWLJ_TRIPLET_COMMA)
                     ? ((c - ((cast(u32) prec + cs) % (c + 1))))
                     : 0;
            while (prec > 0) {
                i = prec;
                prec -= i;
                if ((flags & __RWLJ_TRIPLET_COMMA) == 0) {
                    while (i) {
                        if ((cast(uintptr) bf & 3) == 0) {
                            break;
                        }
                        *bf = '0';
                        bf += 1;
                        i -= 1;
                    }
                    while (i >= 4) {
                        *cast(u32 *) bf = 0x30303030;
                        bf += 4;
                        i -= 4;
                    }
                }
                while (i) {
                    if ((flags & __RWLJ_TRIPLET_COMMA) && (cs++ == c)) {
                        cs = 0;
                        *bf = ',';
                        bf += 1;
                    } else {
                        *bf = '0';
                        bf += 1;
                    }
                    i -= 1;
                }
            }
        }

        // copy leader if there is still one
        sn = lead + 1;
        while (lead[0]) {
            i32 i = lead[0];
            lead[0] -= cast(char) i;
            while (i) {
                *bf = *sn;
                bf += 1;
                sn += 1;
                i -= 1;
            }
        }

        // copy the string
        n = len;
        while (n) {
            isize i = n;
            n -= i;
            __RWLJ_UNALIGNED(while (i >= 4) {
                *cast(u32 volatile *) bf = *cast(u32 volatile *) s;
                bf += 4;
                s += 4;
                i -= 4;
            })
            while (i) {
                *bf = *s;
                bf += 1;
                s += 1;
                i -= 1;
            }
        }

        // copy trailing zeros
        while (trailing_zeros) {
            isize i = trailing_zeros;
            trailing_zeros -= i;
            while (i) {
                if ((cast(uintptr) bf & 3) == 0) {
                    break;
                }
                *bf = '0';
                bf += 1;
                i -= 1;
            }
            while (i >= 4) {
                *cast(u32 *) bf = 0x30303030;
                bf += 4;
                i -= 4;
            }
            while (i) {
                *bf = '0';
                bf += 1;
                i -= 1;
            }
        }

        // copy tail if there is one
        sn = tail + 1;
        while (tail[0]) {
            i32 i = tail[0];
            tail[0] -= (char)i;
            while (i) {
                *bf = *sn;
                bf += 1;
                sn += 1;
                i -= 1;
            }
        }

        // handle the left justify
        if (flags & __RWLJ_LEFTJUST)
            if (remaining_whitespace > 0) {
                while (remaining_whitespace) {
                    isize i = remaining_whitespace;
                    remaining_whitespace -= i;
                    while (i) {
                        if ((cast(uintptr) bf & 3) == 0) break;
                        *bf = ' ';
                        bf += 1;
                        i -= 1;
                    }
                    while (i >= 4) {
                        *cast(u32 *) bf = 0x20202020;
                        bf += 4;
                        i -= 4;
                    }
                    while (i) {
                        i -= 1;
                        *bf = ' ';
                        bf += 1;
                    }
                }
            }
    }

    return cast(isize)(bf - cast(char *) buf.data);
}

i64
rwlj_conv_i64_from_string(rwljString s, bool *ok)
{
    bool is_valid = true;

    // Best effort in case the buffer value overflows i64
    union {
        i64 i;
        u64 u;
    } res = { 0 };
    if (s.data == NULL || s.len == 0) {
        return 0;
    }

    rwljString num = s;
    bool is_negative = false;
    if (s.data[0] == '-') {
        is_negative = true;
        num.data = &num.data[1];
        num.len -= 1;
    }

    usize mul = 1;
    for (isize i = num.len - 1; i >= 0; i -= 1) {
        u8 x = cast(u8) num.data[i];
        if (!rwlj_is_digit(x)) {
            is_valid = false;
            break;
        }

        res.u += cast(usize)(x - '0') * mul;
        mul *= 10;
    }

    if (ok != NULL) {
        *ok = is_valid;
    }

    return is_negative ? -(res.i) : res.i;
}

u64
rwlj_conv_u64_from_string(rwljString s, u8 fmt, bool *ok)
{
    bool is_valid = true;

    if (s.data == NULL || s.len == 0) {
        return 0;
    }

    u64 res = 0;
    usize base = 10;
    switch (fmt) {
    case 'X':
    case 'x':
        base = 16;
        break;
    case 'o':
        base = 7;
        break;
    case 'b':
        base = 2;
        break;
    case 'u':
    case 'd':
        break;
    default:
        if (ok != NULL) {
            *ok = false;
        }
        return 0;
    }

    usize mul = 1;
    for (isize i = s.len - 1; i >= 0 && base != 16; i -= 1) {
        u8 x = cast(u8) s.data[i];
        if (!rwlj_is_digit(x)) {
            is_valid = false;
            break;
        }

        res += cast(usize)(x - '0') * mul;
        mul *= base;
    }
    for (isize i = s.len - 1; i >= 0 && base == 16; i -= 1) {
        u8 x = cast(u8) s.data[i];
        if (!rwlj_is_digit_hex(x)) {
            is_valid = false;
            break;
        }

        u8 value = rwlj_is_alpha(x) ? cast(u8)(rwlj_to_lower(x) - 'a' + 10)
                                    : cast(u8)(x - '0');
        res += value * mul;
        mul *= base;
    }

    if (ok != NULL) {
        *ok = is_valid;
    }

    return res;
}

u64
rwlj_conv_u64_from_string_prefix(rwljString s, bool *ok)
{
    if (s.data == NULL || s.len == 0) {
        return 0;
    }

    u64 res = 0;
    if (s.len > 2 && s.data[0] == '0' && !rwlj_is_digit(s.data[1])) {
        u8 chr = cast(u8) s.data[1];
        switch (chr) {
        case 'x':
        case 'X':
        case 'o':
        case 'b':
            res = rwlj_conv_u64_from_string(rwlj_string(&s, 2, s.len), chr, ok);
            break;
        default:
            if (ok != NULL) {
                *ok = false;
            }
            return 0;
        }
    }

    return res;
}

f64
rwlj_conv_f64_from_string(rwljString s, bool *ok)
{
    rwlj_not_implemented();
    rwlj_unused(ok);

    if (s.data == NULL || s.len <= 0) {
        return 0;
    }

    return 0;
}

// Formatting procedures

// TODO: document each conversion specifier
internal isize
__rwlj_bprintf_va(
    rwljSlice_U8 buf,
    bool has_new_line,
    char const *fmt,
    va_list ap
)
{
    enum rwljLength_Modifier { RWLJ_INT, RWLJ_CHAR, RWLJ_SHORT, RWLJ_LONG };
    typedef i8 rwljLength_Modifier;
    typedef struct rwljConv_State {
        isize field_width;
        isize precision;
        isize base;
        struct {
            bool alternate;
            bool zero;
            bool minus;
            bool blank;
            bool sign;
        } flags;
        rwljLength_Modifier length_modifier;
    } rwljConv_State;
    rwljConv_State state = { .base = 10, .precision = 6 };

    if (fmt == NULL || buf.data == NULL) {
        return 0;
    }

    char *string = cast(char *) fmt;
    isize bytes_written = 0;
    for (isize i = 0; i < buf.len && bytes_written < buf.len && string[i];
         i += 1) {
        if (string[i] != '%') {
            buf.data[bytes_written] = cast(u8) string[i];
            bytes_written += 1;
            continue;
        }
        if (string[i + 1] == '%') {
            i += 1;
            buf.data[bytes_written] = cast(u8) string[i];
            bytes_written += 1;
            continue;
        }
        i += 1;

        // Parse flags
        for (; i < buf.len; i += 1) {
            switch (string[i]) {
            case '#':
                state.flags.alternate = true;
                continue;
            case '0':
                state.flags.zero = !state.flags.minus;
                continue;
            case '-':
                state.flags.minus = true;
                state.flags.zero = false;
                continue;
            case ' ':
                state.flags.blank = !state.flags.sign;
                continue;
            case '+':
                state.flags.sign = true;
                state.flags.blank = false;
                continue;
            }
            break;
        }

        // Parse field width
        for (; i < buf.len && rwlj_is_digit(string[i]); i += 1) {
            if (string[i] == '0' && state.field_width <= 0) {
                continue;
            }
            // Also skip extra zeros before non-zero value
            state.field_width *= 10;
            state.field_width += string[i] - '0';
        }

        // Parse precision
        if (string[i] == '.') {
            i += 1;
            state.precision = 0;

            bool precision_ignored = false;
            if (string[i] == '-') {
                precision_ignored = true;
                i += 1;
            }

            while (precision_ignored && i < buf.len &&
                   rwlj_is_digit(string[i])) {
                i += 1;
            }
            for (; i < buf.len && rwlj_is_digit(string[i]); i += 1) {
                state.precision *= 10;
                state.precision += string[i] - '0';
            }
        }

        // Parse length modifiers
        for (; i < buf.len && rwlj_is_alpha(string[i]); i += 1) {
            switch (string[i]) {
            case 'h':
                state.length_modifier =
                    state.length_modifier == RWLJ_CHAR ? RWLJ_SHORT : RWLJ_CHAR;
                continue;
            case 'l':
                state.length_modifier = RWLJ_LONG;
                continue;
            }
            break;
        }

        // Parse conversion specifiers
        u8 conv_buf[512] = { 0 };
        rwljSlice_U8 conv = rwlj_slice_from_buf(conv_buf);
        isize conv_bytes_written = 0;

        struct {
            i64 i;
            u64 u;
            f64 f;
        } value = { 0 };

        switch (string[i]) {
        case 'd':
        case 'i':
            switch (cast(enum rwljLength_Modifier) state.length_modifier) {
            case RWLJ_INT:
            case RWLJ_CHAR:
            case RWLJ_SHORT:
                value.i = cast(i64) va_arg(ap, i32);
                break;
            case RWLJ_LONG:
                value.i = cast(i64) va_arg(ap, i64);
                break;
            }

            if (value.i == 0 && state.precision == 0) {
                continue;
            }

            conv_bytes_written = rwlj_conv_string_from_i64(conv, value.i);

            // Discard the sign, we'll put it ourselves
            if (value.i < 0) {
                conv_bytes_written -= 1;
                conv.data = &conv.data[1];
            }

            break;
        case 'b':
        case 'o':
        case 'u':
        case 'x':
        case 'X':
            switch (cast(enum rwljLength_Modifier) state.length_modifier) {
            case RWLJ_INT:
            case RWLJ_CHAR:
            case RWLJ_SHORT:
                value.u = cast(u64) va_arg(ap, i32);
                break;
            case RWLJ_LONG:
                value.u = cast(u64) va_arg(ap, i64);
                break;
            }

            if (value.u == 0 && state.precision == 0) {
                continue;
            }

            if (state.flags.alternate && string[i] != 'u') {
                conv.data[0] = '0';
                conv.data[1] = cast(u8) string[i];
                conv_bytes_written += 2;
            }

            conv_bytes_written += rwlj_conv_string_from_u64(
                cast(rwljSlice_U8)
                    rwlj_slice(&conv, conv_bytes_written, conv.len),
                value.u,
                cast(u8) string[i]
            );

            break;
        case 'A':
        case 'a':
        case 'G':
        case 'g':
        case 'E':
        case 'e':
        case 'f':
            value.f = va_arg(ap, f64);
            conv_bytes_written = rwlj_conv_string_from_f64(
                conv, value.f, cast(u8) string[i], state.precision
            );

            // Discard the sign, we'll put it ourselves
            if (value.f < 0) {
                conv_bytes_written -= 1;
                conv.data = &conv.data[1];
            }

            break;
        case 'p': {
            void *addr = va_arg(ap, void *);
            if (addr == NULL) {
                conv_bytes_written += rwlj_string_write(
                    cast(rwljSlice_U8)
                        rwlj_slice(&conv, conv_bytes_written, conv.len),
                    STRING("<nil>")
                );

                break;
            }
            value.u = cast(uintptr) addr;

            u8 ptr_fmt = 'x';
            conv.data[0] = '0';
            conv.data[1] = ptr_fmt;
            conv_bytes_written += 2;
            conv_bytes_written += rwlj_conv_string_from_u64(
                cast(rwljSlice_U8)
                    rwlj_slice(&conv, conv_bytes_written, conv.len),
                value.u,
                ptr_fmt
            );

            break;
        }
        case 's': {
            char *cstr = va_arg(ap, char *);
            if (cstr == NULL) {
                continue;
            }

            // Turn cstr into a slice
            rwljString str = rwlj_string_from_ptr(
                cstr, 0, rwlj_cstring_len(cstr, buf.len - bytes_written)
            );
            conv_bytes_written += rwlj_string_write(
                cast(rwljSlice_U8)
                    rwlj_slice(&conv, conv_bytes_written, conv.len),
                str
            );

            break;
        }
        case 'S': {
            rwljString s = va_arg(ap, rwljString);
            conv_bytes_written += rwlj_string_write(
                cast(rwljSlice_U8)
                    rwlj_slice(&conv, conv_bytes_written, conv.len),
                s
            );

            break;
        }
        case 't': {
            rwljString boolean =
                va_arg(ap, i32) ? STRING("true") : STRING("false");
            conv_bytes_written += rwlj_string_write(
                cast(rwljSlice_U8)
                    rwlj_slice(&conv, conv_bytes_written, conv.len),
                boolean
            );

            break;
        }
        case 'c':
            value.i = va_arg(ap, i32);
            if (rwlj_slice_set(&conv, conv_bytes_written, cast(u8) value.i)) {
                bytes_written += 1;
            }

            break;
        }

        // Leading chars
        u8 leading = (value.i < 0 || value.f < 0) ? '-'
                     : state.flags.sign           ? '+'
                     : state.flags.blank          ? ' '
                                                  : 0;

        // Left justify with blanks or zeroes
        if (!state.flags.minus && state.field_width > 0) {
            if (leading) {
                if (state.flags.zero &&
                    rwlj_slice_set(&buf, bytes_written, leading)) {
                    bytes_written += 1;
                }
                state.field_width -= 1;
            }

            i32 fill = state.flags.zero ? '0' : ' ';

            // Don't pad if conversion is bigger than field width
            isize padding = state.field_width - conv_bytes_written;
            if (padding > 0) {
                usize bytes_to_copy =
                    cast(usize) rwlj_min(padding, buf.len - bytes_written);
                rwlj_memory_set(&buf.data[bytes_written], fill, bytes_to_copy);
                bytes_written += cast(isize) bytes_to_copy;
            }
        }
        if (!state.flags.zero && leading &&
            rwlj_slice_set(&buf, bytes_written, leading)) {
            bytes_written += 1;
            state.field_width -= 1;
        }

        usize bytes_to_copy =
            cast(usize) rwlj_min(conv_bytes_written, buf.len - bytes_written);
        rwlj_memory_copy(&buf.data[bytes_written], conv.data, bytes_to_copy);
        bytes_written += cast(isize) bytes_to_copy;

        // Right justify with blanks
        if (state.flags.minus) {
            // Don't pad if conversion is bigger than field width
            isize padding = state.field_width - conv_bytes_written;
            if (padding > 0) {
                usize _bytes_to_copy =
                    cast(usize) rwlj_min(padding, buf.len - bytes_written);
                rwlj_memory_set(&buf.data[bytes_written], ' ', _bytes_to_copy);
                bytes_written += cast(isize) _bytes_to_copy;
            }
        }
    }

    if (has_new_line && rwlj_slice_set(&buf, bytes_written, '\n')) {
        bytes_written += 1;
    }

    return bytes_written;
}

isize
rwlj_bprintf(rwljSlice_U8 buf, char const *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    isize len = __rwlj_bprintf_va(buf, false, fmt, ap);
    va_end(ap);

    return len;
}

isize
rwlj_bprintfln(rwljSlice_U8 buf, char const *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    isize len = __rwlj_bprintf_va(buf, true, fmt, ap);
    va_end(ap);

    return len;
}

internal isize
__rwlj_fprintf_va(rwljFile file, bool has_new_line, char const *fmt, va_list ap)
{
    u8 buf[4096] = { 0 };
    rwljSlice_U8 slice = rwlj_slice_from_buf(buf);
    isize len = __rwlj_bprintf_va(slice, has_new_line, fmt, ap);

    return rwlj_file_write(
        file, cast(rwljSlice_U8) rwlj_slice(&slice, 0, len), NULL
    );
}

isize
rwlj_fprintf(rwljFile file, char const *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    isize len = __rwlj_fprintf_va(file, false, fmt, ap);
    va_end(ap);

    return len;
}

isize
rwlj_fprintfln(rwljFile file, char const *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    isize len = __rwlj_fprintf_va(file, true, fmt, ap);
    va_end(ap);

    return len;
}

isize
rwlj_eprintf(char const *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    isize len =
        __rwlj_fprintf_va(*rwlj_get_file_standard(RWLJ_STDERR), false, fmt, ap);
    va_end(ap);

    return len;
}

isize
rwlj_eprintfln(char const *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    isize len =
        __rwlj_fprintf_va(*rwlj_get_file_standard(RWLJ_STDERR), true, fmt, ap);
    va_end(ap);

    return len;
}

isize
rwlj_printf(char const *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    isize len =
        __rwlj_fprintf_va(*rwlj_get_file_standard(RWLJ_STDOUT), false, fmt, ap);
    va_end(ap);

    return len;
}

isize
rwlj_printfln(char const *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    isize len =
        __rwlj_fprintf_va(*rwlj_get_file_standard(RWLJ_STDOUT), true, fmt, ap);
    va_end(ap);

    return len;
}

isize
rwlj_bprint(rwljSlice_U8 buf, rwljString s)
{
    return rwlj_string_write(buf, s);
}

isize
rwlj_bprintln(rwljSlice_U8 buf, rwljString s)
{
    isize bytes_written = rwlj_string_write(buf, s);
    if (rwlj_slice_set(&buf, bytes_written, '\n')) {
        bytes_written += 1;
    }

    return bytes_written;
}

isize
rwlj_fprint(rwljFile file, rwljString s)
{
    if (rwlj_file_write(file, rwlj_slice_from_string(&s, 0, s.len), NULL) ==
        -1) {
        return -1;
    }

    return s.len;
}

isize
rwlj_fprintln(rwljFile file, rwljString s)
{
    if (rwlj_fprint(file, s) == -1) {
        return -1;
    }

    rwljString newline = STRING("\n");
    if (rwlj_file_write(
            file, rwlj_slice_from_string(&newline, 0, newline.len), NULL
        ) == -1) {
        return -1;
    }

    return s.len + 1;
}

isize
rwlj_print(rwljString s)
{
    return rwlj_fprint(*rwlj_get_file_standard(RWLJ_STDOUT), s);
}

isize
rwlj_println(rwljString s)
{
    return rwlj_fprintln(*rwlj_get_file_standard(RWLJ_STDOUT), s);
}

isize
rwlj_eprint(rwljString s)
{
    return rwlj_fprint(*rwlj_get_file_standard(RWLJ_STDERR), s);
}

isize
rwlj_eprintln(rwljString s)
{
    return rwlj_fprintln(*rwlj_get_file_standard(RWLJ_STDERR), s);
}

// TODO: Give more init options to String_Builder (from buffer, arena or
// dynamic array)
void
rwlj_string_builder_init(
    rwljString_Builder *sb,
    isize capacity,
    rwljAllocator alloc
)
{
    sb->buf = rwlj_alloc(alloc, cast(usize) capacity);
    sb->capacity = sb->buf != NULL ? capacity : 0;
    sb->len = 0;
}

rwljString
rwlj_string_builder_write_i64(rwljString_Builder *sb, i64 number)
{
    isize start = sb->len;
    sb->len += rwlj_conv_string_from_i64(
        rwlj_slice_from_string_builder(sb, start, sb->capacity), number
    );

    return rwlj_string_from_ptr(sb->buf, start, sb->len);
}

rwljString
rwlj_string_builder_write_u64(rwljString_Builder *sb, u64 number, u8 fmt)
{
    isize start = sb->len;
    sb->len += rwlj_conv_string_from_u64(
        rwlj_slice_from_string_builder(sb, start, sb->capacity), number, fmt
    );

    return rwlj_string_from_ptr(sb->buf, start, sb->len);
}

rwljString
rwlj_string_builder_write_f64(
    rwljString_Builder *sb,
    f64 number,
    u8 fmt,
    i64 precision
)
{
    isize start = sb->len;
    sb->len += rwlj_conv_string_from_f64(
        rwlj_slice_from_string_builder(sb, start, sb->capacity),
        number,
        fmt,
        precision
    );

    return rwlj_string_from_ptr(sb->buf, start, sb->len);
}

rwljString
rwlj_string_builder_write_string(rwljString_Builder *sb, rwljString s)
{
    isize start = sb->len;
    sb->len += rwlj_string_write(
        rwlj_slice_from_string_builder(sb, start, sb->capacity), s
    );

    return rwlj_string_from_ptr(sb->buf, start, sb->len);
}

rwljString
rwlj_string_builder_to_string(rwljString_Builder *sb)
{
    return rwlj_string_from_ptr(sb->buf, 0, sb->len);
}

rwljString
rwlj_string_builder_clone(rwljString_Builder *sb, rwljAllocator alloc)
{
    return rwlj_string_clone(rwlj_string_builder_to_string(sb), alloc);
}

void
rwlj_string_builder_clear(rwljString_Builder *sb)
{
    sb->capacity = 0;
    sb->len = 0;
}

rwljString
rwlj_sbprintf(rwljString_Builder *sb, char const *fmt, ...)
{
    isize start = sb->len;
    va_list ap;

    va_start(ap, fmt);
    sb->len += __rwlj_bprintf_va(
        rwlj_slice_from_string_builder(sb, start, sb->capacity), false, fmt, ap
    );
    va_end(ap);

    return rwlj_string_from_ptr(sb->buf, start, sb->len);
}

rwljString
rwlj_sbprintfln(rwljString_Builder *sb, char const *fmt, ...)
{
    isize start = sb->len;
    va_list ap;

    va_start(ap, fmt);
    sb->len += __rwlj_bprintf_va(
        rwlj_slice_from_string_builder(sb, start, sb->capacity), true, fmt, ap
    );
    va_end(ap);

    return rwlj_string_from_ptr(sb->buf, start, sb->len);
}

rwljString
rwlj_sbprint(rwljString_Builder *sb, rwljString s)
{
    rwljSlice_U8 buf =
        rwlj_slice_from_ptr(cast(u8 *) sb->buf, sb->len, sb->capacity);
    isize bytes_written = rwlj_bprint(buf, s);

    return rwlj_string_from_ptr(sb->buf, 0, bytes_written);
}

rwljString
rwlj_sbprintln(rwljString_Builder *sb, rwljString s)
{
    rwljSlice_U8 buf =
        rwlj_slice_from_ptr(cast(u8 *) sb->buf, sb->len, sb->capacity);
    isize bytes_written = rwlj_bprint(buf, s);

    if (rwlj_slice_set(&buf, bytes_written, '\n')) {
        bytes_written += 1;
    }

    return rwlj_string_from_ptr(sb->buf, sb->len, bytes_written);
}

/*
 *  Time
 */

#ifdef RWLJ_OS_LINUX
rwljTime
rwlj_time_now(void)
{
    i32 id = 0;

#if defined(CLOCK_MONOTONIC_RAW)
    id = CLOCK_MONOTONIC_RAW;
#elif defined(CLOCK_MONOTONIC)
    id = CLOCK_MONOTONIC;
#else
    rwlj_panic("No monotonic clock");
#endif

    struct timespec timespec = { 0 };
    if (clock_gettime(id, &timespec) == 0) {
        return timespec.tv_sec * RWLJ_TIME_SECOND + timespec.tv_nsec;
    }

    return 0;
}

i64
rwlj_time_unix_now(void)
{
    struct timespec timespec = { 0 };
    if (clock_gettime(CLOCK_REALTIME, &timespec) == 0) {
        return timespec.tv_sec;
    }

    return 0;
}

rwljDuration
rwlj_time_sleep(rwljDuration time)
{
    if (time <= 0) {
        return 0;
    }

    rwljDuration seconds = time / RWLJ_TIME_SECOND;
    rwljDuration nano = time % RWLJ_TIME_SECOND;

    struct timespec timespec = { seconds, nano };
    struct timespec remaining = { 0 };
    if (clock_nanosleep(CLOCK_MONOTONIC, 0, &timespec, &remaining) == 0) {
        return 0;
    }

    return remaining.tv_sec * RWLJ_TIME_SECOND + remaining.tv_nsec;
}
#else  // RWLJ_OS_WINDOWS
rwljTime
rwlj_time_now(void)
{
    struct timespec timespec = { 0 };
    if (timespec_get(&timespec, TIME_UTC)) {
        return timespec.tv_sec * RWLJ_TIME_SECOND + timespec.tv_nsec;
    }

    return 0;
}

i64
rwlj_time_unix_now(void)
{
    struct timespec timespec = { 0 };
    if (timespec_get(&timespec, TIME_UTC)) {
        return timespec.tv_sec;
    }

    return 0;
}

rwljDuration
rwlj_time_sleep(rwljDuration time)
{
    rwlj_unused(time);
    rwlj_not_implemented();
    return 0;
}
#endif // RWLJ_OS_WINDOWS

rwljDuration
rwlj_time_diff(rwljTime t1, rwljTime t2)
{
    return t1 - t2;
}

rwljDuration
rwlj_time_since(rwljTime t)
{
    return rwlj_time_diff(rwlj_time_now(), t);
}

rwljDuration
rwlj_time_unix_diff(i64 t1, i64 t2)
{
    return t1 - t2;
}

rwljDuration
rwlj_time_unix_since(i64 t)
{
    return rwlj_time_unix_diff(rwlj_time_unix_now(), t);
}

/*
 *  Testing
 */

#define DESCRIBE(string)                                                       \
    do {                                                                       \
        rwlj_println(STRING(                                                   \
            "------------------------------------------------------------"     \
            "----"                                                             \
            "----------------"                                                 \
        ));                                                                    \
        rwlj_println(STRING(string));                                          \
        rwlj_println(STRING(                                                   \
            "------------------------------------------------------------"     \
            "----"                                                             \
            "----------------"                                                 \
        ));                                                                    \
    } while (false)

#define TEST(string)                                                           \
    for (bool loop = true, success = true;                                     \
         loop && rwlj_printfln("[%4d] - " string "...", RWLJ_COUNTER);         \
         loop = false,                                                         \
              success ? rwlj_no_op() : rwlj_println(STRING("FAILED")))

#define rwlj_testing_printf_info_args(file, line, function)                    \
    rwlj_printf("\t[%s:%d:%s()]: ", file, line, function)

#define rwlj_testing_printf_info()                                             \
    rwlj_testing_printf_info_args(RWLJ_FILE, RWLJ_LINE, RWLJ_FUNCTION)

#define rwlj_testing_printf(...)                                               \
    do {                                                                       \
        rwlj_testing_printf_info();                                            \
        rwlj_printf(__VA_ARGS__);                                              \
    } while (false)

#define rwlj_testing_printfln(...)                                             \
    do {                                                                       \
        rwlj_testing_printf_info();                                            \
        rwlj_printfln(__VA_ARGS__);                                            \
    } while (false)

#define rwlj_testing_expect(condition)                                         \
    do {                                                                       \
        if (!(condition)) {                                                    \
            rwlj_testing_printfln("Expected %s to be true", #condition);       \
            success = false;                                                   \
        }                                                                      \
    } while (false)

#define rwlj_testing_expectf(condition, ...)                                   \
    do {                                                                       \
        if (!(condition)) {                                                    \
            rwlj_testing_printf("Expected %s to be true: ", #condition);       \
            rwlj_printfln(__VA_ARGS__);                                        \
            success = false;                                                   \
        }                                                                      \
    } while (false)

// NOTE: Wrapping these procedures in macros is needed so that the __FILE__,
// __LINE__ and __func__ macros resolve to their site of usage rather than
// to the expect procedures
bool
__rwlj_testing_expect_value_i64(
    i64 value,
    i64 expected,
    char const *file,
    int line,
    char const *proc
)
{
    if (value != expected) {
        rwlj_testing_printf_info_args(file, line, proc);
        rwlj_printf("Expected %ld, got %ld", expected, value);
        return false;
    }

    return true;
}

#define rwlj_testing_expect_value_i64(value, expected)                         \
    __rwlj_testing_expect_value_i64(                                           \
        value, expected, RWLJ_FILE, RWLJ_LINE, RWLJ_FUNCTION                   \
    )

bool
__rwlj_testing_expect_value_u64(
    u64 value,
    u64 expected,
    char const *file,
    int line,
    char const *proc
)
{
    if (value != expected) {
        rwlj_testing_printf_info_args(file, line, proc);
        rwlj_printf("Expected %lu, got %lu", expected, value);
        return false;
    }

    return true;
}

#define rwlj_testing_expect_value_u64(value, expected)                         \
    __rwlj_testing_expect_value_u64(                                           \
        value, expected, RWLJ_FILE, RWLJ_LINE, RWLJ_FUNCTION                   \
    )

bool
__rwlj_testing_expect_value_f64(
    f64 value,
    f64 expected,
    char const *file,
    int line,
    char const *proc
)
{
    if (value != expected) {
        rwlj_testing_printf_info_args(file, line, proc);
        rwlj_printf("Expected %f, got %f", expected, value);
        return false;
    }

    return true;
}

#define rwlj_testing_expect_value_f64(value, expected)                         \
    __rwlj_testing_expect_value_f64(                                           \
        value, expected, RWLJ_FILE, RWLJ_LINE, RWLJ_FUNCTION                   \
    )

bool
__rwlj_testing_expect_value_string(
    rwljString value,
    rwljString expected,
    char const *file,
    int line,
    char const *proc
)
{
    if (!rwlj_string_are_equal(value, expected)) {
        rwlj_testing_printf_info_args(file, line, proc);
        rwlj_printf("Expected %S, got %S", expected, value);
        return false;
    }

    return true;
}

#define rwlj_testing_expect_value_string(value, expected)                      \
    __rwlj_testing_expect_value_string(                                        \
        value, expected, RWLJ_FILE, RWLJ_LINE, RWLJ_FUNCTION                   \
    )

#define rwlj_testing_expect_value_symbol(value, expected)                      \
    do {                                                                       \
        if (value != expected) {                                               \
            rwlj_testing_printfln("Expected %s, got %s", #expected, #value);   \
            success = false;                                                   \
        }                                                                      \
    } while (false)

// clang-format off
#define __rwlj_testing_expect_value(value, expected, file, line, proc)         \
    _Generic((value),                                                          \
    i8: __rwlj_testing_expect_value_i64,                                       \
    i16: __rwlj_testing_expect_value_i64,                                      \
    i32: __rwlj_testing_expect_value_i64,                                      \
    i64: __rwlj_testing_expect_value_i64,                                      \
    u8: __rwlj_testing_expect_value_u64,                                       \
    u16: __rwlj_testing_expect_value_u64,                                      \
    u32: __rwlj_testing_expect_value_u64,                                      \
    u64: __rwlj_testing_expect_value_u64,                                      \
    f32: __rwlj_testing_expect_value_f64,                                      \
    f64: __rwlj_testing_expect_value_f64,                                      \
    rwljString: __rwlj_testing_expect_value_string                             \
    )(value, expected, file, line, proc)
// clang-format on

#define rwlj_testing_expect_value(value, expected)                             \
    do {                                                                       \
        if (!__rwlj_testing_expect_value(                                      \
                value, expected, RWLJ_FILE, RWLJ_LINE, RWLJ_FUNCTION           \
            )) {                                                               \
            rwlj_println(STRING(""));                                          \
            success = false;                                                   \
        }                                                                      \
    } while (false)

#define rwlj_testing_expect_valuef(value, expected, ...)                       \
    do {                                                                       \
        if (!__rwlj_testing_expect_value(                                      \
                value, expected, RWLJ_FILE, RWLJ_LINE, RWLJ_FUNCTION           \
            )) {                                                               \
            rwlj_printf(": ");                                                 \
            rwlj_printfln(__VA_ARGS__);                                        \
            success = false;                                                   \
        }                                                                      \
    } while (false)

#define rwlj_testing_fail()                                                    \
    do {                                                                       \
        success = false;                                                       \
    } while (false)

#endif // RWLJ_IMPLEMENTATION
