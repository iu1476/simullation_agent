/* -*- mode: c++ -*- */
#ifndef sctKPartFragment_h
#define sctKPartFragment_h

// Begin Local Includes

#include <ptoCCompositeLayupCont.h>
#include <ptoCPartAttributeList.h>
#include <ptsKPartFragment.h>

// Forward Declarations
class omuArguments;
class ptoKPart;

// Shortcut
basMEMBER_SHORTCUT_DECL(ftrPrimaryObject, ptoCPartAttributeList, sctKSectAssignContInPartShortcut);
basMEMBER_SHORTCUT_DECL(ftrPrimaryObject, ptoCCompositeLayupContainer, sctKCompositeLayupContainerInPartShortcut);
/*todo
basMEMBER_SHORTCUT_DECL_ADD(ftrPrimaryObject, ptoCPartAttributeList, 99, sctKMaterialOrientationContInPartShortcut);
*/
basMEMBER_SHORTCUT_DECL_ADD(ftrPrimaryObject, ptoCPartAttributeList, 100, sctKBeamOrientationContInPartShortcut);
/*todo
basMEMBER_SHORTCUT_DECL_ADD(ftrPrimaryObject, ptoCPartAttributeList, 101, sctKRebarOrientationContInPartShortcut);
*/
class sctKPartFragment : public ptsKPartFragment
{
public:
    sctKPartFragment();
    ~sctKPartFragment();

    static const char* TypeName();

    // Methods
    omuPrimitive* PrintAssignedSections(omuArguments&);
    omuPrimitive* AssignBeamOrientation(omuArguments&);
    omuPrimitive* AssignMaterialOrientation(omuArguments&);
    omuPrimitive* AssignRebarOrientation(omuArguments&);
    omuPrimitive* UnassignSection(omuArguments&);
    omuPrimitive* UnassignBeamOrientation(omuArguments&);
    omuPrimitive* UnassignMaterialOrientation(omuArguments&);
    omuPrimitive* UnassignRebarOrientation(omuArguments&);

    omuPrimitive* SectionAssignment(omuArguments&);
    omuPrimitive* CompositeLayup(omuArguments&);
    omuPrimitive* CopyCompositeLayup(omuArguments& args);

    omuPrimitive* GetRegionsMissingSections(omuArguments& args);
    omuPrimitive* GetDisjointPlyRegions(omuArguments& args);

    // Members
    omuPrimitive* GetSectionAssignments();
    omuPrimitive* GetCompositeLayups();
    omuPrimitive* GetMaterialOrientations();
    omuPrimitive* GetRebarOrientations();
    omuPrimitive* GetBeamOrientations();


    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    // inheritted method to modify command path to trigger query
    virtual QString CommandPath(const QString& path, const QString& method, omuArguments& args) const;

    const QString ConstGetModelName() const;

private:
    static omuInterfaceObj::methodTable methods[];
};

#endif  // #ifdef sctKPartFragment_h