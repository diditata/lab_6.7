#pragma once

template <class T>
class Predicate
{
public:
    virtual bool operator()(T x) = 0;
};

template <class T>
class Positive : public Predicate<T>
{
public:
    virtual bool operator()(T x)
    {
        return x > 0;
    }
};

template <class T>
class Negative : public Predicate<T>
{
public:
    virtual bool operator()(T x)
    {
        return x < 0;
    }
};

template <class T>
class Zero : public Predicate<T>
{
public:
    virtual bool operator()(T x)
    {
        T zero = T();
        return x == zero;
    }
};

// пошук мінімального елемента
template <class T>
T* min_element(T* begin, T* end)
{
    if (begin == end)
        return end;

    T* min = begin;

    for (T* it = begin; it < end; it++)
    {
        if (*it < *min)
            min = it;
    }

    return min;
}

// пошук мінімального елемента, який задовольняє умові
template <class T>
T* min_element_if(T* begin, T* end, Predicate<T>& p)
{
    T* min = end;

    for (T* it = begin; it < end; it++)
    {
        if (p(*it))
        {
            if (min == end || *it < *min)
                min = it;
        }
    }

    return min;
}