#ifndef EPC_VECTOR_H
#define EPC_VECTOR_H

#include <cstdlib>
#include <cstddef>
#include <memory>
#include <utility>


namespace epc
{
    template<typename T, size_t N>
    class vector
    {
    public:
        vector () noexcept: _data(_buffer), _size(0)
        {}

        vector (const vector& other)
        {
            if (other.is_short())
            {
                _data = _buffer;
            }
            else
            {
                _data = static_cast<std::byte*>(aligned_alloc(alignof(T), other._capacity * sizeof(T)));
                _capacity = other._capacity;
            }

            _size = other._size;

            for (size_t i = 0; i < _size; i++)
                new(data() + i) T(other[i]);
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

        vector (vector&& other): _data(_buffer), _size(0)
        {
            swap(other);
        }

        vector& operator= (vector&& other)
        {
            if (this != &other)
            {
                clear();
                swap(other);

                other._data = other._buffer;
                other._size = 0;
            }

            return *this;
        }

        ~vector ()
        {
            clear();

            if (!is_short())
                delete[] _data;
        }

        T* data ()
        {
            return reinterpret_cast<T*>(_data);
        }

        const T* data () const
        {
            return reinterpret_cast<T*>(_data);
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
            emplace_back(value);
        }

        void push_back (T&& value)
        {
            emplace_back(std::move(value));
        }

        template<typename... Ts>
        void emplace_back (Ts&& ...values)
        {
            if (is_short() && _size == N)
            {
                reserve(2 * N);
            }
            else if (!is_short() && _size == _capacity)
            {
                reserve(2 * _capacity);
            }

            new(data() + _size) T(std::forward<Ts>(values)...);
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
            if (capacity <= this->capacity())
                return;

            auto tmp_data = static_cast<std::byte*>(aligned_alloc(alignof(T), capacity * sizeof(T)));
            auto tmp_data_t = reinterpret_cast<T*>(tmp_data);
            T* data_t = nullptr;

            for (size_t i = 0; i < _size; i++)
            {
                data_t = data() + i;

                new(tmp_data_t + i) T(std::move(*data_t));
                std::destroy_at(data_t);
            }

            if (!is_short())
                delete[] _data;

            _data = tmp_data;
            _capacity = capacity;
        }

        size_t capacity () const
        {
            return is_short() ? N : _capacity;
        }


        size_t size () const
        {
            return _size;
        }

        void swap (vector& other)
        {
            if (is_short() && other.is_short())
            {
                vector& s_vec = _size < other._size ? *this : other;
                vector& b_vec = _size < other._size ? other : *this;

                size_t i = 0;

                for (; i < s_vec._size; i++)
                    std::swap(s_vec[i], b_vec[i]);

                for (; i < b_vec._size; i++)
                {
                    new(&s_vec[i]) T(std::move(b_vec[i]));
                    std::destroy_at(&s_vec[i]);
                }

                std::swap(_size, other._size);
            }
            else if (!is_short() && !other.is_short())
            {
                std::swap(_data, other._data);
                std::swap(_size, other._size);
                std::swap(_capacity, other._capacity);
            }
            else
            {
                vector& s_vec = is_short() ? *this : other;
                vector& l_vec = is_short() ? other : *this;

                std::byte* tmp_l_vec_data = l_vec._data;
                size_t tmp_l_vec_capacity = l_vec._capacity;

                l_vec._data = l_vec._buffer;

                for (size_t i = 0; i < s_vec._size; i++)
                {
                    new(&l_vec[i]) T(std::move(s_vec[i]));
                    std::destroy_at(&s_vec[i]);
                }

                s_vec._data = tmp_l_vec_data;
                s_vec._capacity = tmp_l_vec_capacity;
                std::swap(s_vec._size, l_vec._size);
            }
        }

    private:
        bool is_short () const { return _data == _buffer; }

        std::byte* _data;
        size_t _size;
        union
        {
            alignas(T) std::byte _buffer[N * sizeof(T)];
            size_t _capacity;
        };
    };
}

#endif
