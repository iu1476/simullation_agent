/* -*- mode: c++ -*- */
#ifndef kprCRestart_h
#define kprCRestart_h


// Includes

// Begin local includes
//#include <const char*.h>

#include <cowCOW.h>
#include <typTypeTag.h>

#include <clsUid.h>
#include <clsIntCOW.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Class definition

class kprCRestart 
{
  public:

    kprCRestart();
   ~kprCRestart();

    virtual kprCRestart* Copy() const = 0;

    //  Methods

    virtual void AssertValid() const = 0;      // Consistency checking
    virtual bool Explicit() const = 0;
    virtual bool Standard() const = 0;
    virtual bool Flow() const = 0;

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Data members

    bool overlay;

    // Command strings for data members

    static inline bool overlayDef();

    static const char* constructorCmd(); // Name of the constructor
    static const char* restartCmd();
    static const char* overlayCmd();

    // DDB persistence
    kprCRestart( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    static void CowDtor( clsIntCOW* cow );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};

COWCOW2_DECL(kprCRestart, cowVirtual)


// Standard Restart class definiton

class kprCStandardRestart: public kprCRestart
{
  public:

    kprCStandardRestart();
   ~kprCStandardRestart();

    virtual kprCRestart* Copy() const ;
    virtual void AssertValid()  const;
    virtual bool Explicit() const { return false; }
    virtual bool Standard() const { return true; }
    virtual bool Flow() const { return false; }

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Data member

    int frequency;
    int numberIntervals;
    bool timeMarks;

    // Command strings for data members

    static inline int frequencyDef();
    static const char* frequencyCmd();
    static inline bool timeMarksDef();
    static const char* timeMarksCmd();
    static inline int numberIntervalsDef();
    static const char* numberIntervalsCmd();

    kprCStandardRestart( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};


// Explicit Restart class definition

class kprCExplicitRestart: public kprCRestart
{
  public:

    kprCExplicitRestart();
   ~kprCExplicitRestart();

    virtual kprCRestart* Copy() const;
    virtual void AssertValid()  const;
    virtual bool Explicit() const { return true; }
    virtual bool Standard() const { return false; }
    virtual bool Flow() const { return false; }

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Data members

    int numberIntervals;
    bool timeMarks;

    // Static data members

    static inline int numberIntervalsDef();
    static inline bool timeMarksDef();

    static const char* numberIntervalsCmd();
    static const char* timeMarksCmd();

    // DDB persistence
    kprCExplicitRestart( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};

// Flow Restart class definiton

class kprCFlowRestart: public kprCRestart
{
  public:

    kprCFlowRestart();
   ~kprCFlowRestart();

    virtual kprCRestart* Copy() const ;
    virtual void AssertValid()  const;
    virtual bool Explicit() const { return false; }
    virtual bool Standard() const { return false; }
    virtual bool Flow() const { return true; }

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Data member

    int frequency;
    int numberIntervals;

    // Command strings for data members

    static inline int frequencyDef();
    static inline int numberIntervalsDef();

    static const char* frequencyCmd();
    static const char* numberIntervalsCmd();

    kprCFlowRestart( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};


inline bool kprCRestart::overlayDef() {
    return false;
}
inline int kprCStandardRestart::frequencyDef() {
    return 0;
}
inline int kprCStandardRestart::numberIntervalsDef() {
    return 0;
}
inline bool kprCStandardRestart::timeMarksDef() {
    return false;
}
inline int kprCExplicitRestart::numberIntervalsDef() {
    return 1;
}
inline bool kprCExplicitRestart::timeMarksDef() {
    return false;
}
inline int kprCFlowRestart::frequencyDef() {
    return 0;
}
inline int kprCFlowRestart::numberIntervalsDef() {
    return 0;
}

#endif
