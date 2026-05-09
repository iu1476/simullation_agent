#ifndef resNormalStep_h
#define resNormalStep_h

// Begin local includes
#include <cowCOW.h>
#include <utfResEnum.h>
#include <odiKElementClassShortcut.h>
#include <odiKBaseInstanceShortcut.h>
#include <rgnCSetDataShortcut.h>
#include <resFieldDescriptionContainer.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Forward declarations
template <class T> class ddrShortcut;
typedef ddrShortcut<resFieldDescription> resFieldDescriptionShortcut;

class resNormalStep
{
public:
    resNormalStep();
    resNormalStep(const resNormalStep& normalStep);

    int NumberNormal() const { return numNormal; }

    resFieldDescription& Normal(
        int key,
        resDataTypeEnm type,
        resOutputPositionEnm position,
        const odiKElementClassShortcut elemClass,
        const odiKBaseInstanceShortcut part,
        const rgnCSetDataShortcut set,
        const QString& varDescription,
        const cowListString& componentLabels,
        int partDim
    );

    resFieldDescription& normal(int key);
    resFieldDescriptionContainer& normal() { return normalMap; }

    const resFieldDescription& constNormal(int key) const;
    const resFieldDescriptionContainer& constNormal() const { return normalMap; }

    resFieldDescription& normal(
        resDataTypeEnm type,
        resOutputPositionEnm position,
        int locationIndex,
        const odiKElementClassShortcut elemClass,
        const odiKBaseInstanceShortcut part,
        const rgnCSetDataShortcut set,
        const QString& varLabel
    );

    const resFieldDescription& constNormal(resDataTypeEnm type,
        resOutputPositionEnm position,
        int locationIndex,
        const odiKElementClassShortcut elemClass,
        const odiKBaseInstanceShortcut part,
        const rgnCSetDataShortcut set,
        const QString& varLabel) const;

    bool LookupNormal(int key) const;

    // Database interface
    virtual resNormalStep* Copy() const;
    static resNormalStep* Ctor(resNormalStep*);
    static void Dtor(resNormalStep*);

    // For dynamic casting only
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public: // Database interface
    resNormalStep(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void  Dtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;


private:
    int numNormal; // 8, 2
    resFieldDescriptionContainer normalMap; // 16
    clsUid m_ClsUid; // 96
};

COWCOW2_DECL(resNormalStep, cowVirtual);

#endif