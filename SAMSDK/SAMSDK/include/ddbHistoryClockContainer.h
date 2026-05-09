#ifndef ddbHistoryClockContainer_h
#define ddbHistoryClockContainer_h

#include <ddbHistoryClock.h>
#include <resHistoryClockContShortcut.h>
#include <resHistoryClockContainer.h>

// Class definition

class ddbHistoryClockContainer
{
public:

    ddbHistoryClockContainer(resHistoryClockContainerShortcut sc);

    ddbHistoryClock get(int) const;
    void append(const ddbHistoryClock&);

    int size() const;
    void flush() const;
    void release(int index) const;
    void release() const;
    void presize(int size);

    resHistoryClockContainerShortcut Shortcut() const { return shortcut; }
private:
    resHistoryClockContainerShortcut shortcut;
};

#endif