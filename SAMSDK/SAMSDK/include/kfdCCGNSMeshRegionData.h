#ifndef kfdCCGNSMeshRegionData_h
#define kfdCCGNSMeshRegionData_h

#include <cowCOW.h>
#include <clsIntCOW.h>
#include <clsxp1DArrayInt.h>
#include <clsxpListString.h>

// Forward declarations
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

class kfdCCGNSMeshRegionData
{
public:
	kfdCCGNSMeshRegionData();
	virtual ~kfdCCGNSMeshRegionData();

	kfdCCGNSMeshRegionData* Copy();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    static const char* constructorCmd();
    static const char* cgnsFileNameCmd();


    // DDB persistence
    kfdCCGNSMeshRegionData(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    // To allow this to inherit from kfdCField and
    // still be the object held by the container instead of the base class.
    static void CowDtor(clsIntCOW* cow);

    // Data members

//private:
    QString cgnsFileName; // 16, 2; 24, 3

    clsUid m_ClsUid;

};

COWCOW2_DECL(kfdCCGNSMeshRegionData, cowDirect);


#endif // !kfdCCGNSMeshRegionData_h
