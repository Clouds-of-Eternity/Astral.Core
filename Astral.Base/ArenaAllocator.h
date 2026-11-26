#pragma once
#include "List.h"

typedef struct ArenaAllocator
{
    LIST_OF(voidptr) *ptrs;
} ArenaAllocator;

static inline ArenaAllocator ArenaAllocator_Empty()
{
    ArenaAllocator result = {NULL};
    return result;
}
static inline ArenaAllocator ArenaAllocator_Create(IAllocator baseAllocator)
{
    LIST_OF(voidptr) *listPtr = (LIST_OF(voidptr) *)IAllocator_Allocate(baseAllocator, sizeof(LIST_OF(voidptr)));
    *listPtr = Listvoidptr_Create(baseAllocator);
    ArenaAllocator result = {listPtr};

    return result;
}
static inline void ArenaAllocator_Deinit(ArenaAllocator *self)
{
    if (self->ptrs != NULL)
    {
        IAllocator allocator = self->ptrs->allocator;
        for (size_t i = 0; i < self->ptrs->count; i++)
        {
            IAllocator_Free(allocator, Listvoidptr_Get(self->ptrs, i));
        }
        Listvoidptr_Deinit(self->ptrs);
        IAllocator_Free(allocator, self->ptrs);
        self->ptrs = NULL;
    }
}

static inline void* ArenaAllocator_Allocate(void* instance, size_t bytes)
{
    Listvoidptr *ptrs = (Listvoidptr *)instance;

    void* result = IAllocator_Allocate(ptrs->allocator, bytes);
    Listvoidptr_Add(ptrs, result);
    return result;
}
static inline void ArenaAllocator_Free(void* instance, void* ptr)
{
    //do nothing
}
static inline IAllocator ArenaAllocator_AsAllocator(const ArenaAllocator *self)
{
    IAllocator result = {self->ptrs, &ArenaAllocator_Allocate, &ArenaAllocator_Free};

    return result;
}