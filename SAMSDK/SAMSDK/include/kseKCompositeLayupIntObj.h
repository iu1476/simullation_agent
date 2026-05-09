/* -*- mode: c++ -*- */
#ifndef kseKCompositeLayupIntObj_h
#define kseKCompositeLayupIntObj_h


// Begin Local Includes
#include <basShortcut.h>
#include <ftrPrimaryObjShortcut.h>
#include <kseKPartAttributeListShortcut.h>
#include <omuMemberIntObj.h>
#include <gdyCompositeHitSet.h>
#include <ptoCCompositeLayup.h>

class kseKCompositeLayupIntObj : public omuInterfaceObj
{
public:

    kseKCompositeLayupIntObj();
    kseKCompositeLayupIntObj(
        const kseKCompositeLayupShortcut&,
        const ftrPrimaryObjShortcut&
    );
    virtual omuPrimitive* Copy() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    omuPrimitive* SetValues(omuArguments&);
    omuPrimitive* CreateSection(omuArguments&);
    omuPrimitive* CreateOrientation(omuArguments&);
    omuPrimitive* Suppress(omuArguments&);
    omuPrimitive* Resume(omuArguments&);
    omuPrimitive* CompositePly(omuArguments&);
    omuPrimitive* DeletePlies(omuArguments&);

    omuPrimitive* GetSection() const;
    omuPrimitive* GetOrientation() const;
    omuPrimitive* GetDescription() const;
    omuPrimitive* GetPlies() const;
    omuPrimitive* GetSuppress() const;
    omuPrimitive* GetOffsetType() const;
    omuPrimitive* GetOffsetValues() const;
    omuPrimitive* GetOffsetField() const;
    omuPrimitive* GetOffsetRegion() const;
    omuPrimitive* GetElementType() const;
    omuPrimitive* GetSymmetric() const;
    omuPrimitive* GetThicknessAssignment() const;

    void ReadParameters(omuArguments&, ptoCCompositeLayup&);

    static const char* TypeName() { return ptoCCompositeLayup::constructorCmd(); }
    static void GetHits(
        const ptoCCompositeLayup& layup,
        const ftrPrimaryObject& po,
        gdyCompositeHitSet& plyRegionHits
    );
    const kseKCompositeLayupShortcut& Shortcut() const { return shortcut; }
    const omuShortcut& BaseShortcut() const { return shortcut; }

protected:
    kseKCompositeLayupShortcut shortcut;
    ftrPrimaryObjShortcut poShortcut;
};

basMEMBER_SHORTCUT_DECL(ptoCCompositeLayup, kseCSection, kseKSectionInCompositeLayupShortcut);
basMEMBER_SHORTCUT_DECL(ptoCCompositeLayup, ptoCPartAttribute, kseKOrientationInCompositeLayupShortcut);
basMEMBER_SHORTCUT_DECL(ptoCCompositeLayup, ptoCCompositePlyContainer, kseKCompositePlyContainerInCompositeLayupShortcut)
#endif  // #ifdef kseKCompositeLayupIntObj_h
