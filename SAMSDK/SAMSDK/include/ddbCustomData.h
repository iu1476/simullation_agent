#ifndef ddbCustomData_h
#define ddbCustomData_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: ddb_CustomData.h
//
// Description:
//

// Begin local includes

#include <uddCustomDataShortcut.h>

// Forward declarations

// Class definition

class ddbCustomData
{
public:
    ddbCustomData(uddCustomDataShortcut);
    ~ddbCustomData();

    uddCustomDataShortcut Shortcut() const { return m_shortcut; }

private:

    uddCustomDataShortcut m_shortcut;
};

// Define class handler
COWCOW_DECL(ddbCustomData);

#endif 