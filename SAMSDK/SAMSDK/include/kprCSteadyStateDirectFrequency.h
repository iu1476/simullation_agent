#ifndef kprCSteadyStateDirectFrequency_h
#define kprCSteadyStateDirectFrequency_h

// Begin local includes
#include <cowArrayCOW.h>
#include <clsxo1DArrayList.h>
#include <clsUid.h>
#include <typTypeTag.h>
#include <clsIntCOW.h>
#include <kprCAnalysisStep.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Class definition
class kprCSteadyStateDirectFrequency 
{
  public:

    kprCSteadyStateDirectFrequency();
    kprCSteadyStateDirectFrequency* Copy() const;

    // Methods

    void AssertValid() const;

    // Data members

    double upper;
    double lower;
    int nPoints;
    double bias;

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
    kprCSteadyStateDirectFrequency(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    //static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
};


CLSxo1DARRAYLIST_DECL(kprCSteadyStateDirectFrequency, kprCSteadyStateDirectFrequencyList);

COWARRAYCOW2_DECL(kprCSteadyStateDirectFrequency,cowVirtual);

inline int kprCSteadyStateDirectFrequency::nPointsDef() {
    return 20;
}
inline double kprCSteadyStateDirectFrequency::biasDef() {
    return 1.0;
}
inline double kprCSteadyStateDirectFrequency::upperDef() {
    return 0.0;
}
inline double kprCSteadyStateDirectFrequency::lowerDef() {
    return 0.0;
}
#endif
