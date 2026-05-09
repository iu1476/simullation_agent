#ifndef resLoadBCDescription_h
#define resLoadBCDescription_h

// Begin local includes
#include <utfResEnum.h>
#include <cowArrayCOW.h>
#include <odiKBaseInstanceShortcut.h>
#include <rgnCSetDataShortcut.h>
#include <odiKElementClassShortcut.h>
#include <odiKAssemblyShortcut.h>
#include <typTypeTag.h>
#include <resTypes.h>
#include <clsUid.h>
#include <nexAssert.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

class resLoadBCDescription
{
public:
    resLoadBCDescription(int key,
        const odiKBaseInstanceShortcut& pI,
        const rgnCSetDataShortcut& set,
        int dof,
        resLoadBCTypeEnm type);

    resLoadBCDescription(int key,
        const odiKAssemblyShortcut& assem,
        const rgnCSetDataShortcut& set,
        int dof,
        resLoadBCTypeEnm type);

    resLoadBCDescription(int key,
        const odiKBaseInstanceShortcut& pI,
        const rgnCSetDataShortcut& set,
        const odiKElementClassShortcut& elClass,
        resLoadDescriptorEnm loadDesc,
        int faceId,
        bool surfaceBased = false);

    resLoadBCDescription(int key,
        const odiKAssemblyShortcut& pI,
        const rgnCSetDataShortcut& set,
        const odiKElementClassShortcut& elClass,
        resLoadDescriptorEnm loadDesc,
        int faceId,
        bool surfaceBased = false);

    ~resLoadBCDescription();

    virtual resLoadBCDescription* Copy() const;

    void SetDof(int degoffreedom) { dof = degoffreedom; }
    void SetType(resLoadBCTypeEnm tp) { type = tp; }
    void SetSurfaceBased() { surfaceBased = true; }
    void SetFaceId(int id) { faceId = id; }
    void SetLoadDescriptor(resLoadDescriptorEnm ld) { loadDesc = ld; }

    const odiKBaseInstanceShortcut& PartInstance() const { return partInstance; }
    const odiKAssemblyShortcut& Assembly() const { return assembly; }
    const rgnCSetDataShortcut& Set() const { return set; }
    const odiKElementClassShortcut& ElementClass() const;

    int Dof() const { return dof; }
    int FaceId() const { return faceId; }
    bool IsSurfaceBased() const { return surfaceBased; }
    int Key() const { return key; }

    int Length() const { return length; }
    int Width() const { return width; }

    resLoadBCTypeEnm Type() const { return type; }
    resLoadDescriptorEnm LoadDescriptor() const { return loadDesc; }

    resLoadBCDescription(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    void Allocate(resFieldDataFloat& fieldData) const;
    void Allocate(resFieldDataDouble& fieldData) const;

protected:
    int key;
    odiKBaseInstanceShortcut partInstance;
    odiKAssemblyShortcut assembly;
    rgnCSetDataShortcut set;
    odiKElementClassShortcut elementClass;
    int dof; // 144
    bool surfaceBased; // 148
    resLoadBCTypeEnm type; // 152
    resLoadDescriptorEnm loadDesc; // 156
    int faceId;
    int length;
    int width;

    void ComputeLengthAndWidth();

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(resLoadBCDescription, cowVirtual);

#endif