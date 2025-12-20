#pragma once
#include "List.h"

template <class T>
class TMultistack
{
    TList<TList<T>> list;
public:
    TMultistack();
    TMultistack(const TMultistack& obj);
    TMultistack(TMultistack&& obj);
    ~TMultistack();

    int GetLen(); 
    int GetStackSize(int index); 
    void CreateStack(); 
    void Push(T value, int index); 
    T Pop(int index); 
    bool IsEmpty(); 
    bool IsStackEmpty(int index); 

    TMultistack& operator=(const TMultistack<T>& obj);
    TMultistack& operator=(TMultistack<T>&& obj);
    bool operator==(const TMultistack<T>& obj);
    bool operator!=(const TMultistack<T>& obj);

   
    TList<T>& GetStack(int index);
};

template<class T>
inline TMultistack<T>::TMultistack()
{
    CreateStack();
}

template<class T>
inline TMultistack<T>::TMultistack(const TMultistack& obj)
{
    list = obj.list;
}

template<class T>
inline TMultistack<T>::TMultistack(TMultistack&& obj)
{
    list = std::move(obj.list);
}

template<class T>
inline TMultistack<T>::~TMultistack()
{}

template<class T>
inline int TMultistack<T>::GetLen()
{
    return list.getSize();
}

template<class T>
inline int TMultistack<T>::GetStackSize(int index)
{
    if (index < 0 || index >= GetLen()) 
    {
        throw std::out_of_range("Invalid stack index");
    }
    return list[index].getSize();
}

template<class T>
inline void TMultistack<T>::CreateStack()
{
    TList<T> newStack;
    list.PushBack(newStack);
}

template<class T>
inline void TMultistack<T>::Push(T value, int index)
{
    if (index < 0 || index >= GetLen()) 
    {
        throw std::out_of_range("Invalid stack index");
    }
    list[index].PushBack(value);
}

template<class T>
inline T TMultistack<T>::Pop(int index)
{
    if (index < 0 || index >= GetLen()) 
    {
        throw std::out_of_range("Invalid stack index");
    }
    if (list[index].isEmpty()) 
    {
        throw std::out_of_range("Stack is empty");
    }
    return list[index].PopBack();
}

template<class T>
inline bool TMultistack<T>::IsEmpty()
{
    return list.isEmpty();
}

template<class T>
inline bool TMultistack<T>::IsStackEmpty(int index)
{
    if (index < 0 || index >= GetLen()) 
    {
        throw std::out_of_range("Invalid stack index");
    }
    return list[index].isEmpty();
}

template<class T>
inline TMultistack<T>& TMultistack<T>::operator=(const TMultistack<T>& obj)
{
    if (this != &obj) 
    {
        list = obj.list;
    }
    return *this;
}

template<class T>
inline TMultistack<T>& TMultistack<T>::operator=(TMultistack<T>&& obj)
{
    if (this != &obj) 
    {
        list = std::move(obj.list);
    }
    return *this;
}

template<class T>
inline bool TMultistack<T>::operator==(const TMultistack<T>& obj)
{
    return (list == obj.list);
}

template<class T>
inline bool TMultistack<T>::operator!=(const TMultistack<T>& obj)
{
    return !(*this == obj);
}

template<class T>
inline TList<T>& TMultistack<T>::GetStack(int index)
{
    if (index < 0 || index >= GetLen()) 
    {
        throw std::out_of_range("Invalid stack index");
    }
    return list[index];
}
