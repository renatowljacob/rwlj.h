#include <assert.h>
#ifdef __linux__
#include <errno.h>
#endif
#include <math.h>
#include <stdio.h>
#include <string.h>

#define STB_SPRINTF_IMPLEMENTATION
#include "vendor/stb_sprintf.h"

#define RWLJ_IMPLEMENTATION
#include "rwlj.h"

typedef struct rwljEntry_U64_U64 {
    u64 hash;
    isize next;
    u64 key;
    u64 value;
} rwljEntry_U64_U64;
typedef struct rwljArray_Entry_U64_U64 {
    rwljEntry_U64_U64 *data;
    isize len;
    isize capacity;
    rwljArray_Kind kind;
    rwljArena *arena;
    usize item_size;
} rwljArray_Entry_U64_U64;
typedef struct rwljSlice_Entry_U64_U64 {
    rwljEntry_U64_U64 *data;
    isize len;
} rwljSlice_Entry_U64_U64;
typedef struct rwljMap_U64_U64 {
    rwljArena *arena;
    isize capacity;
    rwljSlice_Isize hashes;
    rwljHash_Proc *hash_proc;
    rwljArray_Entry_U64_U64 entries;
} rwljMap_U64_U64;
_Bool
rwlj_map_u64_u64_alloc(rwljMap_U64_U64 *map, isize capacity, rwljArena *arena);
_Bool
rwlj_map_u64_u64_alloc(rwljMap_U64_U64 *map, isize capacity, rwljArena *arena)
{
    if (map == ((void *)0) || arena == ((void *)0)) {
        return 0;
    }
    usize hashes_size = (usize)(capacity * (isize)(sizeof(isize)));
    rwljSlice_Isize hashes = {
        rwlj_arena_alloc_aligned(arena, hashes_size, (isize)(sizeof(void *))),
        capacity,
    };
    if (hashes.data == ((void *)0)) {
        return 0;
    }
    usize entries_size =
        (usize)(capacity * (isize)(sizeof(rwljSlice_Entry_U64_U64)));
    rwljSlice_Entry_U64_U64 entries_data = {
        rwlj_arena_alloc_aligned(arena, entries_size, (isize)(sizeof(void *))),
        capacity,
    };
    if (entries_data.data == ((void *)0)) {
        return 0;
    }
    rwljArray_Entry_U64_U64 entries = { 0 };
    do {
        (&entries)->arena = ((void *)0);
        (&entries)->len = 0;
        (&entries)->capacity = (&entries_data)->len;
        (&entries)->kind = RWLJ_ARRAY_FIXED;
        (&entries)->item_size = (isize)(sizeof((&entries)->data[0]));
        (&entries)->data = (&entries_data)->data;
    } while (0);
    (void)((((&entries)->kind == RWLJ_ARRAY_GROWING &&
             (&entries)->len < (&entries)->capacity) ||
            __rwlj_array_resize(
                (rwljArray_I64 *)&entries, (8 + ((&entries)->capacity) * 2)
            )) || ((&entries)->kind == RWLJ_ARRAY_FIXED &&
                   (&entries)->len < (&entries)->capacity)
               ? ((&entries)->data[((&entries)->len)] =
                      ((rwljEntry_U64_U64){ 0 }),
                  (&entries)->len += 1,
                  1)
               : 0);
    map->arena = arena;
    map->capacity = capacity;
    map->hashes = hashes;
    map->entries = entries;
    return 1;
}
_Bool rwlj_map_u64_u64_init_reserve(
    rwljMap_U64_U64 *map,
    rwljHash_Proc *callback,
    isize capacity,
    rwljArena *arena
);
_Bool
rwlj_map_u64_u64_init_reserve(
    rwljMap_U64_U64 *map,
    rwljHash_Proc *callback,
    isize capacity,
    rwljArena *arena
)
{
    if (map == ((void *)0) || arena == ((void *)0)) {
        return 0;
    }
    _Bool ok = rwlj_map_u64_u64_alloc(map, capacity, arena);
    if (ok) {
        map->hash_proc = callback;
    }
    return ok;
}
_Bool rwlj_map_u64_u64_init(
    rwljMap_U64_U64 *map,
    rwljHash_Proc *callback,
    rwljArena *arena
);
_Bool
rwlj_map_u64_u64_init(
    rwljMap_U64_U64 *map,
    rwljHash_Proc *callback,
    rwljArena *arena
)
{
    isize capacity = (8 + (0) * 2);
    return rwlj_map_u64_u64_init_reserve(map, callback, capacity, arena);
}
void rwlj_map_u64_u64_rehash(rwljMap_U64_U64 *new, rwljMap_U64_U64 *old);
void
rwlj_map_u64_u64_rehash(rwljMap_U64_U64 *new, rwljMap_U64_U64 *old)
{
    if (new == ((void *)0) || old == ((void *)0)) {
        return;
    }
    for (isize i = 0; i < old->entries.len; i += 1) {
        rwljEntry_U64_U64 old_entry = old->entries.data[i];
        u64 slot = old_entry.hash % (u64)old->hashes.len;
        isize idx = old->hashes.data[slot];
        if (idx == 0) {
            continue;
        }
        old_entry.next = 0;
        u64 new_slot = old_entry.hash % (u64)new->hashes.len;
        isize new_idx = new->hashes.data[new_slot];
        if (new_idx == 0) {
            new->hashes.data[new_slot] = idx;
            (void)((((&new->entries)->kind == RWLJ_ARRAY_GROWING &&
                     (&new->entries)->len < (&new->entries)->capacity) ||
                    __rwlj_array_resize(
                        (rwljArray_I64 *)&new->entries,
                        (8 + ((&new->entries)->capacity) * 2)
                    )) || ((&new->entries)->kind == RWLJ_ARRAY_FIXED &&
                           (&new->entries)->len < (&new->entries)->capacity)
                       ? ((&new->entries)->data[((&new->entries)->len)] =
                              (old_entry),
                          (&new->entries)->len += 1,
                          1)
                       : 0);
            continue;
        }
        rwljEntry_U64_U64 *new_entry = &new->entries.data[new_idx];
        while (new_entry->next != 0) {
            new_entry = &new->entries.data[new_entry->next];
        }
        new_entry->next = new->entries.len;
        (void)((((&new->entries)->kind == RWLJ_ARRAY_GROWING &&
                 (&new->entries)->len < (&new->entries)->capacity) ||
                __rwlj_array_resize(
                    (rwljArray_I64 *)&new->entries,
                    (8 + ((&new->entries)->capacity) * 2)
                )) || ((&new->entries)->kind == RWLJ_ARRAY_FIXED &&
                       (&new->entries)->len < (&new->entries)->capacity)
                   ? ((&new->entries)->data[((&new->entries)->len)] =
                          (old_entry),
                      (&new->entries)->len += 1,
                      1)
                   : 0);
    }
}
_Bool rwlj_map_u64_u64_reserve(rwljMap_U64_U64 *map, isize new_capacity);
_Bool
rwlj_map_u64_u64_reserve(rwljMap_U64_U64 *map, isize new_capacity)
{
    if (map == ((void *)0) || map->arena == ((void *)0) ||
        new_capacity < map->capacity) {
        return 0;
    }
    rwljMap_U64_U64 old_map = *map;
    _Bool ok = rwlj_map_u64_u64_alloc(map, new_capacity, map->arena);
    if (!ok) {
        return 0;
    }
    memcpy(
        map->entries.data,
        old_map.entries.data,
        (usize)(old_map.entries.len * (isize)(sizeof(old_map.entries.data[0])))
    );
    rwlj_map_u64_u64_rehash(map, &old_map);
    return 1;
}
_Bool rwlj_map_u64_u64_grow(rwljMap_U64_U64 *map);
_Bool
rwlj_map_u64_u64_grow(rwljMap_U64_U64 *map)
{
    return rwlj_map_u64_u64_reserve(map, (8 + (map->capacity) * 2));
}
_Bool rwlj_map_u64_u64_is_full(rwljMap_U64_U64 *map);
_Bool
rwlj_map_u64_u64_is_full(rwljMap_U64_U64 *map)
{
    return (isize)(0.75 * (f64)map->entries.capacity) < map->entries.len;
}
_Bool rwlj_map_u64_u64_set(rwljMap_U64_U64 *map, u64 key, u64 value);
_Bool
rwlj_map_u64_u64_set(rwljMap_U64_U64 *map, u64 key, u64 value)
{
    if (map == ((void *)0)) {
        return 0;
    }
    if (rwlj_map_u64_u64_is_full(map)) {
        _Bool ok = rwlj_map_u64_u64_grow(map);
        if (!ok) {
            return 0;
        }
    }
    u64 hash = map->hash_proc(&key, (usize)(isize)(sizeof(key)));
    u64 slot = hash % (u64)map->hashes.len;
    isize idx = map->hashes.data[slot];
    if (idx == 0) {
        map->hashes.data[slot] = map->entries.len;
    } else {
        rwljEntry_U64_U64 *prev_entry = &map->entries.data[idx];
        while (prev_entry->next != 0) {
            if (hash == prev_entry->hash) {
                prev_entry->value = value;
                return 1;
            }
            prev_entry = &map->entries.data[prev_entry->next];
        }
        prev_entry->next = map->entries.len;
    }
    rwljEntry_U64_U64 entry = {
        .hash = hash,
        .key = key,
        .value = value,
    };
    (void)((((&map->entries)->kind == RWLJ_ARRAY_GROWING &&
             (&map->entries)->len < (&map->entries)->capacity) ||
            __rwlj_array_resize(
                (rwljArray_I64 *)&map->entries,
                (8 + ((&map->entries)->capacity) * 2)
            )) || ((&map->entries)->kind == RWLJ_ARRAY_FIXED &&
                   (&map->entries)->len < (&map->entries)->capacity)
               ? ((&map->entries)->data[((&map->entries)->len)] = (entry),
                  (&map->entries)->len += 1,
                  1)
               : 0);
    return 1;
}
u64 rwlj_map_u64_u64_get(rwljMap_U64_U64 *map, u64 key, _Bool *ok);
u64
rwlj_map_u64_u64_get(rwljMap_U64_U64 *map, u64 key, _Bool *ok)
{
    _Bool _ok = 1;
    do {
        if (map != ((void *)0)) {
            break;
        }
        rwlj_eprintfln(
            "Assertion failure at %s:%d:%s()",
            "/home/espritmakomako/Repos/projects/rwlj.h/tests.c",
            15,
            __func__
        );
        __builtin_trap();
    } while (0);
    u64 hash = map->hash_proc(&key, (isize)(sizeof(key)));
    u64 slot = hash % (u64)map->hashes.len;
    isize idx = map->hashes.data[slot];
    _Bool found = 0;
    rwljEntry_U64_U64 entry = map->entries.data[idx];
    do {
        if (hash == entry.hash) {
            found = 1;
            break;
        }
        entry = map->entries.data[entry.next];
    } while (entry.next != 0);
    if (!found) {
        _ok = 0;
        entry.value = map->entries.data[0].value;
    }
    if (ok != ((void *)0)) {
        *ok = _ok;
    }
    return entry.value;
}

// GENERIC_MAP(u64, U64, u64, u64, U64, u64)
GENERIC_MAP(char *, CString, cstring, u64, U64, u64)

// The dumbest tests you'll ever gonna see

typedef void (*rwljTest_Proc)(void);

void
test_math(void)
{
    DESCRIBE("Math procedures tests");

    TEST("Identifies infinity")
    {
        rwlj_testing_expect(!rwlj_is_inf(0.0));
        rwlj_testing_expect(!rwlj_is_inf(-0.0));
        rwlj_testing_expect(!rwlj_is_inf(RWLJ_F64_MAX));
        rwlj_testing_expect(!rwlj_is_inf(RWLJ_F64_MIN));
    }

    TEST("Identifies NaNs")
    {
        rwlj_testing_expect(!rwlj_is_nan(0.0));
        rwlj_testing_expect(!rwlj_is_nan(-0.0));
        rwlj_testing_expect(!rwlj_is_nan(RWLJ_F64_MAX));
        rwlj_testing_expect(!rwlj_is_nan(RWLJ_F64_MIN));
    }

    f64 min_subnormal = 4.94065645841246544177e-324;
    f64 max_subnormal = 2.22507385850720088902e-308;
    TEST("Identifies subnormals")
    {
        rwlj_testing_expect(rwlj_is_subnormal(0.0));
        rwlj_testing_expect(rwlj_is_subnormal(-0.0));
        rwlj_testing_expect(rwlj_is_subnormal(min_subnormal));
        rwlj_testing_expect(rwlj_is_subnormal(max_subnormal));
        rwlj_testing_expect(rwlj_is_subnormal(-min_subnormal));
        rwlj_testing_expect(rwlj_is_subnormal(-max_subnormal));
        rwlj_testing_expect(!rwlj_is_subnormal(RWLJ_F64_MAX));
        rwlj_testing_expect(!rwlj_is_subnormal(RWLJ_F64_MIN));
        rwlj_testing_expect(!rwlj_is_subnormal(3.14159265));
    }

    TEST("Classifies floats correctly")
    {
        rwlj_testing_expect_value(
            rwlj_classify(min_subnormal), RWLJ_FLOAT_CLASS_SUBNORMAL
        );
        rwlj_testing_expect_value(
            rwlj_classify(max_subnormal), RWLJ_FLOAT_CLASS_SUBNORMAL
        );
        rwlj_testing_expect_value(
            rwlj_classify(-min_subnormal), RWLJ_FLOAT_CLASS_SUBNORMAL
        );
        rwlj_testing_expect_value(
            rwlj_classify(-max_subnormal), RWLJ_FLOAT_CLASS_SUBNORMAL
        );
        rwlj_testing_expect_value(
            rwlj_classify(RWLJ_F64_MIN), RWLJ_FLOAT_CLASS_NORMAL
        );
        rwlj_testing_expect_value(
            rwlj_classify(3.14159265), RWLJ_FLOAT_CLASS_NORMAL
        );
        rwlj_testing_expect_value(
            rwlj_classify(RWLJ_F64_MAX), RWLJ_FLOAT_CLASS_NORMAL
        );
    }
}

void
test_conversion(void)
{
    DESCRIBE("Conversion tests");

    TEST("Converts signed integers from strings")
    {
        bool ok = false;

        rwlj_testing_expect_value(
            rwlj_conv_i64_from_string(STRING("0"), &ok), 0
        );
        rwlj_testing_expect(ok);

        rwlj_testing_expect_value(
            rwlj_conv_i64_from_string(STRING("123456789"), &ok), 123456789
        );
        rwlj_testing_expect(ok);

        rwlj_testing_expect_value(
            rwlj_conv_i64_from_string(STRING("-123456789"), &ok), -123456789
        );
        rwlj_testing_expect(ok);
    }

    TEST("Converts unsigned decimal integers from strings")
    {
        bool ok = false;

        rwlj_testing_expect_value(
            rwlj_conv_u64_from_string(STRING("0"), 'u', &ok), 0
        );
        rwlj_testing_expect(ok);

        rwlj_testing_expect_value(
            rwlj_conv_u64_from_string(STRING("123456789"), 'u', &ok), 123456789
        );
        rwlj_testing_expect(ok);
    }

    TEST("Converts unsigned hexadecimal integers from strings")
    {
        bool ok = false;

        rwlj_testing_expect_value(
            rwlj_conv_u64_from_string(STRING("0db8"), 'x', &ok), 3512
        );
        rwlj_testing_expect(ok);
    }

    TEST("Converts unsigned binary integers from strings")
    {
        bool ok = false;

        rwlj_testing_expect_value(
            rwlj_conv_u64_from_string(STRING("101010"), 'b', &ok), 42
        );
        rwlj_testing_expect(ok);
    }
}

void
test_arena(void)
{
    DESCRIBE("rwljArena tests");

    usize base = cast(usize) rwlj_align_pow2(
        RWLJ_MEMORY_BUFFER_HEADER,
        rwlj_max(RWLJ_DEFAULT_ALIGNMENT, rwlj_align_of(rwljMemory_Buffer))
    );

    TEST("Default static arena")
    {
        rwljArena arena = { 0 };
        rwlj_arena_init(&arena, RWLJ_ARENA_STATIC);

        usize reserve_size = RWLJ_DEFAULT_ARENA_STATIC_RESERVE_SIZE;
        usize commit_size = RWLJ_DEFAULT_ARENA_STATIC_COMMIT_SIZE;

        rwlj_testing_expect_value(arena.kind, RWLJ_ARENA_STATIC);
        rwlj_testing_expect(arena.buf != NULL);
        rwlj_testing_expect_value(arena.total_used, base);
        rwlj_testing_expect_value(arena.min_reserve, reserve_size);
        rwlj_testing_expect_value(arena.min_commit, commit_size);
        rwlj_testing_expect_value(arena.buf->reserve_size, reserve_size);
        rwlj_testing_expect_value(arena.buf->commit_size, commit_size);
        rwlj_testing_expect_value(arena.buf->used, base);

        rwlj_arena_destroy(&arena);
    }

    TEST("Default growing arena")
    {
        rwljArena arena = { 0 };
        rwlj_arena_init(&arena, RWLJ_ARENA_GROWING);

        usize reserve_size = RWLJ_DEFAULT_ARENA_GROWING_RESERVE_SIZE;
        usize commit_size = RWLJ_DEFAULT_ARENA_GROWING_COMMIT_SIZE;

        rwlj_testing_expect_value(arena.kind, RWLJ_ARENA_GROWING);
        rwlj_testing_expect(arena.buf != NULL);
        rwlj_testing_expect_value(arena.buf->reserve_size, reserve_size);
        rwlj_testing_expect_value(arena.buf->commit_size, commit_size);

        rwlj_arena_destroy(&arena);
    }

    TEST("Static Arena")
    {
        rwljArena arena = { 0 };
        usize reserve_size = rwlj_mb(16);
        usize commit_size = rwlj_mb(2);

        rwlj_arena_init_static(&arena, reserve_size);
        usize used = base;
        usize committed = commit_size;

        // Setup
        {
            rwlj_testing_expect_value(arena.kind, RWLJ_ARENA_STATIC);
            rwlj_testing_expect(arena.buf != NULL);
            rwlj_testing_expect_value(arena.buf->reserve_size, reserve_size);
            rwlj_testing_expect_value(arena.buf->commit_size, commit_size);
            rwlj_testing_expect_value(arena.min_reserve, reserve_size);
            rwlj_testing_expect_value(arena.min_commit, commit_size);
            rwlj_testing_expect_value(arena.buf->committed, committed);
        }

        // 2/16MB - arena_alloc()
        {
            usize n = 8;
            usize total_size = rwlj_mb(2);
            rwlj_assert(total_size % n == 0);
            usize alloc_size = total_size / n;

            for (isize i = 1; i <= n; i += 1) {
                void *alloc = rwlj_arena_alloc(&arena, alloc_size);
                used += alloc_size;

                rwlj_testing_expect(alloc != NULL);
                rwlj_testing_expect_value(arena.buf->used, used);
                rwlj_testing_expect_value(arena.total_used, used);
            }
            committed += commit_size;

            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, used);
            rwlj_testing_expect_value(arena.buf->committed, committed);
        }

        // 4/16MB - arena_alloc()
        usize old_size = 0;
        void *old_alloc = NULL;
        {
            usize alloc_size = rwlj_mb(2);
            void *alloc = rwlj_arena_alloc(&arena, alloc_size);

            committed += commit_size;
            used += alloc_size;

            rwlj_testing_expect(alloc != NULL);
            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, used);
            rwlj_testing_expect_value(arena.buf->committed, committed);

            old_size = alloc_size;
            old_alloc = alloc;
        }

        // 6/16MB - arena_resize()
        {
            usize add = rwlj_mb(2);
            usize new_size = old_size + add;
            void *alloc =
                rwlj_arena_resize(&arena, old_alloc, old_size, new_size);

            committed += commit_size;
            used += add;

            rwlj_testing_expect(alloc != NULL);
            rwlj_testing_expect(alloc == old_alloc);
            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, used);
            rwlj_testing_expect_value(arena.buf->committed, committed);

            old_size = new_size;
            old_alloc = alloc;
        }

        // 16/16MB - arena_resize()
        {
            usize add = rwlj_mb(10) - base;
            usize new_size = old_size + add;
            void *alloc =
                rwlj_arena_resize(&arena, old_alloc, old_size, new_size);

            committed = reserve_size;
            used += add;

            rwlj_testing_expect(alloc != NULL);
            rwlj_testing_expect(alloc == old_alloc);
            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, used);
            rwlj_testing_expect_value(arena.buf->committed, reserve_size);

            old_size = new_size;
            old_alloc = alloc;
        }

        // 16/16MB - failed arena_resize()
        {
            usize add = rwlj_mb(1);
            usize new_size = old_size + add;
            void *alloc =
                rwlj_arena_resize(&arena, old_alloc, old_size, new_size);

            rwlj_testing_expect(alloc == NULL);
            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, used);
            rwlj_testing_expect_value(arena.buf->committed, reserve_size);
        }

        // 16/16MB - failed arena_alloc()
        {
            usize alloc_size = rwlj_mb(2);
            void *alloc = rwlj_arena_alloc(&arena, alloc_size);

            rwlj_testing_expect(alloc == NULL);
            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, used);
            rwlj_testing_expect_value(arena.buf->committed, reserve_size);
        }

        // arena_free_all()
        {
            rwlj_arena_free_all(&arena);

            committed = commit_size;
            used = base;

            rwlj_testing_expect_value(arena.buf->committed, committed);
            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, used);
        }

        // arena_destroy()
        {
            rwlj_arena_destroy(&arena);

            rwlj_testing_expect(arena.buf == NULL);
            rwlj_testing_expect_value(arena.kind, -1);
            rwlj_testing_expect_value(arena.min_commit, 0);
            rwlj_testing_expect_value(arena.min_reserve, 0);
            rwlj_testing_expect_value(arena.total_used, 0);
        }
    }

    TEST("Growing Arena")
    {
        rwljArena arena = { 0 };
        usize reserve_size = rwlj_mb(4);
        usize commit_size = rwlj_mb(2);

        rwlj_arena_init_growing(&arena, reserve_size);
        usize used = base;
        usize total_used = used;
        usize committed = commit_size;

        // Setup
        {
            rwlj_testing_expect_value(arena.kind, RWLJ_ARENA_GROWING);
            rwlj_testing_expect(arena.buf != NULL);
            rwlj_testing_expect_value(arena.buf->reserve_size, reserve_size);
            rwlj_testing_expect_value(arena.buf->commit_size, commit_size);
            rwlj_testing_expect_value(arena.min_reserve, reserve_size);
            rwlj_testing_expect_value(arena.min_commit, commit_size);
            rwlj_testing_expect_value(arena.buf->committed, committed);
        }

        // 2/4MB - arena_alloc()
        {
            usize n = 8;
            usize total_size = rwlj_mb(2);
            rwlj_assert(total_size % n == 0);
            usize alloc_size = total_size / n;

            for (isize i = 1; i <= n; i += 1) {
                void *alloc = rwlj_arena_alloc(&arena, alloc_size);
                used += alloc_size;

                rwlj_testing_expect(alloc != NULL);
                rwlj_testing_expect_value(arena.buf->used, used);
                rwlj_testing_expect_value(arena.total_used, used);
            }
            committed += commit_size;
            total_used = used;

            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, total_used);
            rwlj_testing_expect_value(arena.buf->committed, committed);
        }

        // 4/4MB - arena_alloc()
        {
            usize alloc_size = rwlj_mb(2) - base;
            void *alloc = rwlj_arena_alloc(&arena, alloc_size);

            committed = arena.buf->reserve_size;
            used += alloc_size;
            total_used = used;

            rwlj_testing_expect(alloc != NULL);
            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, used);
            rwlj_testing_expect_value(arena.buf->committed, committed);
        }

        // 2/4MB - arena_alloc() new buffer
        usize old_size = 0;
        void *old_alloc = NULL;
        {
            usize alloc_size = rwlj_mb(2);
            void *alloc = rwlj_arena_alloc(&arena, alloc_size);

            committed = rwlj_align_pow2(alloc_size + base, commit_size);
            used = alloc_size + base;
            total_used += alloc_size + base;

            rwlj_testing_expect(alloc != NULL);
            rwlj_testing_expect(arena.buf->prev != NULL);
            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, total_used);
            rwlj_testing_expect_value(arena.buf->committed, committed);

            old_size = alloc_size;
            old_alloc = alloc;
        }

        // 4/4MB - arena_resize() enlarge
        {
            usize add = rwlj_mb(2) - base;
            usize new_size = old_size + add;
            void *alloc =
                rwlj_arena_resize(&arena, old_alloc, old_size, new_size);

            committed = arena.buf->reserve_size;
            used += add;
            total_used += add;

            rwlj_testing_expect(alloc != NULL);
            rwlj_testing_expect(alloc == old_alloc);
            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, total_used);
            rwlj_testing_expect_value(arena.buf->committed, reserve_size);

            old_size = new_size;
            old_alloc = alloc;
        }

        // 1/4MB - arena_resize() shrink
        {
            usize sub = rwlj_mb(3) - base;
            usize new_size = old_size - sub;
            void *alloc =
                rwlj_arena_resize(&arena, old_alloc, old_size, new_size);

            used -= sub;
            total_used -= sub;

            rwlj_testing_expect(alloc != NULL);
            rwlj_testing_expect(alloc == old_alloc);
            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, total_used);
            rwlj_testing_expect_value(arena.buf->committed, reserve_size);

            old_size = new_size;
            old_alloc = alloc;
        }

        // 6/6MB - arena_resize() new buffer
        {
            usize new_size = rwlj_mb(5);
            void *alloc =
                rwlj_arena_resize(&arena, old_alloc, old_size, new_size);

            used = new_size + base;
            total_used += new_size + base;
            committed = arena.buf->reserve_size;

            rwlj_testing_expect(alloc != NULL);
            rwlj_testing_expect(alloc != old_alloc);
            rwlj_testing_expect(arena.buf->prev != NULL);
            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, total_used);
            rwlj_testing_expect_value(arena.buf->committed, committed);
        }

        // arena_free_all()
        {
            rwlj_arena_free_all(&arena);

            committed = commit_size;
            used = base;

            rwlj_testing_expect(arena.buf->prev == NULL);
            rwlj_testing_expect_value(arena.buf->committed, committed);
            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, used);
        }

        // arena_destroy()
        {
            rwlj_arena_destroy(&arena);

            rwlj_testing_expect(arena.buf == NULL);
            rwlj_testing_expect_value(arena.kind, -1);
            rwlj_testing_expect_value(arena.min_commit, 0);
            rwlj_testing_expect_value(arena.min_reserve, 0);
            rwlj_testing_expect_value(arena.total_used, 0);
        }
    }

    TEST("Buffer Arena")
    {
        usize reserve_size = rwlj_mb(16);
        void *buf = malloc(reserve_size);

        rwljArena arena = { 0 };

        rwlj_arena_init_from_buffer(&arena, buf, reserve_size);
        usize used = base;

        usize commit_size = reserve_size;

        // Setup
        {
            rwlj_testing_expect_value(arena.kind, RWLJ_ARENA_BUFFER);
            rwlj_testing_expect(arena.buf != NULL);
            rwlj_testing_expect_value(arena.buf->reserve_size, reserve_size);
            rwlj_testing_expect_value(arena.buf->commit_size, commit_size);
            rwlj_testing_expect_value(arena.min_reserve, reserve_size);
            rwlj_testing_expect_value(arena.min_commit, commit_size);
            rwlj_testing_expect_value(arena.buf->committed, commit_size);
        }

        // 2/16MB - arena_alloc()
        {
            usize n = 8;
            usize total_size = rwlj_mb(2);
            rwlj_assert(total_size % n == 0);
            usize alloc_size = total_size / n;

            for (isize i = 1; i < n; i += 1) {
                void *alloc = rwlj_arena_alloc(&arena, alloc_size);
                used += alloc_size;

                rwlj_testing_expect(alloc != NULL);
                rwlj_testing_expect_value(arena.buf->used, used);
                rwlj_testing_expect_value(arena.total_used, used);
            }

            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, used);
        }

        // 4/16MB - arena_alloc()
        usize old_size = 0;
        void *old_alloc = NULL;
        {
            usize alloc_size = rwlj_mb(2);
            void *alloc = rwlj_arena_alloc(&arena, alloc_size);

            used += alloc_size;

            rwlj_testing_expect(alloc != NULL);
            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, used);

            old_size = alloc_size;
            old_alloc = alloc;
        }

        // 6/16MB - arena_resize()
        {
            usize add = rwlj_mb(2);
            usize new_size = old_size + add;
            void *alloc =
                rwlj_arena_resize(&arena, old_alloc, old_size, new_size);

            used += add;

            rwlj_testing_expect(alloc != NULL);
            rwlj_testing_expect(alloc == old_alloc);
            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, used);

            old_size = new_size;
            old_alloc = alloc;
        }

        // 16/16MB - arena_resize()
        {
            usize add = rwlj_mb(10) - base;
            usize new_size = old_size + add;
            void *alloc =
                rwlj_arena_resize(&arena, old_alloc, old_size, new_size);

            used += add;

            rwlj_testing_expect(alloc != NULL);
            rwlj_testing_expect(alloc == old_alloc);
            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, used);

            old_size = new_size;
            old_alloc = alloc;
        }

        // 16/16MB - failed arena_resize()
        {
            usize add = rwlj_mb(1);
            usize new_size = old_size + add;
            void *alloc =
                rwlj_arena_resize(&arena, old_alloc, old_size, new_size);

            rwlj_testing_expect(alloc == NULL);
            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, used);
        }

        // 16/16MB - failed arena_alloc()
        {
            usize alloc_size = rwlj_mb(2);
            void *alloc = rwlj_arena_alloc(&arena, alloc_size);

            rwlj_testing_expect(alloc == NULL);
            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, used);
        }

        // arena_free_all()
        {
            rwlj_arena_free_all(&arena);

            used = base;

            rwlj_testing_expect_value(arena.buf->used, used);
            rwlj_testing_expect_value(arena.total_used, used);
        }

        // arena_destroy()
        {
            rwlj_arena_destroy(&arena);

            rwlj_testing_expect(arena.buf != NULL);
            rwlj_testing_expect_value(arena.kind, -1);
            rwlj_testing_expect_value(arena.min_commit, 0);
            rwlj_testing_expect_value(arena.min_reserve, 0);
            rwlj_testing_expect_value(arena.total_used, 0);
        }

        free(buf);
    }
}

void
test_slice(void)
{
    DESCRIBE("rwljSlice tests");

    // Continue refactoring from here
    TEST("Doesn't get value before index 0 (out of bounds)")
    {
        isize buf[] = {
            1, 2, 3, 4, 5, 6, 7, 8,
        };
        rwljSlice_Isize slice = rwlj_slice_from_buf(buf);

        rwlj_testing_expect(!rwlj_slice_get(&slice, -1));
    }

    TEST("Doesn't get value beyond last index (out of bounds)")
    {
        isize buf[] = {
            1, 2, 3, 4, 5, 6, 7, 8,
        };
        rwljSlice_Isize slice = rwlj_slice_from_buf(buf);

        rwlj_testing_expect(!rwlj_slice_get(&slice, slice.len));
    }

    TEST("Gets value at index 0")
    {
        isize buf[] = {
            1, 2, 3, 4, 5, 6, 7, 8,
        };
        rwljSlice_Isize slice = rwlj_slice_from_buf(buf);

        rwlj_testing_expect(rwlj_slice_get(&slice, 0));
    }

    TEST("Gets value at last index")
    {
        isize buf[] = {
            1, 2, 3, 4, 5, 6, 7, 8,
        };
        rwljSlice_Isize slice = rwlj_slice_from_buf(buf);

        rwlj_testing_expect(rwlj_slice_get(&slice, slice.len - 1));
    }

    TEST("Doesn't set value before at index 0 (out of bounds)")
    {
        isize buf[] = {
            1, 2, 3, 4, 5, 6, 7, 8,
        };
        rwljSlice_Isize slice = rwlj_slice_from_buf(buf);

        rwlj_testing_expect(!rwlj_slice_set(&slice, -1, 22));
    }

    TEST("Doesn't set value beyond last index (out of bounds)")
    {
        isize buf[] = {
            1, 2, 3, 4, 5, 6, 7, 8,
        };
        rwljSlice_Isize slice = rwlj_slice_from_buf(buf);

        rwlj_testing_expect(!rwlj_slice_set(&slice, slice.len, 22));
    }

    TEST("Sets value at index 0")
    {
        isize buf[] = {
            1, 2, 3, 4, 5, 6, 7, 8,
        };
        rwljSlice_Isize slice = rwlj_slice_from_buf(buf);

        rwlj_testing_expect(rwlj_slice_set(&slice, 0, 22));
        rwlj_testing_expect_value(rwlj_slice_get(&slice, 0), 22);
    }

    TEST("Sets value at last index")
    {
        isize buf[] = {
            1, 2, 3, 4, 5, 6, 7, 8,
        };
        rwljSlice_Isize slice = rwlj_slice_from_buf(buf);

        rwlj_testing_expect(rwlj_slice_set(&slice, slice.len - 1, 22));
        rwlj_testing_expect_value(rwlj_slice_get(&slice, slice.len - 1), 22);
    }

    TEST("Reverses slice")
    {
        isize buf[] = {
            1, 2, 3, 4, 5, 6, 7, 8,
        };
        isize reversed_buf[] = {
            8, 7, 6, 5, 4, 3, 2, 1,
        };
        rwljSlice_Isize slice = rwlj_slice_from_buf(buf);
        rwljSlice_Isize reversed_slice = rwlj_slice_from_buf(reversed_buf);

        rwlj_slice_reverse(&slice, isize);
        for (isize i = 0; i < slice.len; i += 1) {
            rwlj_testing_expect_value(slice.data[i], reversed_slice.data[i]);
        }
    }

    TEST("Clears slice")
    {
        isize buf[] = {
            1, 2, 3, 4, 5, 6, 7, 8,
        };
        rwljSlice_Isize slice = rwlj_slice_from_buf(buf);

        rwlj_slice_clear(&slice);
        for (isize i = 0; i < slice.len; i += 1) {
            rwlj_testing_expect_value(slice.data[i], 0);
        }
    }

    TEST("Sorts slice")
    {
        // To be implemented
    }
}

void
test_array(void)
{
    DESCRIBE("rwljArray tests");

    TEST("Creates dynamic array")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        rwlj_array_init_dynamic(&array, &arena);

        rwlj_testing_expect(array.data != NULL);
        rwlj_testing_expect_value(array.kind, RWLJ_ARRAY_GROWING);
        rwlj_testing_expect_value(array.capacity, RWLJ_GROW_FORMULA(0));
    }

    TEST("Creates fixed array")
    {
        isize backing_array[8] = { 0 };
        rwljArray_Isize array = { 0 };
        rwlj_array_init_fixed(&array, backing_array);

        rwlj_testing_expect(array.data != NULL);
        rwlj_testing_expect_value(array.kind, RWLJ_ARRAY_FIXED);
        rwlj_testing_expect_value(array.capacity, rwlj_count_of(backing_array));
    }

    TEST("Creates and reserves dynamic array")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        isize array_cap = 32;
        rwlj_array_init_dynamic_reserve(&array, array_cap, &arena);

        rwlj_testing_expect(array.data != NULL);
        rwlj_testing_expect_value(array.kind, RWLJ_ARRAY_GROWING);
        rwlj_testing_expect_value(array.capacity, array_cap);
    }

    TEST("Reserves at least grow_formula(N) elements")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array1 = { 0 };
        rwljArray_Isize array2 = { 0 };
        isize capacity1 = 0;
        isize capacity2 = 7;
        rwlj_array_init_dynamic_reserve(&array1, capacity1, &arena);
        rwlj_array_init_dynamic_reserve(&array2, capacity2, &arena);

        rwlj_testing_expect(array1.data == NULL);
        rwlj_testing_expect_value(array1.kind, RWLJ_ARRAY_GROWING);
        rwlj_testing_expect_value(array1.capacity, capacity1);

        rwlj_testing_expect(array2.data != NULL);
        rwlj_testing_expect_value(array2.kind, RWLJ_ARRAY_GROWING);
        rwlj_testing_expect_value(array2.capacity, capacity2);
    }

    TEST("Appends and allocates memory for 0-length null array")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        isize capacity = 0;
        rwlj_array_init_dynamic_reserve(&array, capacity, &arena);

        rwlj_testing_expect(array.data == NULL);
        rwlj_testing_expect_value(array.kind, RWLJ_ARRAY_GROWING);
        rwlj_testing_expect_value(array.capacity, capacity);

        rwlj_array_append(&array, 1);

        rwlj_testing_expect(array.data != NULL);
        rwlj_testing_expect_value(array.capacity, RWLJ_GROW_FORMULA(capacity));
    }

    TEST("Grows dynamic array")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        isize capacity = 0;
        rwlj_array_init_dynamic_reserve(&array, capacity, &arena);

        rwlj_testing_expect(rwlj_array_grow(&array));

        isize array_new_len = RWLJ_GROW_FORMULA(capacity);
        rwlj_testing_expect_value(array.capacity, array_new_len);
    }

    TEST("Doesn't resize dynamic array past arena's total size")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        rwlj_array_init_dynamic(&array, &arena);

        isize max_capacity =
            (arena.buf->reserve_size - RWLJ_MEMORY_BUFFER_HEADER) /
            array.item_size;

        rwlj_assert(arena.min_reserve % array.item_size == 0);
        rwlj_testing_expect(rwlj_array_resize(&array, max_capacity + 1));
        rwlj_testing_expect_value(array.capacity, max_capacity);
        rwlj_testing_expect_value(
            cast(isize) arena.buf->reserve_size,
            max_capacity * cast(isize) array.item_size +
                RWLJ_MEMORY_BUFFER_HEADER
        );
    }

    TEST(
        "Doesn't resize dynamic array past arena's total size after previous "
        "allocations"
    )
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        u8 *allocation = rwlj_arena_alloc(&arena, 128);
        allocation = rwlj_arena_alloc(&arena, 128);
        rwlj_unused(allocation);

        usize allocated = arena.buf->used;

        rwljArray_Isize array = { 0 };
        rwlj_array_init_dynamic(&array, &arena);

        isize max_capacity = arena.buf->reserve_size / array.item_size;
        rwlj_testing_expect(rwlj_array_resize(&array, max_capacity));
        rwlj_testing_expect_value(
            array.capacity,
            cast(isize)((arena.buf->reserve_size - allocated) / array.item_size)
        );
    }

    TEST("Shrinks dynamic array")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        isize array_cap = 32;
        rwlj_array_init_dynamic_reserve(&array, array_cap, &arena);

        rwlj_testing_expect_value(array.capacity, array_cap);

        isize array_new_size = RWLJ_GROW_FORMULA(0);
        rwlj_testing_expect(rwlj_array_resize(&array, array_new_size));
        rwlj_testing_expect_value(array.capacity, array_new_size);
    }

    TEST("Appends to dynamic array")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        rwlj_array_init_dynamic(&array, &arena);

        for (isize i = 0; i < array.capacity; i += 1) {
            rwlj_testing_expect(rwlj_array_append(&array, i));
        }
        rwlj_testing_expect_value(array.len, array.capacity);

        isize expected_values[] = { 0, 1, 2, 3, 4, 5, 6, 7 };
        for (isize i = 0; i < array.len; i += 1) {
            rwlj_testing_expect_value(array.data[i], expected_values[i]);
        }
    }

    TEST("Appends to dynamic array and grows")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        rwlj_array_init_dynamic(&array, &arena);

        isize old_capacity = array.capacity;
        isize new_capacity = RWLJ_GROW_FORMULA(array.capacity);
        for (isize i = 0, n = array.capacity; i < n + 1; i += 1) {
            rwlj_testing_expect(rwlj_array_append(&array, i));
        }
        rwlj_testing_expect_value(array.len, old_capacity + 1);
        rwlj_testing_expect_value(array.capacity, new_capacity);

        isize expected_values[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };
        for (isize i = 0; i < array.len; i += 1) {
            rwlj_testing_expect_value(array.data[i], expected_values[i]);
        }
    }

    TEST(
        "Arbitrarily appends to dynamic array and grows up to arena's total "
        "size"
    )
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        rwlj_array_init_dynamic(&array, &arena);

        isize new_capacity = cast(isize)(
            (arena.buf->reserve_size - RWLJ_MEMORY_BUFFER_HEADER) /
            array.item_size
        );
        isize arbitrary_limit = new_capacity * new_capacity;
        for (isize i = 0; i < arbitrary_limit; i += 1) {
            if (i < new_capacity) {
                rwlj_testing_expect(rwlj_array_append(&array, i));
            } else {
                rwlj_testing_expect(!rwlj_array_append(&array, i));
            }
        }
        rwlj_testing_expect_value(array.len, new_capacity);
        rwlj_testing_expect_value(array.capacity, new_capacity);
        rwlj_testing_expect_value(arena.buf->used, arena.buf->reserve_size);
    }

    TEST("Preppends to dynamic array")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        rwlj_array_init_dynamic(&array, &arena);

        for (isize i = 0; i < array.capacity; i += 1) {
            rwlj_testing_expect(rwlj_array_insert(&array, 0, i));
        }
        rwlj_testing_expect_value(array.len, array.capacity);

        isize expected_values[] = { 7, 6, 5, 4, 3, 2, 1, 0 };
        for (isize i = 0; i < array.len; i += 1) {
            rwlj_testing_expect_value(array.data[i], expected_values[i]);
        }
    }

    TEST("Preppends to dynamic array and grows")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        rwlj_array_init_dynamic(&array, &arena);

        isize old_capacity = array.capacity;
        isize new_capacity = RWLJ_GROW_FORMULA(array.capacity);
        for (isize i = 0, n = array.capacity; i < n + 1; i += 1) {
            rwlj_testing_expect(rwlj_array_insert(&array, 0, i));
        }
        rwlj_testing_expect_value(array.len, old_capacity + 1);
        rwlj_testing_expect_value(array.capacity, new_capacity);

        isize expected_values[] = { 8, 7, 6, 5, 4, 3, 2, 1, 0 };
        for (isize i = 0; i < array.len; i += 1) {
            rwlj_testing_expect_value(array.data[i], expected_values[i]);
        }
    }

    TEST(
        "Arbitrarily preppends to dynamic array and grows up to arena's total "
        "size"
    )
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        rwlj_array_init_dynamic(&array, &arena);

        isize new_capacity = cast(isize)(
            (arena.buf->reserve_size - RWLJ_MEMORY_BUFFER_HEADER) /
            array.item_size
        );
        isize arbitrary_limit = new_capacity * new_capacity;
        for (isize i = 0; i < arbitrary_limit; i += 1) {
            if (i < new_capacity) {
                rwlj_testing_expect(rwlj_array_insert(&array, 0, i));
            } else {
                rwlj_testing_expect(!rwlj_array_insert(&array, 0, i));
            }
        }
        rwlj_testing_expect_value(array.len, new_capacity);
        rwlj_testing_expect_value(array.capacity, new_capacity);
        rwlj_testing_expect_value(arena.buf->used, arena.buf->reserve_size);
    }

    TEST("Inserts into dynamic array")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        rwlj_array_init_dynamic(&array, &arena);

        for (isize i = 0; i < array.capacity; i += 1) {
            rwlj_testing_expect(rwlj_array_insert(&array, array.len / 2, i));
        }
        rwlj_testing_expect_value(array.len, array.capacity);

        isize expected_values[] = { 1, 3, 5, 7, 6, 4, 2, 0 };
        for (isize i = 0; i < array.len; i += 1) {
            rwlj_testing_expect_value(array.data[i], expected_values[i]);
        }
    }

    TEST("Inserts into dynamic array and grows")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        rwlj_array_init_dynamic(&array, &arena);

        isize old_capacity = array.capacity;
        isize new_capacity = RWLJ_GROW_FORMULA(array.capacity);
        for (isize i = 0, n = array.capacity; i < n + 1; i += 1) {
            rwlj_testing_expect(rwlj_array_insert(&array, array.len / 2, i));
        }
        rwlj_testing_expect_value(array.len, old_capacity + 1);
        rwlj_testing_expect_value(array.capacity, new_capacity);

        isize expected_values[] = { 1, 3, 5, 7, 8, 6, 4, 2, 0 };
        for (isize i = 0; i < array.len; i += 1) {
            rwlj_testing_expect_value(array.data[i], expected_values[i]);
        }
    }

    TEST(
        "Arbitrarily inserts into dynamic array and grows up to arena's total "
        "size"
    )
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        rwlj_array_init_dynamic(&array, &arena);

        isize new_capacity = cast(isize)(
            (arena.buf->reserve_size - RWLJ_MEMORY_BUFFER_HEADER) /
            array.item_size
        );
        isize arbitrary_limit = new_capacity * new_capacity;
        for (isize i = 0; i < arbitrary_limit; i += 1) {
            if (i < new_capacity) {
                rwlj_testing_expect(rwlj_array_insert(&array, 0, i));
            } else {
                rwlj_testing_expect(!rwlj_array_insert(&array, 0, i));
            }
        }
        rwlj_testing_expect_value(array.len, new_capacity);
        rwlj_testing_expect_value(array.capacity, new_capacity);
        rwlj_testing_expect_value(arena.buf->used, arena.buf->reserve_size);
    }

    TEST("Dynamic array works as a stack")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        rwlj_array_init_dynamic(&array, &arena);

        for (isize i = 0, n = array.capacity; i < n; i += 1) {
            rwlj_testing_expect(rwlj_array_append(&array, i + 1));
        }

        isize expected_values[] = { 8, 7, 6, 5, 4, 3, 2, 1 };
        for (isize i = 0, n = array.len; i < n; i += 1) {
            rwlj_testing_expect_value(
                rwlj_array_pop(&array), expected_values[i]
            );
        }
        rwlj_testing_expect_value(array.len, 0);
        rwlj_testing_expect(!rwlj_array_pop(&array));
    }

    TEST("Removes elements in an unordered fashion")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        rwlj_array_init_dynamic(&array, &arena);

        for (isize i = 0, n = array.capacity; i < n; i += 1) {
            rwlj_testing_expect(rwlj_array_append(&array, i + 1));
        }

        for (isize i = 0, n = array.len; i < n; i += 2) {
            rwlj_array_remove_unordered(&array, i);
        }

        isize expected_values[] = { 8, 2, 7, 4, 6 };
        for (isize i = 0; i < array.len; i += 1) {
            rwlj_testing_expect_value(array.data[i], expected_values[i]);
        }
        rwlj_testing_expect_value(array.len, 5);
    }

    TEST("Removes elements in an ordered fashion")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljArray_Isize array = { 0 };
        rwlj_array_init_dynamic(&array, &arena);

        for (isize i = 0, n = array.capacity; i < n; i += 1) {
            rwlj_testing_expect(rwlj_array_append(&array, i + 1));
        }

        for (isize i = 0, n = array.len; i < n; i += 2) {
            rwlj_array_remove_ordered(&array, i);
        }

        isize expected_values[] = { 2, 3, 5, 6, 8 };
        for (isize i = 0; i < array.len; i += 1) {
            rwlj_testing_expect_value(array.data[i], expected_values[i]);
        }
        rwlj_testing_expect_value(array.len, 5);
    }
}

void
test_formatting(void)
{
    DESCRIBE("Formatting tests");

    TEST("Prints text")
    {
        u8 buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

        rwljString s = rwlj_string_from_fmt(&buf_slice, "Hello, World!");
        rwljString expected = STRING("Hello, World!");
        rwlj_testing_expect_value(s, expected);
    }

    TEST("Prints nothing")
    {
        u8 buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

        rwljString s = rwlj_string_from_fmt(&buf_slice, "");
        rwljString expected = STRING("");
        rwlj_testing_expect_value(s, expected);
    }

#define TEST_STRING                                                            \
    "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa" \
    "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    TEST("Prints the whole buffer")
    {

        u8 buf[rwlj_kb(1) / 8] = { 0 };
        rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

        for (isize i = 0; i < buf_slice.len; i += 1) {
            buf_slice.data[i] = 'a';
        }

        rwljString s = rwlj_string_from_fmt(&buf_slice, TEST_STRING);
        rwljString expected = STRING(TEST_STRING);
        rwlj_testing_expect_value(s, expected);
    }

    TEST("Prints and doesn't go beyong buffer")
    {
#define BUF_LEN (rwlj_kb(1) / 16)

        u8 buf[BUF_LEN] = { 0 };
        rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

        for (isize i = 0; i < buf_slice.len; i += 1) {
            buf_slice.data[i] = 'a';
        }

        rwljString s = rwlj_string_from_fmt(&buf_slice, TEST_STRING);
        rwljString expected = { TEST_STRING, BUF_LEN };
        rwlj_testing_expect_value(s, expected);
#undef BUF_LEN
    }
#undef TEST_STRING

    TEST("Formats signed integer")
    {
        u8 buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

        {
            isize value = RWLJ_I64_MIN;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%ld|", value);
            rwljString expected = STRING("|-9223372036854775808|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            isize value = RWLJ_I64_MAX;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%ld|", value);
            rwljString expected = STRING("|9223372036854775807|");
            rwlj_testing_expect_value(s, expected);
        }
    }

    TEST("Formats unsigned integer")
    {
        u8 buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

        {
            usize value = RWLJ_U64_MIN;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%lu|", value);
            rwljString expected = STRING("|0|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            usize value = RWLJ_U64_MAX;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%lu|", value);
            rwljString expected = STRING("|18446744073709551615|");
            rwlj_testing_expect_value(s, expected);
        }
    }

    TEST("Formats base 2")
    {
        u8 buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

        {
            usize value = 938059837001llu;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%lb|", value);
            rwljString expected =
                STRING("|1101101001101000101110010010111001001001|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            usize value = 938059837001llu;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%#lb|", value);
            rwljString expected =
                STRING("|0b1101101001101000101110010010111001001001|");
            rwlj_testing_expect_value(s, expected);
        }
    }
    TEST("Formats base 8")
    {
        u8 buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

        {
            usize value = 938059837001llu;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%lo|", value);
            rwljString expected = STRING("|15515056227111|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            usize value = 938059837001llu;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%#lo|", value);
            rwljString expected = STRING("|0o15515056227111|");
            rwlj_testing_expect_value(s, expected);
        }
    }
    TEST("Formats base 16")
    {
        u8 buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

        {
            usize value = 938059837001llu;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%lx|", value);
            rwljString expected = STRING("|da68b92e49|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            usize value = 938059837001llu;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%#lx|", value);
            rwljString expected = STRING("|0xda68b92e49|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            usize value = 938059837001llu;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%#lX|", value);
            rwljString expected = STRING("|0XDA68B92E49|");
            rwlj_testing_expect_value(s, expected);
        }
    }

    TEST("Prints pointer")
    {
        u8 buf1[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 buf1_slice = rwlj_slice_from_buf(buf1);

#ifdef RWLJ_OS_LINUX
        u8 buf2[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 buf2_slice = rwlj_slice_from_buf(buf2);

        {
            void *addr = buf1;
            rwljString s = rwlj_string_from_fmt(&buf1_slice, "|%p|", addr);
            rwljString expected = {
                cast(char *) buf2_slice.data,
                snprintf(
                    cast(char *) buf2_slice.data, buf2_slice.len, "|%p|", addr
                )
            };
            rwlj_testing_expect_value(s, expected);
        }
#endif

        {
            void *addr = NULL;
            rwljString s = rwlj_string_from_fmt(&buf1_slice, "|%p|", addr);
            rwljString expected = STRING("|<nil>|");
            rwlj_testing_expect_value(s, expected);
        }
    }

    TEST("Prints boolean")
    {
        u8 buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

        {
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%t|", true);
            rwljString expected = STRING("|true|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%t|", false);
            rwljString expected = STRING("|false|");
            rwlj_testing_expect_value(s, expected);
        }
    }

    TEST("Formats cstring")
    {
        {
            u8 buf[rwlj_kb(1)] = { 0 };
            rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

#define TEST_STRING ""
            {
                rwljString s =
                    rwlj_string_from_fmt(&buf_slice, "|%s|", TEST_STRING);
                rwljString expected = STRING("||");
                rwlj_testing_expect_value_string(s, expected);
            }
#undef TEST_STRING
#define TEST_STRING "Hello, World!"
            {
                rwljString s =
                    rwlj_string_from_fmt(&buf_slice, "|%s|", TEST_STRING);
                rwljString expected = STRING("|Hello, World!|");
                rwlj_testing_expect_value_string(s, expected);
            }
#undef TEST_STRING
        }
    }

    TEST("Prints sign")
    {
        u8 buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

        {
            isize value = 22;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%+ld|", value);
            rwljString expected = STRING("|+22|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            isize value = -22;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%+ld|", value);
            rwljString expected = STRING("|-22|");
            rwlj_testing_expect_value(s, expected);
        }
    }

    TEST("Prints leading blank")
    {
        u8 buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

        {
            isize value = 22;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|% ld|", value);
            rwljString expected = STRING("| 22|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            isize value = -22;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|% ld|", value);
            rwljString expected = STRING("|-22|");
            rwlj_testing_expect_value(s, expected);
        }
    }

    TEST("Ignore certain combinations of flags")
    {
        u8 buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

        {
            isize value = 22;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|% +ld|", value);
            rwljString expected = STRING("|+22|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            isize value = -22;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|% +ld|", value);
            rwljString expected = STRING("|-22|");
            rwlj_testing_expect_value(s, expected);
        }
    }

    TEST("Pads with blanks")
    {
        u8 buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

        {
            isize value = 22;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%5ld|", value);
            rwljString expected = STRING("|   22|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            isize value = -22;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%5ld|", value);
            rwljString expected = STRING("|  -22|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            isize value = 0;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%5ld|", value);
            rwljString expected = STRING("|    0|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            isize value = 12345;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%5ld|", value);
            rwljString expected = STRING("|12345|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            isize value = 1234567;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%5ld|", value);
            rwljString expected = STRING("|1234567|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            f64 value = 2.5;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%5g|", value);
            rwljString expected = STRING("|  2.5|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            f64 value = -2.5;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%5g|", value);
            rwljString expected = STRING("| -2.5|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            void *value = NULL;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%10p|", value);
            rwljString expected = STRING("|     <nil>|");
            rwlj_testing_expect_value(s, expected);
        }
    }

    TEST("Pads with 0s")
    {
        u8 buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

        {
            isize value = 22;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%05ld|", value);
            rwljString expected = STRING("|00022|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            isize value = -22;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%05ld|", value);
            rwljString expected = STRING("|-0022|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            isize value = 0;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%05ld|", value);
            rwljString expected = STRING("|00000|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            isize value = 12345;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%05ld|", value);
            rwljString expected = STRING("|12345|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            isize value = 1234567;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%05ld|", value);
            rwljString expected = STRING("|1234567|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            f64 value = 2.5;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%05g|", value);
            rwljString expected = STRING("|002.5|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            f64 value = -2.5;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%05g|", value);
            rwljString expected = STRING("|-02.5|");
            rwlj_testing_expect_value(s, expected);
        }
    }

    TEST("Left justifies")
    {
        u8 buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

        {
            isize value = 22;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%-5ld|", value);
            rwljString expected = STRING("|22   |");
            rwlj_testing_expect_value(s, expected);
        }
        {
            isize value = -22;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%-5ld|", value);
            rwljString expected = STRING("|-22  |");
            rwlj_testing_expect_value(s, expected);
        }
        {
            isize value = 0;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%-5ld|", value);
            rwljString expected = STRING("|0    |");
            rwlj_testing_expect_value(s, expected);
        }
        {
            isize value = 12345;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%-5ld|", value);
            rwljString expected = STRING("|12345|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            isize value = 1234567;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%-5ld|", value);
            rwljString expected = STRING("|1234567|");
            rwlj_testing_expect_value(s, expected);
        }
        {
            f64 value = 2.5;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%-5g|", value);
            rwljString expected = STRING("|2.5  |");
            rwlj_testing_expect_value(s, expected);
        }
        {
            f64 value = -2.5;
            rwljString s = rwlj_string_from_fmt(&buf_slice, "|%-5g|", value);
            rwljString expected = STRING("|-2.5 |");
            rwlj_testing_expect_value(s, expected);
        }
    }

    TEST("Left justify overrides zero pads")
    {
        u8 buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 buf_slice = rwlj_slice_from_buf(buf);

        isize value = 22;
        rwljString s = rwlj_string_from_fmt(&buf_slice, "|%-05ld|", value);
        rwljString expected = STRING("|22   |");
        rwlj_testing_expect_value(s, expected);
    }

    typedef struct rwljF64_Test {
        char *fmt;
        f64 value;
    } rwljF64_Test;

    // Table 3: Stress Inputs for Converting 53-bit Binary to Decimal, <
    // 1/2 ULP
    // Table 4: Stress Inputs for Converting 53-bit Binary to Decimal, >
    // 1/2 ULP
#define F64_TEST_TABLE(fmt)                                                    \
    { "%.0" #fmt, ldexp(8511030020275656.0, -342) },                           \
        { "%.1" #fmt, ldexp(5201988407066741.0, -824) },                       \
        { "%.2" #fmt, ldexp(6406892948269899.0, +237) },                       \
        { "%.3" #fmt, ldexp(8431154198732492.0, +72) },                        \
        { "%.4" #fmt, ldexp(6475049196144587.0, +99) },                        \
        { "%.5" #fmt, ldexp(8274307542972842.0, +726) },                       \
        { "%.6" #fmt, ldexp(5381065484265332.0, -456) },                       \
        { "%.7" #fmt, ldexp(6761728585499734.0, -1057) },                      \
        { "%.8" #fmt, ldexp(7976538478610756.0, +376) },                       \
        { "%.9" #fmt, ldexp(5982403858958067.0, +377) },                       \
        { "%.10" #fmt, ldexp(5536995190630837.0, +93) },                       \
        { "%.11" #fmt, ldexp(7225450889282194.0, +710) },                      \
        { "%.12" #fmt, ldexp(7225450889282194.0, +709) },                      \
        { "%.13" #fmt, ldexp(8703372741147379.0, +117) },                      \
        { "%.14" #fmt, ldexp(8944262675275217.0, -1001) },                     \
        { "%.15" #fmt, ldexp(7459803696087692.0, -707) },                      \
        { "%.16" #fmt, ldexp(6080469016670379.0, -381) },                      \
        { "%.17" #fmt, ldexp(8385515147034757.0, +721) },                      \
        { "%.18" #fmt, ldexp(7514216811389786.0, -828) },                      \
        { "%.19" #fmt, ldexp(8397297803260511.0, -345) },                      \
        { "%.20" #fmt, ldexp(6733459239310543.0, +202) },                      \
        { "%.21" #fmt, ldexp(8091450587292794.0, -473) },                      \
        { "%.0" #fmt, ldexp(6567258882077402.0, +952) },                       \
        { "%.1" #fmt, ldexp(6712731423444934.0, +535) },                       \
        { "%.2" #fmt, ldexp(6712731423444934.0, +534) },                       \
        { "%.3" #fmt, ldexp(5298405411573037.0, -957) },                       \
        { "%.4" #fmt, ldexp(5137311167659507.0, -144) },                       \
        { "%.5" #fmt, ldexp(6722280709661868.0, +363) },                       \
        { "%.6" #fmt, ldexp(5344436398034927.0, -169) },                       \
        { "%.7" #fmt, ldexp(8369123604277281.0, -853) },                       \
        { "%.8" #fmt, ldexp(8995822108487663.0, -780) },                       \
        { "%.9" #fmt, ldexp(8942832835564782.0, -383) },                       \
        { "%.10" #fmt, ldexp(8942832835564782.0, -384) },                      \
        { "%.11" #fmt, ldexp(8942832835564782.0, -385) },                      \
        { "%.12" #fmt, ldexp(6965949469487146.0, -249) },                      \
        { "%.13" #fmt, ldexp(6965949469487146.0, -250) },                      \
        { "%.14" #fmt, ldexp(6965949469487146.0, -251) },                      \
        { "%.15" #fmt, ldexp(7487252720986826.0, +548) },                      \
        { "%.16" #fmt, ldexp(5592117679628511.0, +164) },                      \
        { "%.17" #fmt, ldexp(8887055249355788.0, +665) },                      \
        { "%.18" #fmt, ldexp(6994187472632449.0, +690) },                      \
        { "%.19" #fmt, ldexp(8797576579012143.0, +588) },                      \
        { "%.20" #fmt, ldexp(7363326733505337.0, +272) },                      \
        { "%.21" #fmt, ldexp(8549497411294502.0, -448) },

    TEST("Formats floats with f")
    {
        rwljF64_Test tests[] = { F64_TEST_TABLE(f) };

        u8 ftoa_buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 ftoa_slice = rwlj_slice_from_buf(ftoa_buf);

        u8 printf_buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 printf_slice = rwlj_slice_from_buf(printf_buf);

        for (isize i = 0; i < rwlj_count_of(tests); i += 1) {
            rwljF64_Test test = tests[i];

            stbsp_snprintf(
                cast(char *) printf_slice.data,
                cast(i32) printf_slice.len,
                test.fmt,
                test.value
            );
            rwljString printf_string = rwlj_string(
                &printf_slice,
                0,
                cast(isize) strlen(cast(char *) printf_slice.data)
            );

            rwljString rwlj_string =
                rwlj_string_from_fmt(&ftoa_slice, test.fmt, test.value);

            if (!rwlj_string_are_equal(rwlj_string, printf_string)) {
                rwlj_printfln(
                    "%ld - expected { %S, %ld }, got { %S, %ld }",
                    i,
                    printf_string,
                    printf_string.len,
                    rwlj_string,
                    rwlj_string.len
                );
                success = false;
            }
        }
    }

    TEST("Formats floats with e")
    {
        rwljF64_Test tests[] = { F64_TEST_TABLE(e) };

        u8 ftoa_buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 ftoa_slice = rwlj_slice_from_buf(ftoa_buf);

        u8 printf_buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 printf_slice = rwlj_slice_from_buf(printf_buf);

        for (isize i = 0; i < rwlj_count_of(tests); i += 1) {
            rwljF64_Test test = tests[i];

            stbsp_snprintf(
                cast(char *) printf_slice.data,
                cast(i32) printf_slice.len,
                test.fmt,
                test.value
            );
            rwljString printf_string = rwlj_string(
                &printf_slice,
                0,
                cast(isize) strlen(cast(char *) printf_slice.data)
            );

            rwljString rwlj_string =
                rwlj_string_from_fmt(&ftoa_slice, test.fmt, test.value);

            if (!rwlj_string_are_equal(rwlj_string, printf_string)) {
                rwlj_printfln(
                    "%ld - expected { %S, %ld }, got { %S, %ld }",
                    i,
                    printf_string,
                    printf_string.len,
                    rwlj_string,
                    rwlj_string.len
                );
                success = false;
            }
        }
    }

    TEST("Formats floats with g")
    {
        rwljF64_Test tests[] = { F64_TEST_TABLE(g) };

        u8 ftoa_buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 ftoa_slice = rwlj_slice_from_buf(ftoa_buf);

        u8 printf_buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 printf_slice = rwlj_slice_from_buf(printf_buf);

        for (isize i = 0; i < rwlj_count_of(tests); i += 1) {
            rwljF64_Test test = tests[i];

            stbsp_snprintf(
                cast(char *) printf_slice.data,
                cast(i32) printf_slice.len,
                test.fmt,
                test.value
            );
            rwljString printf_string = rwlj_string(
                &printf_slice,
                0,
                cast(isize) strlen(cast(char *) printf_slice.data)
            );

            rwljString rwlj_string =
                rwlj_string_from_fmt(&ftoa_slice, test.fmt, test.value);

            if (!rwlj_string_are_equal(rwlj_string, printf_string)) {
                rwlj_printfln(
                    "%ld - expected { %S, %ld }, got { %S, %ld }",
                    i,
                    printf_string,
                    printf_string.len,
                    rwlj_string,
                    rwlj_string.len
                );
                success = false;
            }
        }
    }

    TEST("Formats floats with a")
    {
        rwljF64_Test tests[] = { F64_TEST_TABLE(a) };

        u8 ftoa_buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 ftoa_slice = rwlj_slice_from_buf(ftoa_buf);

        u8 printf_buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 printf_slice = rwlj_slice_from_buf(printf_buf);

        for (isize i = 0; i < rwlj_count_of(tests); i += 1) {
            rwljF64_Test test = tests[i];

            stbsp_snprintf(
                cast(char *) printf_slice.data,
                cast(i32) printf_slice.len,
                test.fmt,
                test.value
            );
            rwljString printf_string = rwlj_string(
                &printf_slice,
                0,
                cast(isize) strlen(cast(char *) printf_slice.data)
            );

            rwljString rwlj_string =
                rwlj_string_from_fmt(&ftoa_slice, test.fmt, test.value);

            if (!rwlj_string_are_equal(rwlj_string, printf_string)) {
                rwlj_printfln(
                    "%ld - expected { %S, %ld }, got { %S, %ld }",
                    i,
                    printf_string,
                    printf_string.len,
                    rwlj_string,
                    rwlj_string.len
                );
                success = false;
            }
        }
    }
#undef F64_TEST_TABLE

    TEST("Formats floats")
    {
        typedef struct rwljF64_Single_Test {
            f64 value;
            i64 prec;
            char fmt;
            char *printf_fmt;
        } rwljF64_Single_Test;

        typedef struct rwljF64_Double_Test {
            f64 value[2];
            i64 prec;
            char fmt;
            char *printf_fmt;
        } rwljF64_Double_Test;

        rwljF64_Single_Test tests_single[] = {
            { -3.0, -1, 'f', "%f" },
            { -8.88888888, 10, 'f', "%.10f" },
            { -880.88888888, 10, 'f', "%.10f" },
            { 4.1, 1, 'f', "%.1f" },
            { 0.1, 0, 'f', "%.0f" },
            { 1e-4, 2, 'f', "%.2f" },
            { -5.2, 2, 'f', "%.2f" },
            { 0., 1, 'f', "%.1f" },
            { -0., -1, 'f', "%f" },
            { 9.09834e-07, -1, 'f', "%f" },
            { 38685626227668133590597632.0, 1, 'f', "%.1f" }, // 10
            { 5e-7, 24, 'f', "%.24f" },
            { 1e-8, 10, 'f', "%.10f" },
            { 100056789.0, 1, 'f', "%.1f" },
            { 1.23, 2, 'f', "%.2f" },
            { -3.0, -1, 'e', "%e" },
            { 4.1, 1, 'E', "%.1E" },
            { -5.2, 2, 'e', "%.2e" },
            { 3.14159265, -1, 'g', "%g" },
            { 4.1, 1, 'G', "%.1G" },
            { 3e-300, -1, 'g', "%g" },
            { 1.2, 0, 'g', "%.0g" },
        };

        rwljF64_Double_Test tests_double[] = {
            { { 0.3, -3.0 }, -1, 'g', "%g %g" },
            { { 3.704, 3.706 }, 3, 'g', "%.3g %.3g" },
        };

        u8 ftoa_buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 ftoa_slice = rwlj_slice_from_buf(ftoa_buf);

        u8 printf_buf[rwlj_kb(1)] = { 0 };
        rwljSlice_U8 printf_slice = rwlj_slice_from_buf(printf_buf);

        for (isize i = 0; i < rwlj_count_of(tests_single); i += 1) {
            rwljF64_Single_Test test = tests_single[i];

            stbsp_snprintf(
                cast(char *) printf_slice.data,
                cast(i32) printf_slice.len,
                test.printf_fmt,
                test.value
            );
            rwljString printf_string = rwlj_string(
                &printf_slice,
                0,
                cast(isize) strlen(cast(char *) printf_slice.data)
            );

            rwljString rwlj_string =
                rwlj_string_from_fmt(&ftoa_slice, test.printf_fmt, test.value);

            if (!rwlj_string_are_equal(rwlj_string, printf_string)) {
                rwlj_printfln(
                    "%ld - expected { %S, %ld }, got { %S, %ld }",
                    i,
                    printf_string,
                    printf_string.len,
                    rwlj_string,
                    rwlj_string.len
                );
                success = false;
            }
        }

        for (isize i = 0; i < rwlj_count_of(tests_double); i += 1) {
            rwljF64_Double_Test test = tests_double[i];

            stbsp_snprintf(
                cast(char *) printf_slice.data,
                cast(usize) printf_slice.len,
                test.printf_fmt,
                test.value[0],
                test.value[1]
            );
            rwljString printf_string = rwlj_string(
                &printf_slice,
                0,
                cast(isize) strlen(cast(char *) printf_slice.data)
            );

            rwljString ftoa_string = rwlj_string_from_fmt(
                &ftoa_slice, test.printf_fmt, test.value[0], test.value[1]
            );

            if (!rwlj_string_are_equal(ftoa_string, printf_string)) {
                rwlj_printfln(
                    "%ld - expected { %S, %ld }, got { %S, %ld }",
                    i,
                    printf_string,
                    printf_string.len,
                    ftoa_string,
                    ftoa_string.len
                );
                success = false;
            }
        }
    }
}

void
test_string_builder(void)
{
    DESCRIBE("rwljString_Builder tests");

    TEST("Creates string builder")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        isize capacity = 256;
        rwljString_Builder sb = { 0 };
        rwlj_string_builder_init(&sb, capacity, &arena);

        rwlj_testing_expect(sb.buf != NULL);
        rwlj_testing_expect_value(sb.len, 0);
        rwlj_testing_expect_value(sb.capacity, capacity);
    }

    TEST("Writes i64")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljString_Builder sb = { 0 };
        rwlj_string_builder_init(&sb, 256, &arena);

        rwljString s = rwlj_string_builder_write_i64(&sb, -123456);
        rwljString expected = STRING("-123456");

        rwlj_testing_expect_value(s.len, expected.len);
        rwlj_testing_expect_value_string(s, expected);
    }

    TEST("Writes u64")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljString_Builder sb = { 0 };
        rwlj_string_builder_init(&sb, 256, &arena);

        rwljString s = rwlj_string_builder_write_u64(&sb, 123456, 'u');
        rwljString expected = STRING("123456");

        rwlj_testing_expect_value(s.len, expected.len);
        rwlj_testing_expect_value_string(s, expected);
    }

    TEST("Writes f64")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljString_Builder sb = { 0 };
        rwlj_string_builder_init(&sb, 256, &arena);

        rwljString expected = STRING("3.14159");
        rwljString s =
            rwlj_string_builder_write_f64(&sb, 3.14159, 'f', expected.len - 2);

        rwlj_testing_expect_value(s.len, expected.len);
        rwlj_testing_expect_value_string(s, expected);
    }

    TEST("Writes string")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljString_Builder sb = { 0 };
        rwlj_string_builder_init(&sb, 256, &arena);

        rwljString expected = STRING("Hello, World!\n");
        rwljString s = rwlj_string_builder_write_string(&sb, expected);

        rwlj_testing_expect_value(s.len, expected.len);
        rwlj_testing_expect_value_string(s, expected);
    }

    TEST("Doesnt' write past buffer")
    {
#define TEST_STRING                                                            \
    "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"       \
    "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"       \
    "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"       \
    "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljString longer_s = STRING(TEST_STRING TEST_STRING);
        rwljString expected = STRING(TEST_STRING);

        rwljString_Builder sb = { 0 };
        rwlj_string_builder_init(&sb, expected.len, &arena);

        rwljString s = rwlj_string_builder_write_string(&sb, longer_s);

        rwlj_testing_expect_value(s.len, expected.len);
        rwlj_testing_expect_value_string(s, expected);
    }
#undef TEST_STRING

    TEST("Writes multiple strings")
    {
        u8 buf[rwlj_kb(1)] = { 0 };

        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljString_Builder sb = { 0 };
        rwlj_string_builder_init(&sb, 300, &arena);

        rwljString expected1 = STRING("string 1.");
        rwljString expected2 = STRING("string 2..");
        rwljString expected3 = STRING("string 3...");

        rwljString expected_arr[3] = { expected1, expected2, expected3 };
        rwljSlice_String expected_slice = rwlj_slice_from_buf(expected_arr);

        rwljString arr[30] = { 0 };
        rwljSlice_String slice = rwlj_slice_from_buf(arr);

        for (isize i = 0; i < slice.len; i += 1) {
            rwlj_slice_set(
                &slice,
                i,
                rwlj_string_builder_write_string(
                    &sb, expected_slice.data[i % 3]
                )
            );
        }

        rwlj_testing_expect_value_string(
            rwlj_string_builder_write_string(
                &sb, STRING("This shouldn't work")
            ),
            STRING("")
        );
        rwlj_testing_expect_value(sb.len, sb.capacity);

        for (isize i = 0; i < slice.len; i += 1) {
            rwlj_testing_expect_value_string(
                slice.data[i], expected_slice.data[i % 3]
            );
        }
    }

    // TODO: Test sbprint*
}

void
test_string(void)
{
    DESCRIBE("rwljString procedures tests");

    TEST("Compares strings")
    {
        {
            rwljString a = STRING("");
            rwljString b = STRING("");

            rwlj_testing_expect(!rwlj_string_compare(a, b));
        }
        {
            rwljString a = STRING("abcdefhjklmnopqrstuvwxyz");
            rwljString b = STRING("abcdefhjklmnopqrstuvwxyz");

            rwlj_testing_expect(!rwlj_string_compare(a, b));
        }
        {
            rwljString a = STRING("abcdefhjklmnopqrstuvwxyz");
            rwljString b = STRING("abcdefhjklmnopqrstuvwxyZ");

            rwlj_testing_expect_value(rwlj_string_compare(a, b), 32);
        }
        {
            rwljString a = STRING("abcdefhjklmnopqrstuvwxyZ");
            rwljString b = STRING("abcdefhjklmnopqrstuvwxyz");

            rwlj_testing_expect_value(rwlj_string_compare(a, b), -32);
        }
    }

    TEST("Compares strings case-insensitive")
    {
        {
            rwljString a = STRING("");
            rwljString b = STRING("");

            rwlj_testing_expect(!rwlj_string_compare_insensitive(a, b));
        }
        {
            rwljString a = STRING("abcdefhjklmnopqrstuvwxyz");
            rwljString b = STRING("abcdefhjklmnopqrstuvwxyZ");

            rwlj_testing_expect(!rwlj_string_compare_insensitive(a, b));
        }
        {
            rwljString a = STRING("abcdefhjklmnopqrstuvwxyz");
            rwljString b = STRING("abcdefhjklmnopqrstuvwxya");

            rwlj_testing_expect_value(
                rwlj_string_compare_insensitive(a, b), 25
            );
        }
    }

    TEST("Compares strings with different lengths")
    {
        {
            rwljString a = STRING("");
            rwljString b = STRING("");

            rwlj_testing_expect(rwlj_string_are_equal(a, b));
        }
        {
            rwljString a = STRING("abcdefhjklmnopqrstuvwxyz");
            rwljString b = STRING("abcdefhjklmnopqrstuvwxy");

            rwlj_testing_expect(!rwlj_string_are_equal(a, b));
        }
        {
            rwljString a = STRING("abCdeFHjKlmnopQRstuvwXyz");
            rwljString b = STRING("abcDefhJklMnoPqrstUvwxyz");

            rwlj_testing_expect(!rwlj_string_are_equal(a, b));
        }
        {
            rwljString a = STRING("abCdeFHjKlmnopQRstuvwXyz");
            rwljString b = STRING("abcDefhJklMnoPqrstUvwxyz");

            rwlj_testing_expect(rwlj_string_are_equal_insensitive(a, b));
        }
        {
            rwljString a = STRING("abCdeFHjKlmnopQRstuvwXyz");
            rwljString b = STRING("abcDefhJklMnoPqrstUvwxy");

            rwlj_testing_expect(!rwlj_string_are_equal_insensitive(a, b));
        }
    }

    // Remake these tests
    TEST("Check if string contains substring")
    {
        {
            rwljString s = STRING("");
            rwljString substr = STRING("");

            rwlj_testing_expect(rwlj_string_contains(s, substr));
        }
        {
            rwljString s = STRING("abcdef");
            rwljString substr = STRING("");

            rwlj_testing_expect(rwlj_string_contains(s, substr));
        }
        {
            rwljString s = STRING("bacbcaabcb");
            rwljString substr = STRING("abc");

            rwlj_testing_expect(rwlj_string_contains(s, substr));
        }
        {
            rwljString s = STRING("abcdefghijkl");
            rwljString substr = STRING("xyz");

            rwlj_testing_expect(!rwlj_string_contains(s, substr));
        }
        {
            rwljString s = STRING("        .");
            rwljString substr = STRING(".");

            rwlj_testing_expect(rwlj_string_contains(s, substr));
        }
    }

    TEST("Finds substring index")
    {
        {
            rwljString s = STRING("");
            rwljString substr = STRING("");
            isize index = 0;

            rwlj_testing_expect_value(rwlj_string_index(s, substr), index);
        }
        {
            rwljString s = STRING("abcdef");
            rwljString substr = STRING("");
            isize index = 0;

            rwlj_testing_expect_value(rwlj_string_index(s, substr), index);
        }
        {
            rwljString s = STRING(".123456789");
            rwljString substr = STRING(".");
            isize index = 0;

            rwlj_testing_expect_value(rwlj_string_index(s, substr), index);
        }
        {
            rwljString s = STRING("01234.6789");
            rwljString substr = STRING(".");
            isize index = 5;

            rwlj_testing_expect_value(rwlj_string_index(s, substr), index);
        }
        {
            rwljString s = STRING("0123456789.");
            rwljString substr = STRING(".");
            isize index = 10;

            rwlj_testing_expect_value(rwlj_string_index(s, substr), index);
        }
    }

    TEST("Count number of substrings in string")
    {
        {
            rwljString s = STRING("");
            rwljString substr = STRING("");
            isize count = 1;

            rwlj_testing_expect_value(rwlj_string_count(s, substr), count);
        }
        {
            rwljString s = STRING("abcdef");
            rwljString substr = STRING("");
            isize count = 7;

            rwlj_testing_expect_value(rwlj_string_count(s, substr), count);
        }
        {
            rwljString s = STRING("abc1234abc678abc9abc0123abc");
            rwljString substr = STRING("abc");
            isize count = 5;

            rwlj_testing_expect_value(rwlj_string_count(s, substr), count);
        }
        {
            rwljString s = STRING(".1.34.678.9012.45678.");
            rwljString substr = STRING(".");
            isize count = 6;

            rwlj_testing_expect_value(rwlj_string_count(s, substr), count);
        }
        {
            rwljString s = STRING("..........");
            rwljString substr = STRING(".");
            isize count = 10;

            rwlj_testing_expect_value(rwlj_string_count(s, substr), count);
        }
    }

    TEST("Splits strings into parts")
    {
        usize base = RWLJ_MEMORY_BUFFER_HEADER;
        {
            u8 buf[rwlj_kb(1)] = { 0 };
            rwljArena arena = { 0 };
            rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

            rwljString a = STRING("");
            rwljString b = STRING("");

            rwljSlice_String c = rwlj_string_split(a, b, &arena);
            rwlj_testing_expect_value(c.len, 0);
            rwlj_testing_expect_value(arena.buf->used - base, 0);
        }
        {
            u8 buf[rwlj_kb(1)] = { 0 };
            rwljArena arena = { 0 };
            rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

            rwljString a = STRING("abcdef");
            rwljString b = STRING("");

            rwljString expected_buf[] = {
                STRING("a"), STRING("b"), STRING("c"),
                STRING("d"), STRING("e"), STRING("f"),
            };
            rwljSlice_String expected = { expected_buf,
                                          rwlj_count_of(expected_buf) };

            rwljSlice_String c = rwlj_string_split(a, b, &arena);
            rwlj_testing_expect_value(c.len, expected.len);
            rwlj_testing_expect_value(
                arena.buf->used - base, rwlj_size_of(rwljString) * expected.len
            );

            for (isize i = 0; i < expected.len && i < c.len; i += 1) {
                rwlj_testing_expect_value_string(c.data[i], expected.data[i]);
            }
        }
        {
            u8 buf[rwlj_kb(1)] = { 0 };
            rwljArena arena = { 0 };
            rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

            rwljString a = STRING(".");
            rwljString b = STRING(".");

            rwljString expected_buf[] = {
                STRING(""),
                STRING(""),
            };
            rwljSlice_String expected = { expected_buf,
                                          rwlj_count_of(expected_buf) };

            rwljSlice_String c = rwlj_string_split(a, b, &arena);
            rwlj_testing_expect_value(c.len, expected.len);
            rwlj_testing_expect_value(
                arena.buf->used - base, rwlj_size_of(rwljString) * expected.len
            );

            for (isize i = 0; i < expected.len && i < c.len; i += 1) {
                rwlj_testing_expect_value_string(c.data[i], expected.data[i]);
            }
        }
        {
            u8 buf[rwlj_kb(1)] = { 0 };
            rwljArena arena = { 0 };
            rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

            rwljString a = STRING("1234abc678abc9abc0123");
            rwljString b = STRING("abc");

            rwljString expected_buf[] = {
                STRING("1234"),
                STRING("678"),
                STRING("9"),
                STRING("0123"),
            };
            rwljSlice_String expected = { expected_buf,
                                          rwlj_count_of(expected_buf) };

            rwljSlice_String c = rwlj_string_split(a, b, &arena);
            rwlj_testing_expect_value(c.len, expected.len);
            rwlj_testing_expect_value(
                arena.buf->used - base, rwlj_size_of(rwljString) * expected.len
            );

            for (isize i = 0; i < expected.len && i < c.len; i += 1) {
                rwlj_testing_expect_value_string(c.data[i], expected.data[i]);
            }
        }
        {
            u8 buf[rwlj_kb(1)] = { 0 };
            rwljArena arena = { 0 };
            rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

            rwljString a = STRING(".1.34.678.0.");
            rwljString b = STRING(".");

            rwljString expected_buf[] = {
                STRING(""),    STRING("1"), STRING("34"),
                STRING("678"), STRING("0"), STRING(""),
            };
            rwljSlice_String expected = { expected_buf,
                                          rwlj_count_of(expected_buf) };

            rwljSlice_String c = rwlj_string_split(a, b, &arena);
            rwlj_testing_expect_value(c.len, expected.len);
            rwlj_testing_expect_value(
                arena.buf->used - base, rwlj_size_of(rwljString) * expected.len
            );

            for (isize i = 0; i < expected.len && i < c.len; i += 1) {
                rwlj_testing_expect_value_string(c.data[i], expected.data[i]);
            }
        }
        {
            u8 buf[rwlj_kb(1)] = { 0 };
            rwljArena arena = { 0 };
            rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

            rwljString a = STRING("..........");
            rwljString b = STRING(".");

            rwljString expected_buf[] = {
                STRING(""), STRING(""), STRING(""), STRING(""),
                STRING(""), STRING(""), STRING(""), STRING(""),
                STRING(""), STRING(""), STRING(""),
            };
            rwljSlice_String expected = { expected_buf,
                                          rwlj_count_of(expected_buf) };

            rwljSlice_String c = rwlj_string_split(a, b, &arena);
            rwlj_testing_expect_value(c.len, expected.len);
            rwlj_testing_expect_value(
                arena.buf->used - base, rwlj_size_of(rwljString) * expected.len
            );

            for (isize i = 0; i < expected.len && i < c.len; i += 1) {
                rwlj_testing_expect_value_string(c.data[i], expected.data[i]);
            }
        }
    }

    TEST("Concatenates strings")
    {
        {
            u8 buf[rwlj_kb(1)] = { 0 };
            rwljArena arena = { 0 };
            rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

            rwljString a = STRING("");
            rwljString b = STRING("");

            rwljString c = rwlj_string_concatenate(a, b, &arena);

            rwlj_testing_expect_value_string(c, STRING(""));
        }
        {
            u8 buf[rwlj_kb(1)] = { 0 };
            rwljArena arena = { 0 };
            rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

            rwljString a = STRING("a");
            rwljString b = STRING("");

            rwljString c = rwlj_string_concatenate(a, b, &arena);

            rwlj_testing_expect_value_string(c, STRING("a"));
        }
        {
            u8 buf[rwlj_kb(1)] = { 0 };
            rwljArena arena = { 0 };
            rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

            rwljString a = STRING("eis que ");
            rwljString b = STRING("a 10/10 IGN");

            rwljString c = rwlj_string_concatenate(a, b, &arena);

            rwlj_testing_expect_value_string(c, STRING("eis que a 10/10 IGN"));
        }
    }

    TEST("Reverses string")
    {
        u8 buf[rwlj_kb(1)] = { 0 };
        rwljArena arena = { 0 };
        rwlj_arena_init_from_buffer(&arena, buf, rwlj_count_of(buf));

        rwljString s = STRING("The quick brown fox jumps over the lazy dog");
        rwljString expected =
            STRING("god yzal eht revo spmuj xof nworb kciuq ehT");
        rwljString reversed = rwlj_string_reverse(s, &arena);

        rwlj_testing_expect_value(reversed, expected);

        rwljString null_expected = { 0 };
        rwljString null_reversed = rwlj_string_reverse(null_expected, &arena);
        rwlj_testing_expect_value(null_reversed, null_expected);
    }
}

void
test_unicode(void)
{
    DESCRIBE("Unicode encoding and decoding tests");

    TEST("Reports UTF-8 rune lengths at boundaries")
    {
        rwlj_testing_expect_value(rwlj_utf8_rune_len(0x0000), 1);
        rwlj_testing_expect_value(rwlj_utf8_rune_len(0x007F), 1);
        rwlj_testing_expect_value(rwlj_utf8_rune_len(0x0080), 2);
        rwlj_testing_expect_value(rwlj_utf8_rune_len(0x07FF), 2);
        rwlj_testing_expect_value(rwlj_utf8_rune_len(0x0800), 3);
        rwlj_testing_expect_value(rwlj_utf8_rune_len(0xFFFF), 3);
        rwlj_testing_expect_value(rwlj_utf8_rune_len(0x10000), 4);
        rwlj_testing_expect_value(rwlj_utf8_rune_len(0x10FFFF), 4);
        rwlj_testing_expect_value(rwlj_utf8_rune_len(-1), -1);
        rwlj_testing_expect_value(rwlj_utf8_rune_len(0x110000), -1);
        rwlj_testing_expect_value(rwlj_utf8_rune_len(0xD800), -1);
        rwlj_testing_expect_value(rwlj_utf8_rune_len(0xDBFF), -1);
        rwlj_testing_expect_value(rwlj_utf8_rune_len(0xDC00), -1);
        rwlj_testing_expect_value(rwlj_utf8_rune_len(0xDF00), -1);
    }

    TEST("Encodes and decodes representative UTF-8 runes")
    {
        typedef struct rwljTest_Case {
            rwljRune rune;
            u8 bytes[4];
            isize len;
        } rwljTest_Case;
        typedef struct rwljTest_Case_Slice {
            rwljTest_Case *test_case;
            isize len;
        } rwljTest_Case_Slice;

        // "\0$¢€ὠ"
        rwljTest_Case case1[] = {
            { 0x0000, { 0x00 }, 1 },
            { 0x0024, { 0x24 }, 1 },
            { 0x00A2, { 0xC2, 0xA2 }, 2 },
            { 0x20AC, { 0xE2, 0x82, 0xAC }, 3 },
            { 0x1F600, { 0xF0, 0x9F, 0x98, 0x80 }, 4 },
        };

        // "κόσμε"
        rwljTest_Case case2[] = {
            // clang-format off
            { 0x03ba, { 0xCE, 0xBA }, 2 },
            { 0x1f79, { 0xE1, 0xBD, 0xB9 }, 3 },
            { 0x03c3, { 0xCF, 0x83 }, 2 },
            { 0x03bc, { 0xCE, 0xBC }, 2 },
            { 0x03b5, { 0xCE, 0xB5 }, 2 },
            // clang-format on
        };

        // "秋葉原電気街"
        rwljTest_Case case3[] = {
            // clang-format off
            { 0x79cb, { 0xE7, 0xA7, 0x8B }, 3 },
            { 0x8449, { 0xE8, 0x91, 0x89 }, 3 },
            { 0x539f, { 0xE5, 0x8E, 0x9F }, 3 },
            { 0x96fb, { 0xE9, 0x9B, 0xBB }, 3 },
            { 0x6c17, { 0xE6, 0xB0, 0x97 }, 3 },
            { 0x8857, { 0xE8, 0xA1, 0x97 }, 3 },
            // clang-format on
        };

        rwljTest_Case_Slice cases[] = {
            { case1, rwlj_count_of(case1) },
            { case2, rwlj_count_of(case2) },
            { case3, rwlj_count_of(case3) },
        };

        for (isize i = 0; i < rwlj_count_of(cases); i += 1) {
            rwljTest_Case test_case = *cases[i].test_case;
            for (isize j = 0; j < cases[i].len; j += 1) {
                u8 encoded[4] = { 0 };
                rwljSlice_U8 encoded_slice = rwlj_slice_from_buf(encoded);
                isize encoded_len =
                    rwlj_utf8_encode_rune(encoded_slice, test_case.rune);

                rwlj_testing_expect_value(encoded_len, test_case.len);
                rwlj_testing_expect(!rwlj_memory_compare(
                    encoded, test_case.bytes, cast(usize) test_case.len
                ));

                rwljRune decoded = 0;
                rwljSlice_U8 bytes = { test_case.bytes, test_case.len };
                isize decoded_len = rwlj_utf8_decode_rune(bytes, &decoded);

                rwlj_testing_expect_value(decoded_len, test_case.len);
                rwlj_testing_expect_value(
                    cast(i64) decoded, cast(i64) test_case.rune
                );
            }
        }
    }

    TEST("Rejects malformed UTF-8 and consumes one byte")
    {
        u8 malformed[][4] = {
            { 0x80 },
            { 0xC0, 0x80 },
            { 0xE2, 0x28, 0xA1 },
            { 0xF0, 0x28, 0x8C, 0xBC },
            { 0xED, 0xA0, 0x80 },
            { 0xF4, 0x90, 0x80, 0x80 },
        };

        for (isize i = 0; i < rwlj_count_of(malformed); i += 1) {
            rwljRune decoded = 0;
            rwljSlice_U8 input = { malformed[i], 4 };
            isize decoded_len = rwlj_utf8_decode_rune(input, &decoded);

            rwlj_testing_expect_value(decoded_len, 1);
            rwlj_testing_expect_value(
                cast(i64) decoded, cast(i64) RWLJ_RUNE_INVALID
            );
        }
    }

    TEST("Encodes invalid UTF-8 runes as the replacement character")
    {
        rwljRune invalid[] = {
            -1,
            0xD800,
            0xDFFF,
            0x110000,
        };
        u8 replacement[] = { 0xEF, 0xBF, 0xBD };

        for (isize i = 0; i < rwlj_count_of(invalid); i += 1) {
            u8 encoded[4] = { 0 };
            isize encoded_len = rwlj_utf8_encode_rune(
                cast(rwljSlice_U8) rwlj_slice_from_buf(encoded), invalid[i]
            );

            rwlj_testing_expect_value(encoded_len, 3);
            rwlj_testing_expect(!rwlj_memory_compare(
                encoded, replacement, rwlj_count_of(replacement)
            ));
        }
    }

    TEST("Encodes, decodes, and validates UTF-8 slices")
    {
        rwljRune source[] = { 0x0041, 0x20AC, 0x1F600 };
        u8 expected[] = {
            0x41, 0xE2, 0x82, 0xAC, 0xF0, 0x9F, 0x98, 0x80,
        };
        u8 encoded[8] = { 0 };
        rwljSlice_U8 encoded_slice = rwlj_slice_from_buf(encoded);

        isize encoded_len = rwlj_utf8_encode(
            encoded_slice, cast(rwljSlice_Rune) rwlj_slice_from_buf(source)
        );
        rwlj_testing_expect_value(encoded_len, rwlj_count_of(expected));
        rwlj_testing_expect(
            !rwlj_memory_compare(encoded, expected, rwlj_count_of(expected))
        );
        rwlj_testing_expect(rwlj_utf8_validate(cast(rwljSlice_U8){
            encoded,
            encoded_len,
        }));

        rwljRune decoded[3] = { 0 };
        isize decoded_len = rwlj_utf8_decode(
            cast(rwljSlice_Rune) rwlj_slice_from_buf(decoded),
            cast(rwljSlice_U8){ encoded, encoded_len }
        );
        rwlj_testing_expect_value(decoded_len, rwlj_count_of(source));
        rwlj_testing_expect(!rwlj_memory_compare(
            decoded, source, cast(usize) rwlj_size_of(source)
        ));

        u8 invalid[] = { 0xC2, 0x20 };
        rwlj_testing_expect(
            !rwlj_utf8_validate(cast(rwljSlice_U8) rwlj_slice_from_buf(invalid))
        );
    }

    TEST("Reports UTF-16 rune lengths at boundaries")
    {
        rwlj_testing_expect_value(rwlj_utf16_rune_len(0x0000), 1);
        rwlj_testing_expect_value(rwlj_utf16_rune_len(0xFFFF), 1);
        rwlj_testing_expect_value(rwlj_utf16_rune_len(0x10000), 2);
        rwlj_testing_expect_value(rwlj_utf16_rune_len(0x10FFFF), 2);
        rwlj_testing_expect_value(rwlj_utf16_rune_len(-1), -1);
        rwlj_testing_expect_value(rwlj_utf16_rune_len(0x110000), -1);
        rwlj_testing_expect_value(rwlj_utf16_rune_len(0xD800), -1);
        rwlj_testing_expect_value(rwlj_utf16_rune_len(0xDBFF), -1);
        rwlj_testing_expect_value(rwlj_utf16_rune_len(0xDC00), -1);
        rwlj_testing_expect_value(rwlj_utf16_rune_len(0xDF00), -1);
    }

    TEST("Encodes and decodes representative UTF-16 runes")
    {
        struct {
            rwljRune rune;
            u16 dbytes[2];
            isize len;
        } cases[] = {
            { 0x0000, { 0x00 }, 1 },
            { 0x0041, { 0x0041 }, 1 },
            { 0x20AC, { 0x20AC }, 1 },
            { 0x1F600, { 0xD83D, 0xDE00 }, 2 },
        };

        for (isize i = 0; i < rwlj_count_of(cases); i += 1) {
            u16 encoded[2] = { 0 };
            isize encoded_len = rwlj_utf16_encode_rune(
                cast(rwljSlice_U16) rwlj_slice_from_buf(encoded), cases[i].rune
            );

            rwlj_testing_expect_value(encoded_len, cases[i].len);
            rwlj_testing_expect(!rwlj_memory_compare(
                encoded,
                cases[i].dbytes,
                cast(usize)(cases[i].len * rwlj_size_of(u16))
            ));

            u16 words[2] = { 0 };
            for (isize j = 0; j < cases[i].len; j += 1) {
                words[j] = cases[i].dbytes[j];
            }

            rwljRune decoded = 0;
            rwljSlice_U16 input = { words, cases[i].len };
            isize decoded_len = rwlj_utf16_decode_rune(input, &decoded);

            rwlj_testing_expect_value(decoded_len, cases[i].len);
            rwlj_testing_expect_value(
                cast(i64) decoded, cast(i64) cases[i].rune
            );
        }
    }

    TEST("Encodes, decodes, and validates UTF-16 slices")
    {
        rwljRune source[] = { 0x0041, 0x20AC, 0x1F600 };
        u16 expected[] = { 0x0041, 0x20AC, 0xD83D, 0xDE00 };
        u16 encoded[4] = { 0 };

        isize encoded_len = rwlj_utf16_encode(
            cast(rwljSlice_U16) rwlj_slice_from_buf(encoded),
            cast(rwljSlice_Rune) rwlj_slice_from_buf(source)
        );

        rwlj_testing_expect_value(encoded_len, rwlj_count_of(expected));
        rwlj_testing_expect(!rwlj_memory_compare(
            encoded, expected, cast(usize) rwlj_size_of(expected)
        ));
        rwlj_testing_expect(rwlj_utf16_validate(cast(rwljSlice_U16){
            encoded,
            encoded_len,
        }));

        rwljRune decoded[3] = { 0 };
        isize decoded_len = rwlj_utf16_decode(
            cast(rwljSlice_Rune) rwlj_slice_from_buf(decoded),
            cast(rwljSlice_U16){ encoded, encoded_len }
        );
        rwlj_testing_expect_value(decoded_len, rwlj_count_of(source));
        rwlj_testing_expect(!rwlj_memory_compare(
            decoded, source, cast(usize) rwlj_size_of(source)
        ));

        u16 invalid[] = { 0xD800, 0x0041 };
        rwlj_testing_expect(!rwlj_utf16_validate(
            cast(rwljSlice_U16) rwlj_slice_from_buf(invalid)
        ));
    }

    TEST("Converts between UTF-8 and UTF-16 slices")
    {
        u8 source8[] = {
            0x41, 0xE2, 0x82, 0xAC, 0xF0, 0x9F, 0x98, 0x80,
        };
        u16 expected16[] = { 0x0041, 0x20AC, 0xD83D, 0xDE00 };
        u16 converted16[4] = { 0 };
        isize converted16_len = rwlj_utf16_from_utf8(
            cast(rwljSlice_U16) rwlj_slice_from_buf(converted16),
            cast(rwljSlice_U8) rwlj_slice_from_buf(source8)
        );

        rwlj_testing_expect_value(converted16_len, rwlj_count_of(expected16));
        rwlj_testing_expect(!rwlj_memory_compare(
            converted16, expected16, cast(usize) rwlj_size_of(expected16)
        ));

        u8 converted8[8] = { 0 };
        isize converted8_len = rwlj_utf8_from_utf16(
            cast(rwljSlice_U8) rwlj_slice_from_buf(converted8),
            cast(rwljSlice_U16){ converted16, converted16_len }
        );
        rwlj_testing_expect_value(converted8_len, rwlj_count_of(source8));
        rwlj_testing_expect(!rwlj_memory_compare(
            converted8, source8, cast(usize) rwlj_size_of(source8)
        ));
    }

    TEST("Rejects malformed UTF-16 surrogate sequences")
    {
        u16 malformed[][2] = {
            { 0xD800, 0x0041 },
            { 0xDC00, 0x0041 },
            { 0xD800, 0xDFFF },
        };

        for (isize i = 0; i < rwlj_count_of(malformed); i += 1) {
            rwljRune decoded = 0;
            rwljSlice_U16 input = { malformed[i], 2 };
            isize decoded_len = rwlj_utf16_decode_rune(input, &decoded);

            rwlj_testing_expect_value(decoded_len, 1);
            rwlj_testing_expect_value(
                cast(i64) decoded, cast(i64) RWLJ_RUNE_INVALID
            );
        }
    }

    TEST("Truncates encoded output to the destination buffer")
    {
        u8 utf8[2] = { 0 };
        u16 utf16[1] = { 0 };

        rwlj_testing_expect_value(
            rwlj_utf8_encode_rune(
                cast(rwljSlice_U8) rwlj_slice_from_buf(utf8), 0x1F600
            ),
            2
        );
        rwlj_testing_expect_value(
            rwlj_utf16_encode_rune(
                cast(rwljSlice_U16) rwlj_slice_from_buf(utf16), 0x1F600
            ),
            1
        );
    }
}

static bool
rwlj_test_file_is_closed(rwljFile file)
{
#ifdef RWLJ_OS_LINUX
    errno = 0;
    return fcntl(cast(i32) file.fd.i, F_GETFD) == -1 && errno == EBADF;
#else
    SetLastError(ERROR_SUCCESS);
    return GetFileType(rwlj_file_to_fd(file)) == FILE_TYPE_UNKNOWN &&
           GetLastError() == ERROR_INVALID_HANDLE;
#endif
}

void
test_socket(void)
{
    DESCRIBE("rwljSocket endpoint tests");

    // TODO: Write tests for zero compression at boundaries (they give 9 parts)

    TEST("Parses IPv4 addresses in network byte order")
    {
        struct rwljTest_IPV4 {
            rwljString address;
            u64 expected_bytes[4];
        };

        struct rwljTest_IPV4 test_ipv4_valid[] = {
            { STRING("127.0.0.1"), { 127, 0, 0, 1 } },
            { STRING("255.255.255.0"), { 255, 255, 255, 0 } },
            { STRING("0.0.0.0"), { 0, 0, 0, 0 } },
        };

        struct rwljTest_IPV4 test_ipv4_invalid[] = {
            { STRING("255.256.255.0"), { 0 } },
        };

        u16 port = 8080;
        u16 expected_port = rwlj_socket_network_byte_order_u16(port);
        for (isize i = 0, n = rwlj_count_of(test_ipv4_valid); i < n; i += 1) {
            struct rwljTest_IPV4 test = test_ipv4_valid[i];
            rwljSocket_Endpoint endpoint = { 0 };
            rwlj_testing_expectf(
                !rwlj_socket_endpoint_from_string_port(
                    test.address, port, &endpoint
                ),
                "i == %ld",
                i
            );
            rwlj_testing_expect_value(endpoint.kind, RWLJ_SOCKET_FAMILY_IPV4);
            rwlj_testing_expect_valuef(
                endpoint.port,
                expected_port,
                "port in host byte order: %u",
                i,
                port
            );

            for (isize j = 0; j < rwlj_count_of(test.expected_bytes); j += 1) {
                if (endpoint.IPV4.u8[j] != cast(u8) test.expected_bytes[j]) {
                    rwlj_testing_fail();
                    rwlj_testing_printfln(
                        "i == %ld; expected endpoint.IPV4.u8[%ld] == "
                        "test.expected_bytes[%ld] to be true",
                        i,
                        j,
                        j
                    );
                }
            }
        }

        for (isize i = 0, n = rwlj_count_of(test_ipv4_invalid); i < n; i += 1) {
            struct rwljTest_IPV4 test = test_ipv4_invalid[i];
            rwljSocket_Endpoint endpoint = { 0 };

            rwlj_testing_expectf(
                rwlj_socket_endpoint_from_string_port(
                    test.address, port, &endpoint
                ),
                "i == %ld",
                i
            );
        }
    }

    TEST("Parses IPv4 addresses with ports")
    {
        struct rwljTest_IPV4 {
            rwljString address;
            struct {
                u64 bytes[4];
                u64 port;
            } expected;
        };

        struct rwljTest_IPV4 test_ipv4_valid[] = {
            { STRING("127.0.0.1:65535"), { { 127, 0, 0, 1 }, 65535 } },
            { STRING("255.255.255.0:80"), { { 255, 255, 255, 0 }, 80 } },
            { STRING("0.0.0.0:8000"), { { 0, 0, 0, 0 }, 8000 } },
            { STRING("255.255.255.255:8080"),
              { { 255, 255, 255, 255 }, 8080 } },
        };

        struct rwljTest_IPV4 test_ipv4_invalid[] = {
            { STRING("255.256.255.0:65355"), { { 0 }, 0 } },
            { STRING("255.255.255.0:0"), { { 0 }, 0 } },
            { STRING("255.255.255.0:65536"), { { 0 }, 0 } },
        };

        for (isize i = 0, n = rwlj_count_of(test_ipv4_valid); i < n; i += 1) {
            struct rwljTest_IPV4 test = test_ipv4_valid[i];
            rwljSocket_Endpoint endpoint = { 0 };
            rwlj_testing_expectf(
                !rwlj_socket_endpoint_from_string(test.address, &endpoint),
                "i == %ld",
                i
            );
            rwlj_testing_expect_value(endpoint.kind, RWLJ_SOCKET_FAMILY_IPV4);

            u16 expected_port =
                rwlj_socket_network_byte_order_u16(test.expected.port);
            rwlj_testing_expect_valuef(
                endpoint.port,
                expected_port,
                "i == %ld; port in host byte order: %u",
                i,
                test.expected.port
            );

            for (isize j = 0; j < rwlj_count_of(test.expected.bytes); j += 1) {
                if (endpoint.IPV4.u8[j] != cast(u8) test.expected.bytes[j]) {
                    rwlj_testing_fail();
                    rwlj_testing_printfln(
                        "i == %ld; expected endpoint.IPV4.u8[%ld] == "
                        "test.expected.bytes[%ld] to be true",
                        i,
                        j,
                        j
                    );
                }
            }
        }

        for (isize i = 0, n = rwlj_count_of(test_ipv4_invalid); i < n; i += 1) {
            struct rwljTest_IPV4 test = test_ipv4_invalid[i];
            rwljSocket_Endpoint endpoint = { 0 };

            rwlj_testing_expectf(
                rwlj_socket_endpoint_from_string(test.address, &endpoint),
                "i == %ld",
                i
            );
        }
    }

    TEST("Parses IPv6 addresses in network byte order")
    {
        struct rwljTest_IPV6 {
            rwljString address;
            u16 expected_bytes[8];
        };

        struct rwljTest_IPV6 test_ipv6_valid[] = {
            { STRING("::"), { 0 } },
            { STRING("::1"), { [7] = 0x01 } },
            { STRING("1::"), { [0] = 0x01 } },
            {
                STRING("2001::070a"),
                {
                    0x2001,
                    [7] = 0x070a,
                },
            },
            {
                STRING("2001:0db8::070a"),
                {
                    0x2001,
                    0x0db8,
                    [7] = 0x070a,
                },
            },
            {
                STRING("2001:0db8:6ffa::070a"),
                {
                    0x2001,
                    0x0db8,
                    0x6ffa,
                    [7] = 0x070a,
                },
            },
            {
                STRING("2001:0db8:6ffa:8939::070a"),
                {
                    0x2001,
                    0x0db8,
                    0x6ffa,
                    0x8939,
                    [7] = 0x070a,
                },
            },
            {
                STRING("2001:0db8:6ffa:8939:163b::070a"),
                {
                    0x2001,
                    0x0db8,
                    0x6ffa,
                    0x8939,
                    0x163b,
                    [7] = 0x070a,
                },
            },
            {
                STRING("2001:0db8:6ffa:8939:163b:4cab::070a"),
                {
                    0x2001,
                    0x0db8,
                    0x6ffa,
                    0x8939,
                    0x163b,
                    0x4cab,
                    [7] = 0x070a,
                },
            },
            {
                STRING("2001:0db8:6ffa:8939:163b:4cab:98bf:070a"),
                {
                    0x2001,
                    0x0db8,
                    0x6ffa,
                    0x8939,
                    0x163b,
                    0x4cab,
                    0x98bf,
                    0x070a,
                },
            },
            {
                STRING("::0db8:6ffa:8939:163b:4cab:98bf:070a"),
                {
                    [1] = 0x0db8,
                    0x6ffa,
                    0x8939,
                    0x163b,
                    0x4cab,
                    0x98bf,
                    0x070a,
                },
            },
            {
                STRING("2001:0db8:6ffa:8939:163b:4cab:98bf::"),
                {
                    0x2001,
                    0x0db8,
                    0x6ffa,
                    0x8939,
                    0x163b,
                    0x4cab,
                    0x98bf,
                },
            },
        };

        // Convert address bytes to network byte order
        for (isize i = 0, n = rwlj_count_of(test_ipv6_valid); i < n; i += 1) {
            for (isize j = 0; j < 8; j += 1) {
                u16 x = test_ipv6_valid[i].expected_bytes[j];
                test_ipv6_valid[i].expected_bytes[j] =
                    rwlj_socket_network_byte_order_u16(x);
            }
        }

        struct rwljTest_IPV6 test_ipv6_invalid[] = {
            { STRING(":1:"), { 0 } },
            { STRING("2001::6ffa:8939:163b::98bf:070a"), { 0 } },
            { STRING("::0db8:6ffa:8939:163b:4cab:98bf::"), { 0 } },
            { STRING("2001:0db8:6ffa:8939:163b:4cab:98bf:070a::"), { 0 } },
            { STRING("::2001:0db8:6ffa:8939:163b:4cab:98bf:070a"), { 0 } },
            { STRING("2001:0db8:6ffa:8939::163b:4cab:98bf:070a:"), { 0 } },
        };

        u16 port = 8080;
        u16 expected_port = rwlj_socket_network_byte_order_u16(port);
        for (isize i = 0, n = rwlj_count_of(test_ipv6_valid); i < n; i += 1) {
            struct rwljTest_IPV6 test = test_ipv6_valid[i];
            rwljSocket_Endpoint endpoint = { 0 };
            rwlj_testing_expectf(
                !rwlj_socket_endpoint_from_string_port(
                    test.address, port, &endpoint
                ),
                "i == %ld",
                i
            );
            rwlj_testing_expect_value(endpoint.kind, RWLJ_SOCKET_FAMILY_IPV6);

            rwlj_testing_expect_valuef(
                endpoint.port,
                expected_port,
                "i == %ld; port in host byte order: %u",
                i,
                port
            );

            for (isize j = 0; j < rwlj_count_of(test.expected_bytes); j += 1) {
                if (endpoint.IPV6.u16[j] != test.expected_bytes[j]) {
                    rwlj_testing_fail();
                    rwlj_testing_printfln(
                        "i == %ld; expected endpoint.IPV6.u16[%ld] == "
                        "test.expected_bytes[%ld] to be true",
                        i,
                        j,
                        j
                    );
                }
            }
        }

        for (isize i = 0, n = rwlj_count_of(test_ipv6_invalid); i < n; i += 1) {
            struct rwljTest_IPV6 test = test_ipv6_invalid[i];
            rwljSocket_Endpoint endpoint = { 0 };

            rwlj_testing_expectf(
                rwlj_socket_endpoint_from_string_port(
                    test.address, port, &endpoint
                ),
                "i == %ld",
                i
            );
        }
    }

    TEST("Parses bracketed IPv6 endpoints with ports")
    {
        struct rwljTest_IPV6 {
            rwljString address;
            struct {
                u16 bytes[8];
                u64 port;
            } expected;
        };

        // The formatting on this one is horrible (if you wrap lines), but bear
        // with me
        struct rwljTest_IPV6 test_ipv6_valid[] = {
            { STRING("[::]:8080"), .expected = { { 0 }, 8080 } },
            { STRING("[::1]:8080"), .expected = { { [7] = 0x01 }, 8080 } },
            { STRING("[1::]:8080"), .expected = { { [0] = 0x01 }, 8080 } },
            {
                STRING("[2001::070a]:8080"),
                .expected = { { 0x2001, [7] = 0x070a }, 8080, }
            },
            {
                STRING("[2001:0db8::070a]:8080"),
                .expected = { { 0x2001, 0x0db8, [7] = 0x070a }, 8080, }
            },
            {
                STRING("[2001:0db8:6ffa::070a]:8080"),
                .expected = { { 0x2001, 0x0db8, 0x6ffa, [7] = 0x070a }, 8080, }
            },
            {
                STRING("[2001:0db8:6ffa:8939::070a]:8080"),
                .expected = { { 0x2001, 0x0db8, 0x6ffa, 0x8939, [7] = 0x070a }, 8080, }
            },
            {
                STRING("[2001:0db8:6ffa:8939:163b::070a]:8080"),
                .expected = { { 0x2001, 0x0db8, 0x6ffa, 0x8939, 0x163b, [7] = 0x070a }, 8080, }
            },
            {
                STRING("[2001:0db8:6ffa:8939:163b:4cab::070a]:8080"),
                .expected = { { 0x2001, 0x0db8, 0x6ffa, 0x8939, 0x163b, 0x4cab, [7] = 0x070a }, 8080, }
            },
            {
                STRING("[2001:0db8:6ffa:8939:163b:4cab:98bf:070a]:8080"),
                .expected = { { 0x2001, 0x0db8, 0x6ffa, 0x8939, 0x163b, 0x4cab, 0x98bf, 0x070a }, 8080, }
            },
            {
                STRING("[::0db8:6ffa:8939:163b:4cab:98bf:070a]:8080"),
                .expected = { { [1] = 0x0db8, 0x6ffa, 0x8939, 0x163b, 0x4cab, 0x98bf, 0x070a }, 8080, }
            },
            {
                STRING("[2001:0db8:6ffa:8939:163b:4cab:98bf::]:8080"),
                .expected = { { 0x2001, 0x0db8, 0x6ffa, 0x8939, 0x163b, 0x4cab, 0x98bf }, 8080, }
            },
        };

        // Convert address bytes to network byte order
        for (isize i = 0, n = rwlj_count_of(test_ipv6_valid); i < n; i += 1) {
            for (isize j = 0; j < 8; j += 1) {
                u16 x = test_ipv6_valid[i].expected.bytes[j];
                test_ipv6_valid[i].expected.bytes[j] =
                    rwlj_socket_network_byte_order_u16(x);
            }
        }

        struct rwljTest_IPV6 test_ipv6_invalid[] = {
            { STRING("[::1]:0"), { { 0 }, 0 } },
            { STRING("[::1]:65536"), { { 0 }, 0 } },
            { STRING("[:1:]:8080"), { { 0 }, 0 } },
            { STRING("[2001::6ffa:8939:163b::98bf:070a]:8000"), { { 0 }, 0 } },
            { STRING("[::0db8:6ffa:8939:163b:4cab:98bf::]:80"), { { 0 }, 0 } },
            { STRING("[2001:0db8:6ffa:8939:163b:4cab:98bf:070a::]:8080"),
              { { 0 }, 0 } },
            { STRING("[::2001:0db8:6ffa:8939:163b:4cab:98bf:070a]:8080"),
              { { 0 }, 0 } },
            { STRING("[2001:0db8:6ffa:8939::163b:4cab:98bf:070a:]:8080"),
              { { 0 }, 0 } },
        };

        for (isize i = 0, n = rwlj_count_of(test_ipv6_valid); i < n; i += 1) {
            struct rwljTest_IPV6 test = test_ipv6_valid[i];
            rwljSocket_Endpoint endpoint = { 0 };
            rwlj_testing_expectf(
                !rwlj_socket_endpoint_from_string(test.address, &endpoint),
                "i == %ld",
                i
            );
            rwlj_testing_expect_value(endpoint.kind, RWLJ_SOCKET_FAMILY_IPV6);

            rwlj_testing_expect_valuef(
                endpoint.port,
                rwlj_socket_network_byte_order_u16(test.expected.port),
                "i == %ld; port in host byte order: %u",
                i,
                test.expected.port
            );

            for (isize j = 0; j < rwlj_count_of(test.expected.bytes); j += 1) {
                if (endpoint.IPV6.u16[j] != test.expected.bytes[j]) {
                    rwlj_testing_fail();
                    rwlj_testing_printfln(
                        "i == %ld; expected endpoint.IPV6.u16[%ld] == "
                        "test.expected.bytes[%ld] to be true",
                        i,
                        j,
                        j
                    );
                }
            }
        }

        for (isize i = 0, n = rwlj_count_of(test_ipv6_invalid); i < n; i += 1) {
            struct rwljTest_IPV6 test = test_ipv6_invalid[i];
            rwljSocket_Endpoint endpoint = { 0 };

            rwlj_testing_expectf(
                rwlj_socket_endpoint_from_string(test.address, &endpoint),
                "i == %ld",
                i
            );
        }
    }
}

void
test_file(void)
{
    DESCRIBE("rwljFile tests");

    const rwljString rwlj_file_test_path = STRING("rwlj_file_tests.tmp");
    rwlj_file_delete(rwlj_file_test_path);

    TEST("Opens, writes, reads, and closes a file")
    {
        rwljFile_Error err = 0;
        char const contents[] = "hello";
        char read_buf[sizeof(contents)] = { 0 };
        rwljFile file = rwlj_file_open(
            rwlj_file_test_path, RWLJ_FILE_CREATE | RWLJ_FILE_WRITE, &err
        );

        rwlj_testing_expect(err == RWLJ_FILE_ERROR_NONE);
        rwlj_testing_expect(rwlj_file_is_valid(file));
        rwlj_testing_expect_value(
            rwlj_file_write(
                file,
                cast(rwljSlice_U8) rwlj_slice_from_ptr(
                    cast(u8 *) contents, 0, rwlj_count_of(contents) - 1
                ),
                &err
            ),
            cast(isize) sizeof(contents) - 1
        );
        rwlj_testing_expect(err == RWLJ_FILE_ERROR_NONE);
        rwlj_file_close(file);
        rwlj_testing_expect(rwlj_test_file_is_closed(file));

        file = rwlj_file_open(rwlj_file_test_path, RWLJ_FILE_READ, &err);
        rwlj_testing_expect(err == RWLJ_FILE_ERROR_NONE);
        rwlj_testing_expect(rwlj_file_is_valid(file));
        rwlj_testing_expect_value(
            rwlj_file_read(
                file,
                cast(rwljSlice_U8) rwlj_slice_from_ptr(
                    cast(u8 *) read_buf, 0, rwlj_count_of(read_buf) - 1
                ),
                &err
            ),
            cast(isize) rwlj_count_of(contents) - 1
        );
        rwlj_testing_expect(err == RWLJ_FILE_ERROR_NONE);
        rwlj_testing_expect_value_string(STRING(read_buf), STRING("hello"));
        rwlj_file_close(file);
    }

    TEST("Append adds data without replacing existing contents")
    {
        rwljFile_Error err = 0;
        char const suffix[] = " world";
        char read_buf[sizeof("hello world")] = { 0 };
        rwljFile file = rwlj_file_open(
            rwlj_file_test_path, RWLJ_FILE_APPEND | RWLJ_FILE_READ, &err
        );

        rwlj_testing_expect(err == RWLJ_FILE_ERROR_NONE);
        rwlj_testing_expect_value(
            rwlj_file_write(
                file,
                cast(rwljSlice_U8) rwlj_slice_from_ptr(
                    cast(u8 *) suffix, 0, rwlj_count_of(suffix) - 1
                ),
                &err
            ),
            cast(isize) sizeof(suffix) - 1
        );
        rwlj_testing_expect(err == RWLJ_FILE_ERROR_NONE);
        rwlj_file_close(file);

        file = rwlj_file_open(rwlj_file_test_path, RWLJ_FILE_READ, &err);
        rwlj_testing_expect_value(
            rwlj_file_read(
                file,
                cast(rwljSlice_U8) rwlj_slice_from_ptr(
                    cast(u8 *) read_buf, 0, rwlj_count_of(read_buf) - 1
                ),
                &err
            ),
            cast(isize) sizeof(read_buf) - 1
        );
        rwlj_testing_expect(err == RWLJ_FILE_ERROR_NONE);
        rwlj_testing_expect_value_string(
            STRING(read_buf), STRING("hello world")
        );
        rwlj_file_close(file);
    }

    TEST("Rejects empty paths")
    {
        rwljFile_Error err = 0;
        rwljFile file = rwlj_file_open(STRING(""), RWLJ_FILE_READ, &err);
        rwlj_testing_expect(err == RWLJ_FILE_ERROR_BAD_ADDRESS);
        rwlj_testing_expect(!rwlj_file_is_valid(file));
    }

    rwlj_file_delete(rwlj_file_test_path);
}

void
test_map(void)
{
    DESCRIBE("rwljMap tests");

    TEST("Hash helpers produce stable hashes")
    {
        rwljString string_key = STRING("map key");
        char *cstring_key = "map key";
        i64 signed_key = -42;
        u64 unsigned_key = 42;

        rwlj_testing_expect_value(
            rwlj_map_hash_string(&string_key, sizeof(string_key)),
            rwlj_map_hash_string(&string_key, sizeof(string_key))
        );
        rwlj_testing_expect_value(
            rwlj_map_hash_cstring(&cstring_key, sizeof(cstring_key)),
            rwlj_map_hash_cstring(&cstring_key, sizeof(cstring_key))
        );
        rwlj_testing_expect_value(
            rwlj_map_hash_i64(&signed_key, sizeof(signed_key)),
            rwlj_map_hash_i64(&signed_key, sizeof(signed_key))
        );
        rwlj_testing_expect_value(
            rwlj_map_hash_u64(&unsigned_key, sizeof(unsigned_key)),
            rwlj_map_hash_u64(&unsigned_key, sizeof(unsigned_key))
        );
    }

    rwljArena arena = { 0 };
    rwlj_arena_init(&arena, RWLJ_ARENA_STATIC);
    rwljArena_Temp temp = rwlj_arena_temp_begin(&arena);

    TEST("Initializes and uses a generated map")
    {
        rwljMap_U64_U64 map = { 0 };
        rwlj_testing_expect(
            rwlj_map_u64_u64_init_reserve(&map, rwlj_map_hash_u64, 8, &arena)
        );
        rwlj_testing_expect(!rwlj_map_u64_u64_is_full(&map));
        rwlj_testing_expect(rwlj_map_u64_u64_set(&map, 1, 10));
        rwlj_testing_expect(rwlj_map_u64_u64_set(&map, 2, 20));
        rwlj_testing_expect(rwlj_map_u64_u64_set(&map, 1, 11));

        bool ok = false;
        rwlj_testing_expect_value(rwlj_map_u64_u64_get(&map, 1, &ok), 11);
        rwlj_testing_expect(ok);
        rwlj_testing_expect_value(rwlj_map_u64_u64_get(&map, 2, &ok), 20);
        rwlj_testing_expect(ok);
        rwlj_testing_expect_value(rwlj_map_u64_u64_get(&map, 3, &ok), 0);
        rwlj_testing_expect(!ok);
    }

    TEST("Initializes with default capacity and grows")
    {
        rwljMap_U64_U64 map = { 0 };
        rwlj_testing_expect(
            rwlj_map_u64_u64_init(&map, rwlj_map_hash_u64, &arena)
        );
        isize initial_capacity = map.capacity;
        rwlj_testing_expect(rwlj_map_u64_u64_grow(&map));
        rwlj_testing_expect(map.capacity > initial_capacity);
    }

    TEST("Reserves capacity and rehashes existing entries")
    {
        rwljMap_U64_U64 old_map = { 0 };
        rwljMap_U64_U64 new_map = { 0 };
        rwlj_testing_expect(rwlj_map_u64_u64_init_reserve(
            &old_map, rwlj_map_hash_u64, 8, &arena
        ));
        rwlj_testing_expect(rwlj_map_u64_u64_set(&old_map, 11, 110));
        rwlj_testing_expect(rwlj_map_u64_u64_set(&old_map, 22, 220));
        rwlj_testing_expect(rwlj_map_u64_u64_reserve(&old_map, 16));
        rwlj_testing_expect_value(old_map.capacity, 16);

        rwlj_testing_expect(rwlj_map_u64_u64_alloc(&new_map, 16, &arena));
        new_map.hash_proc = rwlj_map_hash_u64;
        rwlj_map_u64_u64_rehash(&new_map, &old_map);

        bool ok = false;
        rwlj_testing_expect_value(rwlj_map_u64_u64_get(&new_map, 11, &ok), 110);
        rwlj_testing_expect(ok);
        rwlj_testing_expect_value(rwlj_map_u64_u64_get(&new_map, 22, &ok), 220);
        rwlj_testing_expect(ok);
    }

    TEST("Uses the cstring hash helper for generated maps")
    {
        rwljMap_CString_U64 map = { 0 };
        rwlj_testing_expect(
            rwlj_map_cstring_u64_init(&map, rwlj_map_hash_cstring, &arena)
        );
        char *key = "hello";
        rwlj_testing_expect(rwlj_map_cstring_u64_set(&map, key, 123));

        bool ok = false;
        rwlj_testing_expect_value(
            rwlj_map_cstring_u64_get(&map, key, &ok), 123
        );
        rwlj_testing_expect(ok);
    }

    rwlj_arena_temp_end(temp);

    TEST("Inserts and retrieves various elements from map")
    {
        typedef struct rwljMap_Test {
            u64 hash;
            u64 key;
            u64 value;
        } rwljMap_Test;

        rwljMap_Test entries[128] = { 0 };

        for (isize i = 0, n = rwlj_count_of(entries); i < n; i += 1) {
            entries[i].key = cast(u64) i;
            entries[i].value = cast(u64) i;
            entries[i].hash =
                rwlj_map_hash_u64(&entries[i].key, sizeof(entries[i].key));
        }

        rwljMap_U64_U64 map = { 0 };
        rwlj_testing_expect(
            rwlj_map_u64_u64_init(&map, rwlj_map_hash_u64, &arena)
        );

        for (isize i = 0, n = rwlj_count_of(entries); i < n; i += 1) {
            rwlj_testing_expect(
                rwlj_map_u64_u64_set(&map, entries[i].key, entries[i].value)
            );
        }

        bool ok = false;
        for (isize i = 0, n = rwlj_count_of(entries); i < n; i += 1) {
            rwlj_testing_expect_value(
                rwlj_map_u64_u64_get(&map, entries[i].key, &ok),
                entries[i].value
            );
            rwlj_testing_expect(ok);
        }
    }

    rwlj_arena_destroy(&arena);
}

// clang-format off
rwljTest_Proc test_arr[] = {
    test_math,
    test_conversion,
    test_arena,
    test_slice,
    test_array,
    test_formatting,
    test_string_builder,
    test_string,
    test_unicode,
    test_socket,
    test_file,
    test_map,
};
// clang-format on

int
main(void)
{
    for (isize i = 0; i < rwlj_count_of(test_arr); i += 1) {
        (test_arr[i])();
        rwlj_println(STRING(""));
    }
}
