#ifndef ddbElementData_h
#define ddbElementData_h

// Begin local includes
#include <cowCOW.h>
#include <odiKElementDataShortcut.h>

// Forward declarations
class ddbElementClass;

class ddbElementData
{
public:
    ddbElementData(odiKElementDataShortcut shortcut);

    int numElements() const;
    int numClasses() const;

    ddbElementClass elementClass(int classIndex) const;

    unsigned int meshElementIndex(int userElementLabel) const;

    unsigned int classIndex(unsigned int meshElementIndex) const;
    unsigned int elementIndexInElementClass(unsigned int meshElementIndex) const;

    odiKElementDataShortcut Shortcut() const { return shortcut; }
private:
    odiKElementDataShortcut shortcut; // 
};

// Define class handler
COWCOW_DECL(ddbElementData);

#endif