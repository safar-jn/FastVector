#ifndef EPC_VECTOR_H
#define EPC_VECTOR_H

#include <cstdlib>
#include <cstddef>
#include <memory>

namespace epc
{
    template <typename T>
    class vector
    {
        public:
            vector () noexcept: _capacity(0), _size(0), _storage(nullptr)
            {}

            vector (const vector& other): _capacity(other._capacity), _size(other._size), _storage(other._storage)
            {
                size_t copy_progress_size = 0;

                try
                {
                    if (_storage != nullptr)
                    {
                        _storage = static_cast<std::byte*>(aligned_alloc(alignof(T), _capacity * sizeof(T)));
                        reconstruct(other._storage, _storage, other._size, copy_progress_size);
                    }
                }
                catch (...)
                {
                    deconstruct(_storage, copy_progress_size);
                    throw;
                }
            }

            vector& operator= (const vector& other)
            {
                if (this != &other)
                {
                    vector _(other);
                    swap(_);
                }

                return *this;
            }

            ~vector ()
            {
                deconstruct(_storage, _size);
            }

            T* data ()
            {
                return reinterpret_cast<T*>(_storage);
            }

            const T* data () const
            {
                return reinterpret_cast<T*>(_storage);
            }

            T& operator[] (size_t i)
            {
                return *(data() + i);
            }

            const T& operator[] (size_t i) const
            {
                return *(data() + i);
            }

            void push_back (const T& value)
            {
                if (_size == _capacity)
                    reserve(2 * _capacity ?: 1);

                new (data() + _size) T(value);
                _size++;
            }

            void pop_back ()
            {
                _size--;
                std::destroy_at(data() + _size);
            }

            void clear ()
            {
                while (_size)
                    pop_back();
            }

            void reserve (size_t capacity)
            {
                if (capacity <= _capacity)
                    return;

                std::byte* tmp_storage = nullptr;
                size_t tmp_size = 0;

                try
                {
                    tmp_storage = static_cast<std::byte*>(aligned_alloc(alignof(T), capacity * sizeof(T)));

                    reconstruct(_storage, tmp_storage, _size, tmp_size);
                    deconstruct(_storage, _size);

                    _storage = tmp_storage;
                    _capacity = capacity;
                    _size = tmp_size;
                }
                catch (...)
                {
                    deconstruct(tmp_storage, tmp_size);
                    throw;
                }
            }

            size_t capacity () const
            {
                return _capacity;
            }

            size_t size () const
            {
                return _size;
            }

            void swap (vector& other) noexcept
            {
                std::swap(_capacity, other._capacity);
                std::swap(_size, other._size);
                std::swap(_storage, other._storage);
            }

        private:
            void reconstruct (std::byte* src, std::byte* dest, size_t src_size, size_t &dest_size)
            {
                T* src_t = reinterpret_cast<T*>(src);
                T* dest_t = reinterpret_cast<T*>(dest);

                for (; dest_size < src_size; dest_size++)
                    new (dest_t + dest_size) T(*(src_t + dest_size));
            }

            void deconstruct (std::byte* storage, size_t size)
            {
                T* storage_t = reinterpret_cast<T*>(storage);

                for (size_t i = 0; i < size; i++)
                    std::destroy_at(storage_t + i);

                delete[] storage;
            }

            size_t _capacity;
            size_t _size;
            std::byte* _storage;
    };
}

#endif
