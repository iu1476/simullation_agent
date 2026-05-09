#ifndef ddbHistoryClock_h
#define ddbHistoryClock_h

// Begin local includes
#include <resHistoryClockShortcut.h>
#include <clsArrayFloat.h>
#include <QString>

// Forward declarations
class ddbHistoryBuffer;

class ddbHistoryClock
{
public:
    ddbHistoryClock(const resHistoryClockShortcut& shortcut);

    void appendTimeValue(float time, ddbHistoryBuffer* buffer);
    void appendTimeValue(double time, ddbHistoryBuffer* buffer);
    void appendTimeValueNoBuffer(float time);
    void appendTimeValueNoBuffer(double time);
    void appendTimeValueNoBufferSeq(float time);
    void appendTimeValueNoBufferSeq(double time);

    void setTime(clsArrayFloat time);

    clsArrayFloat timeArray() const;

    int numHistory() const;

    resHistoryClockShortcut Shortcut() const { return shortcut; }

private:
    resHistoryClockShortcut shortcut;
};
COWCOW_DECL(ddbHistoryClock)

#endif