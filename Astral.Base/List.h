#pragma once
#include "Astral.Base.h"
#include "Allocator.h"
#include <assert.h>
#include <stdint.h>

#define LIST_OF(VAL) List ## VAL

#define DEF_LIST(VAL)                                                                                           \
    typedef bool (*List ## VAL ## EqlFunc)(VAL A, VAL B);                                                       \
                                                                                                                \
    typedef struct List ## VAL                                                                                      \
    {                                                                                                           \
        IAllocator allocator;                                                                                   \
        VAL *ptr;                                                                                               \
        size_t capacity;                                                                                        \
        size_t count;                                                                                           \
    } List ## VAL;                                                                                                  \
                                                                                                                \
    static inline List##VAL List##VAL##_Empty()                                                                       \
    {                                                                                                           \
        return defaultof(List ## VAL);                                                                               \
    }                                                                                                           \
    static inline List##VAL List##VAL##_Create(IAllocator allocator)                                                  \
    {                                                                                                           \
        List##VAL list = (List##VAL){allocator, NULL, 0, 0};                                                        \
        return list;                                                                                            \
    }                                                                                                           \
    static inline void List##VAL##_EnsureArrayCapacity(List##VAL *self, size_t minCapacity)                           \
    {                                                                                                           \
        if (self->capacity < minCapacity)                                                                       \
        {                                                                                                       \
            size_t newCapacity = self->capacity;                                                                \
            if (newCapacity == 0)                                                                               \
            {                                                                                                   \
                newCapacity = 4;                                                                                \
            }                                                                                                   \
            while (newCapacity <= minCapacity)                                                                  \
            {                                                                                                   \
                newCapacity *= 2;                                                                               \
            }                                                                                                   \
            VAL *newPtr = (VAL *)IAllocator_Allocate(self->allocator, sizeof(VAL) * newCapacity);               \
            if (self->ptr != NULL)                                                                              \
            {                                                                                                   \
                memcpy(newPtr, self->ptr, self->capacity * sizeof(VAL));                                        \
                IAllocator_Free(self->allocator, self->ptr);                                                    \
            }                                                                                                   \
            self->ptr = newPtr;                                                                                 \
            self->capacity = newCapacity;                                                                       \
        }                                                                                                       \
    }                                                                                                           \
    static inline void List##VAL##_EnsureArrayCapacityDefaulted(List##VAL *self, size_t minCapacity, VAL defaultItem) \
    {                                                                                                           \
        if (self->capacity < minCapacity)                                                                       \
        {                                                                                                       \
            size_t newCapacity = self->capacity;                                                                \
            if (newCapacity == 0)                                                                               \
            {                                                                                                   \
                newCapacity = 4;                                                                                \
            }                                                                                                   \
            while (newCapacity <= minCapacity)                                                                  \
            {                                                                                                   \
                newCapacity *= 2;                                                                               \
            }                                                                                                   \
            VAL *newPtr = (VAL *)IAllocator_Allocate(self->allocator, sizeof(VAL) * newCapacity);               \
            if (self->ptr != NULL)                                                                              \
            {                                                                                                   \
                memcpy(newPtr, self->ptr, self->capacity * sizeof(VAL));                                        \
                IAllocator_Free(self->allocator, self->ptr);                                                    \
            }                                                                                                   \
            for (size_t i = self->capacity; i < newCapacity; i++)                                               \
            {                                                                                                   \
                newPtr[i] = defaultItem;                                                                        \
            }                                                                                                   \
            self->ptr = newPtr;                                                                                 \
            self->capacity = newCapacity;                                                                       \
        }                                                                                                       \
    }                                                                                                           \
    static inline void List##VAL##_Add(List##VAL *self, VAL item)                                                     \
    {                                                                                                           \
        List##VAL##_EnsureArrayCapacity(self, self->count + 1);                                                     \
        self->ptr[self->count] = item;                                                                          \
        self->count++;                                                                                          \
    }                                                                                                           \
    static inline int64_t List##VAL##_IndexOf(const List##VAL *self, VAL item, List##VAL##EqlFunc eqlFunc)                \
    {                                                                                                           \
        for (size_t i = 0; i < self->count; i++)                                                                \
        {                                                                                                       \
            if (eqlFunc(self->ptr[i], item))                                                                    \
            {                                                                                                   \
                return (int64_t)i;                                                                              \
            }                                                                                                   \
        }                                                                                                       \
        return -1;                                                                                              \
    }                                                                                                           \
    static inline void List##VAL##_RemoveAtPullback(List##VAL *self, size_t atIndex)                                  \
    {                                                                                                           \
        if (atIndex >= self->count)                                                                             \
        {                                                                                                       \
            return;                                                                                             \
        }                                                                                                       \
        for (size_t i = atIndex; i < self->count - 1; i++)                                                      \
        {                                                                                                       \
            self->ptr[i] = self->ptr[i + 1];                                                                    \
        }                                                                                                       \
        self->count--;                                                                                          \
    }                                                                                                           \
    static inline void List##VAL##_RemoveAtSwap(List##VAL *self, size_t atIndex)                                      \
    {                                                                                                           \
        if (atIndex >= self->count)                                                                             \
        {                                                                                                       \
            return;                                                                                             \
        }                                                                                                       \
        if (atIndex < (int64_t)self->count - 1)                                                                 \
        {                                                                                                       \
            self->ptr[atIndex] = self->ptr[self->count - 1];                                                    \
        }                                                                                                       \
        self->count--;                                                                                          \
    }                                                                                                           \
    static inline bool List##VAL##_RemovePullback(List##VAL *self, VAL item, List##VAL##EqlFunc eqlFunc)                  \
    {                                                                                                           \
        int64_t index = List##VAL##_IndexOf(self, item, eqlFunc);                                                   \
        if (index == -1)                                                                                        \
        {                                                                                                       \
            return false;                                                                                       \
        }                                                                                                       \
        List##VAL##_RemoveAtPullback(self, (size_t)index);                                                          \
        return true;                                                                                            \
    }                                                                                                           \
    static inline bool List##VAL##_RemoveSwap(List##VAL *self, VAL item, List##VAL##EqlFunc eqlFunc)                      \
    {                                                                                                           \
        int64_t index = List##VAL##_IndexOf(self, item, eqlFunc);                                                   \
        if (index == -1)                                                                                        \
        {                                                                                                       \
            return false;                                                                                       \
        }                                                                                                       \
        List##VAL##_RemoveAtSwap(self, (size_t)index);                                                              \
        return true;                                                                                            \
    }                                                                                                           \
    static inline bool List##VAL##_InsertPushback(List##VAL *self, VAL item, int64_t atIndex)                         \
    {                                                                                                           \
        if (atIndex > self->count)                                                                              \
        {                                                                                                       \
            return false;                                                                                       \
        }                                                                                                       \
        List##VAL##_EnsureArrayCapacity(self, self->count + 1);                                                     \
                                                                                                                \
        for (int64_t i = (int64_t)self->count; i > atIndex; i--)                                                \
        {                                                                                                       \
            self->ptr[i] = self->ptr[i - 1];                                                                    \
        }                                                                                                       \
        self->ptr[atIndex] = item;                                                                              \
        self->count += 1;                                                                                       \
                                                                                                                \
        return true;                                                                                            \
    }                                                                                                           \
    static inline VAL *List##VAL##_InsertOverride(List##VAL *self, VAL item, int64_t atIndex)                         \
    {                                                                                                           \
        List##VAL##_EnsureArrayCapacity(self, atIndex + 1);                                                         \
                                                                                                                \
        self->ptr[atIndex] = item;                                                                              \
                                                                                                                \
        if (self->count <= atIndex)                                                                             \
        {                                                                                                       \
            self->count = atIndex + 1;                                                                          \
        }                                                                                                       \
        return &self->ptr[atIndex];                                                                             \
    }                                                                                                           \
    static inline void List##VAL##_Clear(List##VAL *self)                                                             \
    {                                                                                                           \
        self->count = 0;                                                                                        \
    }                                                                                                           \
    static inline VAL List##VAL##_Get(List##VAL *self, size_t index)                                                  \
    {                                                                                                           \
        assert(index < self->count);                                                                            \
        return self->ptr[index];                                                                                \
    }                                                                                                           \
    static inline VAL *List##VAL##_GetPtr(List##VAL *self, size_t index)                                              \
    {                                                                                                           \
        assert(index < self->count);                                                                            \
        return &self->ptr[index];                                                                               \
    }                                                                                                           \
    static inline const VAL *List##VAL##_GetConstPtr(const List##VAL *self, size_t index)                             \
    {                                                                                                           \
        assert(index < self->count);                                                                            \
        return &self->ptr[index];                                                                               \
    }                                                                                                           \
    static inline VAL List##VAL##_Pop(List##VAL *self)                                                                \
    {                                                                                                           \
        assert(self->count > 0);                                                                                \
        VAL result = self->ptr[self->count - 1];                                                                \
        self->count--;                                                                                          \
        return result;                                                                                          \
    }                                                                                                           \
    static inline void List##VAL##_Deinit(List##VAL *self)                                                            \
    {                                                                                                           \
        if (self->ptr != NULL)                                                                                  \
        {                                                                                                       \
            IAllocator_Free(self->allocator, self->ptr);                                                        \
            self->ptr = NULL;                                                                                   \
            self->count = 0;                                                                                    \
            self->capacity = 0;                                                                                 \
            self->allocator = (IAllocator){};                                                                   \
        }                                                                                                       \
    }


typedef void *voidptr;

DEF_LIST(voidptr)