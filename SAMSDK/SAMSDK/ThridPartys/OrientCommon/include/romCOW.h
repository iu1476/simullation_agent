/* -*- mode: c++ -*- */
#ifndef romCOW_h
#define romCOW_h

// Begin local includes
#include <romCountedHld.h>
#include <romCopy.h>

// This is the COW, Copy-On-Write agent template. It is manages a value
// of the parameter class with selected romCopy strategies.
//
template <class Type, class Dup> class romCOW
{

    friend class romHistoryEntry;

public:
    // This constructor constructs a COW by *COPYING* a value.
    //
    romCOW(const Type& copy_me);

    // This constructor constructs a COW by *ADOPTING* a value.
    // The typical usage will be
    //        romCOW<type>(new type()).
    // This constructor is important because it avoids the copy of the
    // object passed in; however, it should be used with caution
    // because the romCOW *ADOPTS* (i.e. *DELETES*) the object
    // pointed to by the pointer passed in.
    romCOW(Type* adopt_me);

    // This assignment operator changes the value of the cow by
    // *ADOPTING*  the pointer passed in.
    // The typical usage will be
    //        romCOW<type> t = new type();
    //         -or-
    //        romCOW<type> t = 0;
    // This assignment is important because it avoids the copy of the
    // object on the right hand side. however, it should be used with
    // caution because the romCOW *ADOPTS* (i.e. *DELETES*) the
    // object on the right hand side.
    inline romCOW<Type, Dup>& operator=(Type* adopt_me);

    // The ConstGet method returns a const reference to the current value.
    //
    inline const Type& ConstGet() const;

    // The Get method returns a mutable reference to the current value.
    // It ensures that the target object is held only by this reference.
    // If necessary, it creates a new copy of the current value by assigning
    // its value to itself.
    //
    Type& Get();

    // HasValue() is provided to check whether the held pointer is
    // valid, i.e., non-zero.
    //
    inline bool HasValue() const;

    // IsNull() is the complement of HasValue()
    //
    inline bool IsNull() const;

    // Identical() returns true if and only if the held pointer is
    // equivalent to the passed in cow's held pointer
    inline bool Identical(const romCOW<Type, Dup>& other) const;

protected:
    void LowerReference();
    void ZeroReference();

    romCountedHld<Type> valuePtr;

};


// This assignment operator changes the value of the cow by
// *ADOPTING*  the pointer passed in.
// The typical usage will be
//        romCOW<type> t = new type();
//         -or-
//        romCOW<type> t = 0;
// This assignment is important because it avoids the copy of the
// object on the right hand side. however, it should be used with
// caution because the romCOW *ADOPTS* (i.e. *DELETES*) the
// object on the right hand side.
//
template <class Type, class Dup>
inline romCOW<Type, Dup>&
romCOW<Type, Dup>::operator=(Type* adopt_me)
{
    valuePtr = adopt_me;

    return *this;
}

// The ConstGet method returns a const reference to the current value.
//
template <class Type, class Dup>
inline const Type&
romCOW<Type, Dup>::ConstGet() const
{
    return valuePtr.GetRef();
}


// HasValue() is provided to check whether the held pointer is
// valid, i.e., non-zero.
//
template <class Type, class Dup>
inline bool
romCOW<Type, Dup>::HasValue() const
{
    return valuePtr.HasValue();
}

// IsNull() is the complement of HasValue()
//
template <class Type, class Dup>
inline bool
romCOW<Type, Dup>::IsNull() const
{
    return valuePtr.IsNull();
}

// Identical() returns true if and only if the held pointer is
// equivalent to the passed in cow's held pointer
template <class Type, class Dup>
inline bool
romCOW<Type, Dup>::Identical(const romCOW<Type, Dup>& other) const
{
    return bool(valuePtr.GetPtr() == other.valuePtr.GetPtr());
}

// Lower reference count for this cow.
template <class Type, class Dup>
inline void romCOW<Type, Dup>::LowerReference()
{
    valuePtr.LowerReference();
}

// Fix up for deletion cow.
template <class Type, class Dup>
inline void romCOW<Type, Dup>::ZeroReference()
{
    valuePtr.ZeroReference();
}


// The ROM_COW2_DECL macro will instantiate a romCountedHld, romCopy, 
// and a romCOW class, respectively, as <typ>Ptr, <Type>Dup and <Type>COW.

#define ROMCOW2_DECL(Type,Copy) \
typedef romCountedHld<Type> Type ## Hld; \
typedef Copy<Type> Type ## Dup; \
typedef romCOW<Type,Type ## Dup> Type ## COW;

// The ROM_COW_DECL macro takes only a Type argument and selects romDirect 
// as the Copy type.
#define ROMCOW_DECL(Type) ROMCOW2_DECL(Type,romDirect)

// The ROM_COW2_IMPL and ROM_COW_IMPL macros go into the implementation
// file were you want the template to generate object code. Use the
// form which matches the way you defined the generated class.
#define ROMCOW2_IMPL(Type,Copy) \
template class romCountedHld<Type>; \
template class Copy<Type>; \
template class romCOW<Type,Type ## Dup>;

#define ROMCOW_IMPL(Type) ROMCOW2_IMPL(Type,romDirect)


#endif // romROM_h