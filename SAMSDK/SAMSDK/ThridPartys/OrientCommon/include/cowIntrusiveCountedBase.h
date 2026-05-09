// -*- Mode: C++ -*-
#ifndef cowIntrusiveCountedBase_h
#define cowIntrusiveCountedBase_h

// Forward declarations
class cowCounter;

// Begin local includes

// This class is intended to serve as a base for types T
// for which there will exist an intrusively ref counting
// smart pointer cow_IntrusiveCountedHld<T>.
class cowIntrusiveCountedBase
{
public:
    cowIntrusiveCountedBase()
        : m_counter(0) {}

    cowIntrusiveCountedBase( const cowIntrusiveCountedBase & )
        : m_counter(0) {}

    void operator = ( const cowIntrusiveCountedBase & ) 
        {}

    cowCounter *GetCounter() const {
        return m_counter; }

    void SetCounter( cowCounter *counter );

private:
    cowCounter *m_counter;
};

#endif
