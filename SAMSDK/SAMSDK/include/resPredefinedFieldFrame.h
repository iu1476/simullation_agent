#ifndef resPredefinedFieldFrame_h
#define resPredefinedFieldFrame_h

// Begin local includes
#include <clsIntCOW.h>
#include <utfResEnum.h>
#include <resResultEnum.h>
#include <odiKElementClassShortcut.h>
#include <odiKBaseInstanceShortcut.h>
#include <rgnCSetDataShortcut.h>
#include <resTypes.h>
#include <resLoadBCBaseContainer.h>
#include <resLoadBCDescShortcut.h>

#include <cowCOW.h>

#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Forward declarations
template <class A> class resLoadBC;
typedef resLoadBC<float> resLoadBCFloat;
typedef resLoadBC<double> resLoadBCDouble;
class resLoadBCDescription;

class resPredefinedFieldFrame
{
public:
    resPredefinedFieldFrame();

    int GetNumLoad() const { return loadMap.Size(); }
    int GetNumBC() const { return bcMap.Size(); }

    void AllocateField(const resLoadBCDescription& fieldDesc, resFieldDataFloat& fieldData) const;
    void AllocateField(const resLoadBCDescription& fieldDesc, resFieldDataDouble& fieldData) const;

    void AddLoadField(const resLoadBCDescriptionShortcut& fieldDesc, resFieldDataFloat& fieldData);
    void AddLoadField(const resLoadBCDescriptionShortcut& fieldDesc, resFieldDataDouble& fieldData);

    void AddBCField(const resLoadBCDescriptionShortcut& fieldDesc, resFieldDataFloat& fieldData);
    void AddBCField(const resLoadBCDescriptionShortcut& fieldDesc, resFieldDataDouble& fieldData);

    resLoadBCBaseContainer& GetLoad() { return loadMap; }
    const resLoadBCBaseContainer& ConstGetLoad() const { return loadMap; }
    resLoadBCBaseContainer& GetBC() { return bcMap; }
    const resLoadBCBaseContainer& ConstGetBC() const { return bcMap; }

    resLoadBCFloat& GetLoad(int key);
    resLoadBCDouble& GetDoubleLoad(int key);

    resLoadBCFloat& GetBC(int key);
    resLoadBCDouble& GetDoubleBC(int key);

    const resLoadBCFloat& ConstGetLoad(int key) const;
    const resLoadBCDouble& ConstGetDoubleLoad(int key) const;

    const resLoadBCFloat& ConstGetBC(int key) const;
    const resLoadBCDouble& ConstGetDoubleBC(int key) const;

    virtual resPredefinedFieldFrame* Copy() const;

    // For dynamic casting only
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public: // Database interface
    resPredefinedFieldFrame(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void Dtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;


private:
    resLoadBCBaseContainer loadMap;
    resLoadBCBaseContainer bcMap;

    clsUid m_ClsUid;
};

COWCOW2_DECL(resPredefinedFieldFrame, cowVirtual);

#endif