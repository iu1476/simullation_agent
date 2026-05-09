/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: omu_Fragment.h
// 
// Description:
//
//    Extendable Interface Object Fragment template. This template supports
//    the Extendable Interface Object template omu_ExtendableIntObj.
//    
//    An omu_Fragment is an omu_InterfaceObj object that dynamically binds a
//    set of methods and member access methods to its parent
//    omu_ExtendableIntObj.
//    
//    This binding is a promotes loose coupling of the modules, by allowing
//    allowing modules to dynamically add behaviors to the session object
//    with out a dependency of the session on the module.
//    
//    The design requires an instance of each omu_Fragment to register with
//    its parent. This is instance is used in a prototype pattern by the
//    interface object class.
//

#ifndef omuFragment_h
#define omuFragment_h

//
// Begin Local Includes
//
#include <omuExtendableIntObj.h>

//
// Class definition
//

template <class InterfaceObj>
class omuFragment : public omuInterfaceObj
{

public:
    virtual ~omuFragment();

protected:
    omuFragment(const omuShortcut& sc);
    omuFragment();
};

#endif  // omu_Fragment_h
