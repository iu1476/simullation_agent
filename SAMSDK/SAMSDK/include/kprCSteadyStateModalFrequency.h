#ifndef kprCSteadyStateModalFrequency_h
#define kprCSteadyStateModalFrequency_h

// Begin local includes
#include <cowArrayCOW.h>
#include <clsxo1DArrayList.h>
#include <clsUid.h>
#include <clsIntCOW.h>

#include <typTypeTag.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class kprCSteadyStateModalFrequency
{
public:

    kprCSteadyStateModalFrequency();
    kprCSteadyStateModalFrequency* Copy() const;

    // Methods

    void AssertValid() const;

    // Data members

    double upper; // 8, 1
    double lower; // 16, 2
    int nPoints; // 24, 6
    double bias; // 32, 4

    clsUid m_ClsUid;

    // Static data members

    static inline int nPointsDef();
    static const int nPointsMin;
    static inline double biasDef();
    static inline double upperDef();
    static inline double lowerDef();

    static const char* upperCmd();
    static const char* lowerCmd();
    static const char* nPointsCmd();
    static const char* biasCmd();

    // Database interface
    kprCSteadyStateModalFrequency(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

};

CLSxo1DARRAYLIST_DECL(kprCSteadyStateModalFrequency, kprCSteadyStateModalFrequencyList)

COWARRAYCOW2_DECL(kprCSteadyStateModalFrequency, cowVirtual);


inline int kprCSteadyStateModalFrequency::nPointsDef() {
    return 20;
}
inline double kprCSteadyStateModalFrequency::biasDef() {
    return 3.0;
}
inline double kprCSteadyStateModalFrequency::upperDef() {
    return 0.0;
}
inline double kprCSteadyStateModalFrequency::lowerDef() {
    return 0.0;
}

#endif