#ifndef ddbHistoryContainer_h
#define ddbHistoryContainer_h

// Includes

// Begin local includes
#include <ddbHistory.h>
#include <resHistoryContainerShortcut.h>
#include <resHistoryContainer.h>

// Class definition

class ddbHistoryContainer
{
public:

    ddbHistoryContainer(resHistoryContainerShortcut sc);

    ddbHistory get(int index) const;
    void append(const ddbHistory&);

    int size() const;
    void flush() const;
    void release(int index) const;
    void release() const;
    void presize(int size);

    resHistoryContainerShortcut Shortcut() const { return shortcut; }
private:
    resHistoryContainerShortcut shortcut;
};

#endif