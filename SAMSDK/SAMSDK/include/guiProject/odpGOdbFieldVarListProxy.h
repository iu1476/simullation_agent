/* -*- mode: c++ -*- */
#ifndef odpGOdbFieldVarListProxy_h
#define odpGOdbFieldVarListProxy_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <qryGProxy.h>
#include <odiCVariableDesc.h>

//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//

class odpGOdbFieldVarListProxy : public qryGProxy
{
public:
    odpGOdbFieldVarListProxy();

    ~odpGOdbFieldVarListProxy();

    // Access methods
    const odiCVariableDescList& GetFieldVariableDescList() const
    {
        return varDescList;
    };

    void UpdateFieldVariableDescList();

    void UpdateProxy(QString& vpName);

    void DetachProxy();

private:
    // Copy constructor and operators with no definitions:
    odpGOdbFieldVarListProxy(const odpGOdbFieldVarListProxy&);
    odpGOdbFieldVarListProxy& operator=(const odpGOdbFieldVarListProxy&);
    int operator==(const odpGOdbFieldVarListProxy&) const;
    int operator!=(const odpGOdbFieldVarListProxy&) const;


    odiCVariableDescList varDescList; // 360
};

#endif  // #ifdef odpGOdbFieldVarListProxy_h