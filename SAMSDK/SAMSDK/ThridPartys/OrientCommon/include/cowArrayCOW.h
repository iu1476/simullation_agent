#ifndef cowArrayCOW_h
#define cowArrayCOW_h

//
// Includes
//

// Begin local includes

#include <cowCOW.h>

template <class T, class Dup> 
class cowArrayCOW : public cowCOW<T,Dup>
{
public:
    // Default constructor sets the cow to 0
    // outlined cause used in an array -umn 3/11/97
    cowArrayCOW();

    // added dtor cause used in an array -umn 3/11/97
    ~cowArrayCOW();

    // This constructor constructs a COW by *COPYING* a value.
    inline cowArrayCOW(const T& copy_me);

    // This constructor constructs a COW by *ADOPTING* a value.
    inline cowArrayCOW(T* adopt_me);

    // This is the default assignment operator
    inline cowArrayCOW<T,Dup>& operator=(
	const cowArrayCOW<T,Dup>&);

    // This assignment operator changes the value of the cow by
    // *ADOPTING*  the pointer passed in.
    inline cowArrayCOW<T,Dup>& operator=(T* adopt_me);
};

template <class T, class Dup>
inline cowArrayCOW<T,Dup>::cowArrayCOW(const T &copy_me)
    : cowCOW<T,Dup>(copy_me)
{ }

template <class T, class Dup>
inline cowArrayCOW<T,Dup>::cowArrayCOW(T *adopt_me)
    : cowCOW<T,Dup>(adopt_me)
{ }

template <class T, class Dup>
inline cowArrayCOW<T,Dup>& 
cowArrayCOW<T,Dup>::operator=(const cowArrayCOW<T,Dup>& that)
{
    if (&that == this){
      return *this;
    }

    this->cowCOW<T,Dup>::operator=((cowCOW<T,Dup>&)that);
    return *this;
}

template <class T, class Dup>
inline cowArrayCOW<T,Dup>&  
cowArrayCOW<T,Dup>::operator=(T* adopt_me)
{
    this->cowCOW<T,Dup>::operator=(adopt_me);
    return *this;
}

// The cowCOW2_DECL macro will instantiate a cow_CountedHld, cow_Copy, 
// and a cowCOW class, respectively, as <typ>Ptr, <Type>Dup and <Type>COW.

#define COWARRAYCOW2_DECL(Type,Copy)\
typedef cowCountedHld<Type> Type ## Hld;\
typedef Copy<Type> Type ## Dup;\
typedef cowCOW<Type,Type ## Dup> Type ## bCOW;\
typedef cowArrayCOW<Type,Type ## Dup> Type ## COW;

// The cowArrayCOW_DECL macro takes only a Type argument and selects 
// cow_Direct as the Copy type.
#define COWARRAYCOW_DECL(Type) COWARRAYCOW2_DECL(Type, cowDirect)

// The cowCOW2_IMPL and cowCOW_IMPL macro go into the implementation
// file were you want the template to generated object code. Use the
// form which matches the way you defined the generated class.
#define COWARRAYCOW2_IMPL(Type,Copy)\
template class cowCountedHld<Type>;\
template struct Copy<Type>;\
template class cowCOW<Type,Type ## Dup>;\
template class cowArrayCOW<Type,Type ## Dup>;

#define COWARRAYCOW_IMPL(Type) COWARRAYCOW2_IMPL(Type,cowDirect)

#endif // cowArrayCOW_h
