/* -*- mode: c++ -*- */
#ifndef ddbBaseInstance_h
#define ddbBaseInstance_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <typTypeTag.h>
#include <odiKBaseInstanceShortcut.h>
#include <cowListFloat.h>

//
// SECTION: Forward Declarations
//

//
// SECTION: Class definition
//

class ddbBaseInstance
{
public:
    virtual  ~ddbBaseInstance();

    typTypeTag  DynTypeId() const { return  instanceTypeId; }

    odiKBaseInstanceShortcut Shortcut() const { return shortcut; }

    bool  IsPartInstance() const;
    bool  IsAssemblyInstance() const;
    const cowListFloat& transform() const;


protected:
    ddbBaseInstance(
        const odiKBaseInstanceShortcut& sc,
        typTypeTag instanceTypeId
    );

    // TypeId indicating type of instance
    typTypeTag  instanceTypeId; // 8, 2
    odiKBaseInstanceShortcut shortcut; // 16
};

#endif // ddbBaseInstance_h
