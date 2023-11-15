#ifndef EPC_VECTOR_H
#define EPC_VECTOR_H

#include <cstdlib>

namespace epc
{
   template <typename T, size_t N>
   class vector
   {
      public:
         vector() noexcept { }

         vector(const vector&) { }
         vector& operator=(const vector&) { }

         vector(vector&&) { }
         vector& operator=(vector&&) { }

         ~vector() { }

         T* data() { }
         const T* data() const { }

         T& operator[](size_t) { }
         const T& operator[](size_t) const { }

         void push_back(const T&) { }
         void push_back(T&&) { }

         template <typename... Ts>
         void emplace_back(Ts&&...) { }

         void pop_back() { } 

         void clear() { }

         void reserve(size_t) { }

         size_t capacity() const { }
         size_t size() const { }

         void swap(vector&) { }
   };
}

#endif
