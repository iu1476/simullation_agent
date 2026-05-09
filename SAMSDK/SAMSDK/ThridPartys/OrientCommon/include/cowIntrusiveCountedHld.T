// -*- Mode: C++ -*-
#ifndef cowIntrusiveCountedHld_T
#define cowIntrusiveCountedHld_T

// Begin local includes
#include <cowIntrusiveCountedHld.h>


template <class T>
cowIntrusiveCountedHld<T>::~cowIntrusiveCountedHld()
{
    if (count->Decrement()) {
        delete ref;
        delete count;
    }
}

template <class T>
cowIntrusiveCountedHld<T>::cowIntrusiveCountedHld()
    : count(new cowCounter),
      ref(NULL)
{
}

template <class T>
cowIntrusiveCountedHld<T>::cowIntrusiveCountedHld( T *ptr )
    : count(NULL),
      ref(ptr)
{
    if (ref && ref->GetCounter()) {
        count = ref->GetCounter();
        count->Increment();
    }
    else {
        count = new cowCounter;
        if (ref) ref->SetCounter(count);
    }
}

template <class T>
cowIntrusiveCountedHld<T>::cowIntrusiveCountedHld( const cowIntrusiveCountedHld &hld )
    : count( hld.count ),
      ref( hld.ref )
{
    count->Increment();

    // Do not remove this line. It is required when assigning from
    // reinterpret_casted cowCountedHlds and cowCOWs in the DDB code!
    if (ref) ref->SetCounter( count );
}

template <class T>
void cowIntrusiveCountedHld<T>::operator = ( cowIntrusiveCountedHld hld )
{
    Swap(hld);
}

template <class T>
void cowIntrusiveCountedHld<T>::Swap( cowIntrusiveCountedHld &hld )
{
    cowCounter *tmpcount = hld.count; hld.count = count; count = tmpcount;
    T *tmpref = hld.ref; hld.ref = ref; ref = tmpref;
}


#endif
