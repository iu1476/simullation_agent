/* -*- mode: c++ -*- */
#ifndef kseKSectAssignIntObj_h
#define kseKSectAssignIntObj_h

// Includes
// Begin Local Includes
#include <ftrPrimaryObjShortcut.h>
#include <kseKPartAttributeListShortcut.h>
#include <omuSeqIntObj.h>
#include <ptoCSectionAssignment.h>

// Forward declarations
class rgnKSetIntObj;

class kseKSectAssignIntObj : public omuInterfaceObj
{
public:

    kseKSectAssignIntObj(const kseKPartAttributeShortcut&,
        const ftrPrimaryObjShortcut&);
    virtual omuPrimitive* Copy() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    omuPrimitive* SetValues(omuArguments& args);

    omuPrimitive* Suppress();
    omuPrimitive* Resume();
    omuPrimitive* GetSuppress() const;

    omuPrimitive* GetSectionName() const;
    omuPrimitive* GetOffset() const;

    omuPrimitive* GetSet() const;
    omuPrimitive* GetVertices() const;
    omuPrimitive* GetRegion() const;
    omuPrimitive* GetThicknessAssignment() const;

    omuPrimitive* GetOffsetType() const;
    omuPrimitive* GetOffset1Type() const;
    omuPrimitive* GetOffset2Type() const;

    omuPrimitive* GetOffsetField() const;
    omuPrimitive* GetOffset1Field() const;
    omuPrimitive* GetOffset2Field() const;

    omuPrimitive* GetN1method() const;
    omuPrimitive* GetN1type() const;
    omuPrimitive* GetN1() const;
    omuPrimitive* GetN1field() const;

    omuPrimitive* GetOffset1Vector() const;
    omuPrimitive* GetOffset2Vector() const;


    omuPrimitive* GetTag() const;

    static const char* TypeName();

protected:

    void SuppressConnectorOrientation(const QString& stamp, basMdb& mdb, const rgnCRegion& rgn);
    bool SuppressConnectorOrientation(const QString& stamp, basMdb& mdb, QString modelName, const int& _lo);
    void ResumeConnectorOrientation(const QString& stamp, basMdb& mdb);

    kseKPartAttributeShortcut m_shortcut;
    ftrPrimaryObjShortcut m_primaryObjectShortcut;

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif  // #ifdef kseKSectAssignIntObj_h