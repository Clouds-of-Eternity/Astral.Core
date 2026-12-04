#pragma once

#include "Linxc.h"
#include "Allocators.hpp"
#include "option.hpp"

namespace collections
{
    template<typename T>
    struct Array
    {
        def_delegate(EqlFunc, bool, T, T);

        IAllocator allocator;
        T *data;
        usize length;

        Array()
        {
            this->allocator = IAllocator{};
            this->data = NULL;
            this->length = 0;
        }
        Array(IAllocator allocator)
        {
            this->allocator = allocator;
            this->data = NULL;
            this->length = 0;
        }
        Array(IAllocator allocator, usize itemsCount)
        {
            this->allocator = allocator;
            if (itemsCount == 0)
            {
                this->data = NULL;
            }
            else this->data = (T*)allocator.Allocate(sizeof(T) * itemsCount);
            this->length = itemsCount;
        }
        Array(IAllocator allocator, T *data, usize itemsCount)
        {
            this->allocator = allocator;
            this->data = data;
            this->length = itemsCount;
        }
        Array(T *data, usize itemsCount)
        {
            this->allocator = IAllocator{};
            this->data = data;
            this->length = itemsCount;
        }
        
        inline T& operator[](usize index)
        {
            assert(index < length);
            return data[index];
        }
        inline const T& operator[](usize index) const
        {
            assert(index < length);
            return data[index];
        }
        void deinit()
        {
            if (data != NULL && allocator.allocFunction != NULL)
            {
                allocator.FREEPTR(data);
            }
        }
        option<usize> Contains(T value, EqlFunc eqlFunc)
        {
            for (usize i = 0; i < length; i++)
            {
                if (eqlFunc(this->data[i], value))
                {
                    return option<usize>(i);
                }
            }
            return option<usize>();
        }
        Array<T> Clone(IAllocator allocator) const
        {
            Array<T> result = Array<T>(allocator, this->length);
            for (usize i = 0; i < length; i++)
            {
                result.data[i] = this->data[i];
            }
            return result;
        }
        Array<T> CloneAdd(IAllocator allocator, Array<T> other) const
        {
            Array<T> result = Array<T>(allocator, this->length + other.length);
            for (usize i = 0; i < length; i++)
            {
                result.data[i] = this->data[i];
            }
            for (usize i = 0; i < other.length; i++)
            {
                result.data[i + this->length] = other.data[i];
            }
            return result;
        }
    };
}