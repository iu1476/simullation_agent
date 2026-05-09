#ifndef shpAnalyticRigidSurfaceData_h
#define shpAnalyticRigidSurfaceData_h

// Begin Local includes
#include <shpEnums.h>
#include <g3dPoint.h>
#include <cowArrayCOW.h>
#include <QString>

#include <clsxoList.h>
#include <clsUid.h>

class g3dVector;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class shpSuppDataPair
{
public:
    shpSuppDataPair(const g3dPoint&, shpSuppDataPairEnm);
    shpSuppDataPair();
    ~shpSuppDataPair();

    // needed for dynamic casting and repository
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public: // Database interface
    shpSuppDataPair(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW*);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    // data member
    g3dPoint             value;
    shpSuppDataPairEnm   dataType;

private:
    clsUid m_ClsUid;
};

COWCOW_DECL(shpSuppDataPair);

CLSxoLIST_ITER_DECL(shpSuppDataPair, shpSuppDataPairList);

class shpAnalyticRigidSurfaceData
{
public:

    shpAnalyticRigidSurfaceData();
    shpAnalyticRigidSurfaceData(shpAnalyticRigidSurfEnm type);
    ~shpAnalyticRigidSurfaceData();

    // Class methods
    int MeshIndex()     const { return meshIndex; }
    int ClassIndex()    const { return classIndex; }
    int ElementIndex()  const { return elemIndex; }
    const QString& ConstGetSurfaceName() const { return surfaceName; }
    shpAnalyticRigidSurfEnm  ConstGetSurfaceType() const { return surfaceType; }
    const g3dVector& ConstGetLocalCoordDef(int index) const { return localCoordDef.ConstGet(index); }
    const g3dListVector& ConstGetLocalCoordData() const { return localCoordDef; }
    const shpSuppDataPairList& ConstGetDataPairList() const { return  dataPairList; }
    shpSuppDataPairList& GetDataPairList() { return dataPairList; }

    void SetMeshIndex(int val) { meshIndex = val; }
    void SetClassIndex(int val) { classIndex = val; }
    void SetElementIndex(int val) { elemIndex = val; }
    void SetSurfaceName(QString& val) { surfaceName = val; }
    void SetLocalCoordDef(int index, const g3dVector& val) { localCoordDef.Get(index) = val; }
    virtual shpAnalyticRigidSurfaceData* Copy() const;
public: // Database interface
    shpAnalyticRigidSurfaceData(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    // needed for dynamic casting and repository
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:

    // Data member
    int meshIndex; // 8, 2
    int classIndex; // 12, 3
    int elemIndex; // 16, 4
    QString surfaceName; // 24
    shpAnalyticRigidSurfEnm surfaceType; // 40, 10
    g3dListVector localCoordDef; // 48
    shpSuppDataPairList dataPairList; // 96

    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(shpAnalyticRigidSurfaceData, cowVirtual);

#endif // shpAnalyticRigidSurfaceData