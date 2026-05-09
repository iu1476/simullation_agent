/*   -*- mode: c++ -*-   */
#ifndef kprCBuckleStep_h
#define kprCBuckleStep_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kprCBuckleStep.h
//
// Description:  BuckleStep procedure class definition.
//

// Includes

// Begin local includes
#include <BasicConstants.h>

#include <kprCAnalysisStep.h>

#include <typTypeTag.h>

#include <clsUid.h>

#ifdef SAM_FOR_GCH
#include <climits>
#endif

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Class definition

class kprCBuckleStep: public kprCAnalysisStep
{
  public:

    kprCBuckleStep();
    virtual kprCStep* Copy() const;

    // Services

    virtual bool AllowLoadCases() const;
    virtual bool Perturbation() const;
    virtual typTypeTag ProcedureType() const;
    virtual bool Explicit() const;
    virtual double TimePeriod() const;
    virtual NlgeomEnm Nlgeom() const;
    virtual void AssertValid() const;  // Consistency checking
    virtual bool Nonmechanical() const;
    virtual kprCStep::ResponseEnm Response() const;
    virtual bool IsAdiabatic() const;

    // Data members

    int numEigen;
    double maxEigen;
    int vectors;
    int maxIterations;  // 60
    EigensolverEnm eigensolver;
    double minEigen;
    int blockSize;
    int maxBlocks;
    double timePeriod;

    clsUid m_ClsUid;

    // Static data members

    static inline int maxIterationsDef();
    static inline double maxEigenDef();
    static inline int numEigenDef();
    static inline int vectorsDef();
    static inline EigensolverEnm eigensolverDef();
    static inline double minEigenDef();
    static inline int blockSizeDef();
    static inline int maxBlocksDef();
    static inline double timePeriodDef();

    static const char* constructorCmd();
    static const char* buckleCmd();
    static const char* numEigenCmd();
    static const char* maxEigenCmd();
    static const char* vectorsCmd();
    static const char* maxIterationsCmd();
    static const char* eigensolverCmd();
    static const char* minEigenCmd();
    static const char* blockSizeCmd();
    static const char* maxBlocksCmd();

    // Static member functions

    static int VectorsDef(int numberEigenvalues);

    // Database interface
    kprCBuckleStep(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
};

inline int kprCBuckleStep::maxIterationsDef() {
    return 30;
}
inline double kprCBuckleStep::maxEigenDef() {
    return DBL_MAX;
}
inline int kprCBuckleStep::numEigenDef() {
    return 0;
}
inline int kprCBuckleStep::vectorsDef() {
    return 0;
}
inline kprCStep::EigensolverEnm kprCBuckleStep::eigensolverDef() {
    return kprCStep::SUBSPACE;
}
inline double kprCBuckleStep::minEigenDef() {
    return DBL_MIN;
}
inline int kprCBuckleStep::blockSizeDef() {
    return INT_MAX;
}
inline int kprCBuckleStep::maxBlocksDef() {
    return INT_MAX;
}
inline double kprCBuckleStep::timePeriodDef() {
    return 0.0;
}

#endif /* kprCBuckleStep_h */
