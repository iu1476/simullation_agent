#ifndef resHistoryClock_h
#define resHistoryClock_h

// Begin local includes
#include <clsArrayFloat.h>
#include <clsIntCOW.h>
#include <cowArrayCOW.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class resHistoryClock
{
public:
     resHistoryClock();

     ~resHistoryClock();

     void ResetClockCount();
     void IncrementClockCount() { histcount++; }
     
     bool CheckClockValueCount(int count);

     void AppendHistory();

     void AppendTimeData(float* time, int size);

     void AppendTimeValueNoBuffer(float time);
     void AppendTimeValueNoBuffer(double time);

     void AppendTimeValueNoBufferSeq(float time);
     void AppendTimeValueNoBufferSeq(double time);

     void ReplaceLastTimeValue(float time);
     void ReplaceLastTimeValue(double time);
     
     void SetTime(clsArrayFloat time);

     clsArrayFloat& GetTimeArray();

     const clsArrayFloat& ConstGetTimeArray() const;

     int GetValueCount() const;

     int GetNumHistory() const;

     virtual resHistoryClock* Copy() const;

     virtual typTypeTag DynTypeId() const;
     static typTypeTag TypeId();

public: // Database interface
    resHistoryClock(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

private:
     // Running total of number of history data written so far for 
     // the current frame.  Must match numHistory when ResetClockCount is 
     // called - only used with non-buffered history output
     int histcount; // 8, 2
     // Number of time values written so far.  Every history object that
     // has data appended in this frame must have a count that matches this
     // value.
     int valuecount; // 12, 3
     clsArrayFloat timeArray; // 16
     // Total number of history objects associated with this clock
     int numHistory; // 80, 20
     
     clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(resHistoryClock, cowVirtual);

#endif // #ifndef resHistoryClock_h



