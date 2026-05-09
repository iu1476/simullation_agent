#ifndef kamCBaselineCorrection_h
#define kamCBaselineCorrection_h
///////////////////////////////////////////////////////////////////////////////
// kamCBaselineCorrection
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <clsxp1DArrayListDouble.h>
#include <typTypeTag.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>


class kamCBaselineCorrection
{
public:
    kamCBaselineCorrection();
    // Methods
    void AssertValid() const;

    // Default methods
    static inline clsxp1DArrayListDouble intervalsDef();
    // command string methods
    static const char* intervalsCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kamCBaselineCorrection* Copy() const;

    // ODB database interface
    kamCBaselineCorrection(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    kamCBaselineCorrection* DeepCopy() const;
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    clsxp1DArrayListDouble intervals;

private:
    clsUid m_ClsUid; // ODB database id

};

COWARRAYCOW_DECL(kamCBaselineCorrection);

// Default methods implementation
inline clsxp1DArrayListDouble
kamCBaselineCorrection::intervalsDef()
{
    return clsxp1DArrayListDouble();
}

#endif // kamCBaselineCorrection_h
