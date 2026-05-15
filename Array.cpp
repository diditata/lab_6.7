#include "Array.h"
#include <stdexcept>
using namespace std;

Array::Array(const size_type& n)
throw(bad_alloc, invalid_argument)
{
    if (n == 0) throw invalid_argument("Invalid size");

    First = 0;
    Count = Size = n;
    elems = new value_type[Size];

    for (UINT i = 0; i < Size; i++)
        elems[i] = 0;
}

Array::Array(const Array& t) throw(bad_alloc)
    : Size(t.Size), Count(t.Count), First(t.First), elems(new value_type[Size])
{
    for (UINT i = 0; i < Size; ++i)
        elems[i] = t.elems[i];
}

Array::Array(const iterator first, const iterator last)
throw(bad_alloc, invalid_argument)
{
    throw invalid_argument("Not implemented");
}

Array::Array(const size_type first, const size_type last)
throw(bad_alloc, invalid_argument)
{
    throw invalid_argument("Not implemented");
}

Array::~Array()
{
    delete[] elems;
}

Array& Array::operator=(const Array& t)
{
    Array tmp(t);
    swap(tmp);
    return *this;
}

void Array::push_back(const value_type& v)
{
    if (Count == Size)
        resize(Size * 2);

    elems[Count++] = v;
}

void Array::pop_back()
{
    if (Count > 0)
        Count--;
}

void Array::assign(const value_type& v)
{
    for (size_type i = 0; i < Count; i++)
        elems[i] = v;
}

Array::reference Array::operator[](size_type index) throw(out_of_range)
{
    if (index < Count)
        return elems[index];
    throw out_of_range("Index out of range");
}

Array::const_reference Array::operator[](size_type index) const throw(out_of_range)
{
    if (index < Count)
        return elems[index];
    throw out_of_range("Index out of range");
}

void Array::resize(size_type newsize) throw(bad_alloc)
{
    if (newsize > Size)
    {
        value_type* data = new value_type[newsize];

        for (size_type i = 0; i < Count; i++)
            data[i] = elems[i];

        delete[] elems;
        elems = data;
        Size = newsize;
    }
}

void Array::swap(Array& other)
{
    std::swap(elems, other.elems);
    std::swap(Size, other.Size);
    std::swap(Count, other.Count);
}

Array::size_type Array::size() const { return Count; }
Array::size_type Array::capacity() const { return Size; }
bool Array::empty() const { return Count == 0; }

ostream& operator<<(ostream& out, const Array& a)
{
    for (size_t i = 0; i < a.Count; i++)
        out << a[i] << " ";
    out << endl;
    return out;
}