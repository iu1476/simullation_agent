#ifndef resHistory_h
#define resHistory_h

// Begin local includes
#include <utfResEnum.h>
#include <resHistoryClockShortcut.h>
#include <resVariableDescription.h>
#include <odiKBaseInstanceShortcut.h>
#include <odiKElementClassShortcut.h>
#include <rgnCSetDataShortcut.h>
#include <odiKAssemblyShortcut.h>
#include <cowArrayCOW.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class resHistory
{
public:
    resHistory(const resHistoryClockShortcut& clock,
        resOutputPositionEnm type,
        const resVariableDescriptionCOW desc);

    resHistory();

    virtual ~resHistory();

    const resHistoryClockShortcut Clock() const;

    void SetClock(const resHistoryClockShortcut clk) { clock = clk; }
    void SetType(resOutputPositionEnm t) { type = t; }

    QString GetVariableLabel() const;
    QString GetVariableDescription() const;
    virtual int GetCount() const = 0;

    resOutputPositionEnm GetType() const;
    resPairEnm IsPair() const;

    resStorageTypeEnm GetStorageType() const { return storageType; }

    void SetStorageType(resStorageTypeEnm t) { storageType = t; }

    virtual int GetLocationIndex() const = 0;
    virtual const odiKBaseInstanceShortcut GetPartInstance() const = 0;
    virtual const odiKAssemblyShortcut GetAssembly() const = 0;
    virtual int GetElementNumber() const = 0;
    virtual int GetIntegrationPoint() const = 0;
    virtual const rgnCSetDataShortcut GetSet() const = 0;
    virtual int GetNodeNumber() const = 0;
    virtual const odiKElementClassShortcut GetElementClass() const = 0;
    virtual int GetFaceId() const = 0;
    virtual int GetTracerNumber() const = 0;
    virtual int GetWidth() const = 0;
    virtual const odiKElementClassShortcut GetAleElementClass() const = 0;
    virtual resHistory* Copy() const;
    const QString& GetName() const { return name; }
    void SetName(const QString& nm) { name = nm; }
    virtual void SetPair(resPairEnm p) = 0;
    virtual void SetWidth(int w) = 0;

    void SetLoadCaseName(const QString& lCase) { loadCaseName = lCase; }
    const QString& GetLoadCaseName() const { return loadCaseName; }

    void SetFilterName(const QString& filt) { filterName = filt; }
    const QString& GetFilterName() const { return filterName; }

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public: // Database interface
    resHistory(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;


protected:
    resHistoryClockShortcut clock; // 8
    resOutputPositionEnm type; // 40
    const resVariableDescriptionCOW description; // 48
    resStorageTypeEnm storageType; // 64, 16
    QString name; // 72, 9; 80, 10
    QString loadCaseName; // 88, 11; 96, 12
    QString filterName; // 104, 13; 112, 14
    resPairEnm isPair; // 120, 30
private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(resHistory, cowVirtual);

#endif // #ifndef resHistory_h