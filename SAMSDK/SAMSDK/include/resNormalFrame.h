#ifndef resNormalFrame_h
#define resNormalFrame_h

// Begin local includes
#include <clsIntCOW.h>
#include <utfResEnum.h>
#include <odiKElementClassShortcut.h>
#include <odiKBaseInstanceShortcut.h>
#include <resTypes.h>
#include <resFieldContainer.h>
#include <resQuaternionFlt.h>
#include <resQuaternionDbl.h>

#include <cowCOW.h>

class resNormalFrame
{
public:
    resNormalFrame();
    ~resNormalFrame();

    int GetNumNormal() const { return normalMap.Size(); }

    void AllocateNormal(const resFieldDescription& fieldDesc,
        resFieldDataFloat& normalData) const;
    void AllocateNormal(const resFieldDescription& fieldDesc,
        resFieldDataDouble& normalData) const;

    void AddNormal(const resFieldDescriptionShortcut& fieldDesc,
        const ddrDdbContainer& ddbCont,
        resFieldDataFloat& normalData);
    void AddNormal(const resFieldDescriptionShortcut& fieldDesc,
        const ddrDdbContainer& ddbCont,
        resFieldDataDouble& normalData);

    resQuaternionFlt* ConstGetNormal(resOutputPositionEnm position,
        const odiKBaseInstanceShortcut& inst,
        int locationIndex,
        const odiKElementClassShortcut& elClass) const;

    resQuaternionDbl* ConstGetDoubleNormal(resOutputPositionEnm position,
        const odiKBaseInstanceShortcut& inst,
        int locationIndex,
        const odiKElementClassShortcut& elClass) const;

    resFieldDescription* CreateConsolidatedNormalDesc(const resFieldDescription& normalDesc) const;

    resQuaternionFlt& GetNormal(int normalKey);
    resQuaternionDbl& GetDoubleNormal(int normalKey);
    const resQuaternionFlt& ConstGetNormal(int normalKey) const;
    const resQuaternionDbl& ConstGetDoubleNormal(int normalKey) const;
    resFieldContainer& GetNormal() { return normalMap; }
    const resFieldContainer& ConstGetNormal() const { return normalMap; }

    virtual resNormalFrame* Copy() const;
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    resNormalFrame(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void Dtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

private:
    resFieldContainer normalMap;
    clsUid m_ClsUid;
};

COWCOW2_DECL(resNormalFrame, cowVirtual);

#endif