#ifndef kfdCH5MeshRegionData_h
#define kfdCH5MeshRegionData_h

#include <cowCOW.h>
#include <clsIntCOW.h>
#include <clsxp1DArrayInt.h>
#include <clsxpListString.h>
#include <clsxp2DArrayDouble.h>

// Forward declarations
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

class kfdCH5MeshRegionData
{
public:
	kfdCH5MeshRegionData();
	virtual ~kfdCH5MeshRegionData();

	kfdCH5MeshRegionData* Copy();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    static const char* constructorCmd();
    static const char* h5FileNameCmd();
    static const char* variableLabelCmd();
    static const char* stepNameCmd();
    static const char* frameIndexCmd();
    //static const char* xyzPointDataCmd();
    


    // DDB persistence
    kfdCH5MeshRegionData(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    // To allow this to inherit from kfdCField and
    // still be the object held by the container instead of the base class.
    static void CowDtor(clsIntCOW* cow);

    // Data members

//private:
    QString h5FileName; // 16, 2; 24, 3
    QString variableLabel;
    QString stepName;
    int frameIndex;
    //clsxp2DArrayDouble xyzPointData;
    clsUid m_ClsUid;

};

COWCOW2_DECL(kfdCH5MeshRegionData, cowDirect);


#endif // !kfdCH5MeshRegionData_h
