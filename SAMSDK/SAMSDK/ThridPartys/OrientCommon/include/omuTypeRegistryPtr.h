/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: omu_TypeRegistryPtr.h
// 
// Description:
//
//     A struct to use for the elements of the Python Type Registry
//
//
#ifndef omuTypeRegistryPtr_h
#define omuTypeRegistryPtr_h

//
// Includes
//

//
// Begin Local Includes
//

#include <cowBtree.h>
#include <cowBtreeUtils.h>
#include <QString>

class omuTypeRegistryCache;

class omuTypeRegistryPtr
{
    friend class omuTypeRegistryCache;
    
protected:
    omuTypeRegistryPtr(const QString typeName) {}

    virtual ~omuTypeRegistryPtr() {}
    
public:
    virtual QString GetTypeName() const = 0;
};

//
// Local Declarations
// 
typedef omuTypeRegistryPtr* pTypeRegistryPtr;


// Declare a cow_Btreetype to save the Python Type Object Pointers
COWBTREE_DECL(QString, pTypeRegistryPtr, cowBtreeString2TypePtr);


#endif // omu_TypeRegistryPtr_h
