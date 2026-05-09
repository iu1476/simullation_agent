#ifndef ddbResult_h
#define ddbResult_h

// Begin local includes

#include <ddbStepContainer.h>
#include <resResultShortcut.h>

// Forward declarations
class ddbDdbStep;
class odiKModel;

// Class definition

class ddbResult
{
public:
    ddbResult(resResultShortcut);

    ddbStepContainer step();
    ddbStep step(const QString&);
    ddbStep Step(ddbDdbStep&);

    resResultShortcut Shortcut() const { return shortcut; }

private:

    resResultShortcut shortcut;
};

// Define class handler
COWCOW_DECL(ddbResult);

#endif