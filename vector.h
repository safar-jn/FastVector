#ifndef EPC_VECTOR_H
#define EPC_VECTOR_H

#include <cstdlib>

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
                try
                {
                    if (_storage != nullptr)
                    {
                        _storage = new T[_capacity];
                        std::copy(other._storage, other._storage + other._size, _storage);
                    }
                }
                catch (...)
                {
                    delete[] _storage;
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
                delete[] _storage;
            }

            T* data ()
            {
                return _storage;
            }

            const T* data () const
            {
                return _storage;
            }

            T& operator[] (size_t i)
            {
                return _storage[i];
            }

            const T& operator[] (size_t i) const
            {
                return _storage[i];
            }

            void push_back (const T& value)
            {
                if (_size == _capacity)
                    reserve(2 * _capacity ?: 1);

                _storage[_size] = value;
                _size++;
            }

            void pop_back ()
            {
                _size--;
            }

            void reserve (size_t capacity)
            {
                if (capacity <= _capacity)
                    return;

                T* tmp = nullptr;

                try
                {
                    tmp = new T[capacity];
                    std::copy(_storage, _storage + _size, tmp);

                    delete[] _storage;

                    _storage = tmp;
                    _capacity = capacity;
                }
                catch (...)
                {
                    delete[] tmp;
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
            size_t _capacity;
            size_t _size;
            T*     _storage;
    };
}

#endif
