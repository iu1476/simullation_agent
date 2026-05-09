#ifndef ddbUserData_h
#define ddbUserData_h

// Begin local includes

#include <ddbUserXYDataContainer.h>
#include <ddbAnnotationContainer.h>
#include <uddUserDataShortcut.h>

// Forward declarations

// Class definition

class ddbUserData
{
  public:
    ddbUserData(uddUserDataShortcut);
   ~ddbUserData();

    ddbUserXYDataContainer userXYData();
    ddbAnnotationContainer annotation();

    uddUserDataShortcut Shortcut() const { return shortcut; }

  private:

    uddUserDataShortcut shortcut;
};

// Define class handler
COWCOW_DECL(ddbUserData);

#endif 
