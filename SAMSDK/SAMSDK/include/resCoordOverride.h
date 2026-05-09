#ifndef resCoordOverride_h
#define resCoordOverride_h

//
// Begin local includes
//
#include <QString>
#include <odiKBaseInstanceShortcut.h>
#include <odiKAssemblyShortcut.h>
#include <cowArrayCOW.h>
#include <resTypes.h>
#include <resVectorFlt.h>

#include <ddrDdbContainer.h>

#include <typTypeTag.h>

#include <clsUid.h>

//
// Forward declarations
//
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
//
//

class resCoordOverride
{
public:
    resCoordOverride(const QString& name,
        const odiKBaseInstanceShortcut& partInst);

    resCoordOverride(const resCoordOverride& copy);

    virtual ~resCoordOverride();

    virtual void Allocate(resFieldDataFloat& coord) const;

    void SetCoordinates(const resFieldDataFloat& coord);

    virtual float GetCoord(int rowIndex, int compIndex) const;
    virtual const float* GetCoord(int rowIndex) const;

    virtual resVectorFlt  asVector() const;

    odiKBaseInstanceShortcut GetPartInstance() const { return partInstance; }
    virtual odiKAssemblyShortcut GetAssembly() const;

    QString GetName() const { return name; }

    virtual bool HasData() const;

    virtual void ImportCoords(ddrDdbContainer& ddbCont);

    virtual resCoordOverride* Copy() const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public: // Database interface
    resCoordOverride(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

protected:
    QString name; // 8, 1; 16, 2
    resFieldDataFloat coord; // 24
    resCoordOverride(const QString& name);

private:
    odiKBaseInstanceShortcut partInstance; // 40, 5

    clsUid m_ClsUid; // 72
};

COWARRAYCOW2_DECL(resCoordOverride, cowVirtual);

#endif