/* -*- mode: c++ -*- */
#ifndef ptsKPartIntObj_h
#define ptsKPartIntObj_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: ptsK_PartIntObj.h
//
// Description:
//
//      +------+  +--------+  +--------+  *************  +------------+
//      |      |  | Part   |  |        |  * Part      *  |            |
//      | Mode |--|   Cmd  |--| Python |--* Interface *--| ?????????? |
//      |      |  |        |  |        |  * Object    *  |            |
//      +------+  +--------+  +--------+  *************  +------------+
//

//
// Begin Local Includes
//
#include <ftrPrimaryObjShortcut.h>
#include <ftrPrimaryIntObj.h>
#include <ftrFeatureType.h>
#include <QVector>

// End local includes
//
// Forward declarations
//
class omuArguments;
class ptoKPart;
class basMdb;
//class gslPoint;
//
// Command names strings, these can change to accomodate new styles
// without changing the functional mapping
//

#define PrtCmd_CreatePart               "Part"
#define PrtCmd_GetPart                  "parts"

#define PrtCmd_BaseSolidExtrude         "BaseSolidExtrude"
#define PrtCmd_BaseShellExtrude         "BaseShellExtrude"
#define PrtCmd_BaseWire                 "BaseWire"
#define PrtCmd_BaseShell                "BaseShell"
#define PrtCmd_BaseSolidRevolve         "BaseSolidRevolve"
#define PrtCmd_BaseShellRevolve         "BaseShellRevolve"
#define PrtCmd_BaseSolidSweep           "BaseSolidSweep"
#define PrtCmd_BaseShellSweep           "BaseShellSweep"
#define PrtCmd_BaseLoft                 "BaseLoft"

#define PrtCmd_SolidExtrude             "SolidExtrude"
#define PrtCmd_ShellExtrude             "ShellExtrude"
#define PrtCmd_SolidRevolve             "SolidRevolve"
#define PrtCmd_ShellRevolve             "ShellRevolve"
#define PrtCmd_ShellCutRevolve          "ShellCutRevolve"
#define PrtCmd_CutExtrude               "CutExtrude"
#define PrtCmd_CutRevolve               "CutRevolve"
#define PrtCmd_Cut                      "Cut"
#define PrtCmd_Shell                    "Shell"
#define PrtCmd_Wire                     "Wire"
#define PrtCmd_SolidSweep               "SolidSweep"
#define PrtCmd_ShellSweep               "ShellSweep"
#define PrtCmd_CutSweep                 "CutSweep"
#define PrtCmd_SolidLoft                "SolidLoft"
#define PrtCmd_ShellLoft                "ShellLoft"
#define PrtCmd_CutLoft                  "CutLoft"
#define PrtCmd_MakePlacement            "MakePlacement"

#define PrtCmd_AnalyticRigidSurfExtrude   "AnalyticRigidSurfExtrude"
#define PrtCmd_AnalyticRigidSurfRevolve   "AnalyticRigidSurfRevolve"
#define PrtCmd_AnalyticRigidSurf2DPlanar  "AnalyticRigidSurf2DPlanar"

#define PrtCmd_CopyCompressFeatureList  "CopyCompressFeatureList"

#define PrtCmd_Wire2pts                 "WireTwoPoints"
#define PrtCmd_WireSpline               "WireSpline"
#define PrtCmd_WirePolyLine             "WirePolyLine"
#define PrtCmd_HoleBlindFromEdges       "HoleBlindFromEdges"
#define PrtCmd_HoleThruAllFromEdges     "HoleThruAllFromEdges"
#define PrtCmd_HoleFromEdges            "HoleFromEdges"
#define PrtCmd_Round                    "Round"
#define PrtCmd_Chamfer                  "Chamfer"
#define PrtCmd_RigidBodyNodeFromDatum   "RigidBodyNodeFromDatum"
#define PrtCmd_RigidBodyPoint           "RigidBodyPoint"
#define PrtCmd_ReferencePoint           "ReferencePoint"
#define PrtCmd_AssignSection            "assignSection"
#define PrtCmd_SectionAssignment        "SectionAssignment"
#define PrtCmd_PrintAssignedSections    "printAssignedSections"
#define PrtCmd_AssignBeamOrientation    "assignBeamSectionOrientation"
#define PrtCmd_AssignMaterialOrientation "MaterialOrientation"
#define PrtCmd_AssignRebarOrientation   "assignRebarOrientation"

#define PrtCmd_UnassignSection          "unassignSection"
#define PrtCmd_UnassignBeamOrientation  "unassignBeamSectionOrientation"
#define PrtCmd_UnassignMaterialOrientation "unassignMaterialOrientation"
#define PrtCmd_UnassignRebarOrientation "unassignRebarOrientation"

#define PrtCmd_Project                  "projectReferencesOntoSketch"
#define PrtCmd_ProjectEdges             "projectEdgesOntoSketch"
#define PrtCmd_SetPrimaryObject         "setPrimaryObject"
#define PrtCmd_SetValues                "setValues"

#define PrtCmd_CreateHealedPart         "writeHealedPart"
#define PrtCmd_WriteHealedPart          "CreateHealedPart"
#define PrtCmd_removeInvalidGeometry    "removeInvalidGeometry"

// Part command argument names
#define PrtCmd_TrimCurve                "trimCurve"
#define PrtCmd_Layers                   "layers"
#define PrtCmd_Scale                    "scale"
#define PrtCmd_Flavor                   "flavor"
#define PrtCmd_CheckPart                "checkpart"
#define PrtCmd_MSBO                     "msbo"
#define PrtCmd_IncludedLayers           "includedLayers"
#define PrtCmd_AnalyticConversion       "convertToAnalytical"
#define PrtCmd_StitchEdges              "stitchEdges"
#define PrtCmd_PreciseConversion        "convertToPrecise"
#define PrtCmd_Accuracy                 "relativeAccuracy"
#define PrtCmd_AnalyticOption           "analytic"

#define PrtCmd_NotFlipped               "SIDE1"
#define PrtCmd_Flipped                  "SIDE2"
#define PrtCmd_Three_D                  "THREE_D"
#define PrtCmd_Two_D_Planar             "TWO_D_PLANAR"
#define PrtCmd_Axisymmetric             "AXISYMMETRIC"
#define PrtCmd_DeformableBody           "DEFORMABLE_BODY"
#define PrtCmd_DiscreteRigidSurface     "DISCRETE_RIGID_SURFACE"
#define PrtCmd_AnalyticRigidSurface     "ANALYTIC_RIGID_SURFACE"
#define PrtCmd_Eulerian                 "EULERIAN"

#define PrtCmd_IsLocked                 "isLocked"
#define PrtCmd_Lock                     "Lock"
#define PrtCmd_UnLock                   "Unlock"

//
// Class definition
//

class ptsKPartIntObj : public ftrPrimaryIntObj
{

    friend class omuExtendableIntObj<ptsKPartIntObj>;
public:

    enum ptsKFeatureType {
        ptsK_SolidExtrude,
        ptsK_SolidRevolve,
        ptsK_SolidSweep,
        ptsK_ShellExtrude,
        ptsK_ShellRevolve,
        ptsK_ShellCutRevolve,
        ptsK_ShellSweep,
        ptsK_ShellPlane,
        ptsK_WirePlane,
        ptsK_CutExtrude,
        ptsK_CutRevolve,
        ptsK_CutSweep,
        ptsK_AnalyticRigidSurfExtrude,
        ptsK_AnalyticRigidSurfRevolve,
        ptsK_AnalyticRigidSurf2DPlanar,
        ptsK_AnalyticRigidSurfAxisym,
        ptsK_Round,
        ptsK_Wire2pts,
        ptsK_WireSpline,
        ptsK_WirePolyLine,
        ptsK_Hole,
        ptsK_RemoveFaces,
        ptsK_RigidBodyPoint,
        ptsK_RemoveEdges,
        ptsK_RemoveVertices,
        ptsK_RemoveCells,
        ptsK_CreateFaces,
        ptsK_CopyCompressFeatureList,
        ptsK_AttachCells,
        ptsK_SolidLoft,
        ptsK_ShellLoft,
        ptsK_CutLoft
    };

    // Constructors, Destructor

    ptsKPartIntObj(const ftrPrimaryObjShortcut&, const QString&);

    ~ptsKPartIntObj();

    static const char* TypeName();    // used for dynamic typing.

    // Used for Journaling
    QString JournalVariable() const;

    //////////////////////////////////////////////////////////////
    // Base features

    omuPrimitive* BaseSolidExtrude(omuArguments&);
    omuPrimitive* BaseShellExtrude(omuArguments&);
    omuPrimitive* BaseSolidRevolve(omuArguments&);
    omuPrimitive* BaseShellRevolve(omuArguments&);
    omuPrimitive* BaseSolidSweep(omuArguments&);
    omuPrimitive* BaseShellSweep(omuArguments&);
    omuPrimitive* BaseWire(omuArguments&);
    omuPrimitive* BaseShell(omuArguments&);

    omuPrimitive* AnalyticRigidSurfExtrude(omuArguments&);
    omuPrimitive* AnalyticRigidSurfRevolve(omuArguments&);
    omuPrimitive* AnalyticRigidSurf2DPlanar(omuArguments&);

    omuPrimitive* CopyCompressFeatureList(omuArguments&);

    //////////////////////////////////////////////////////////////
    // Non-Base sketched features

    omuPrimitive* SolidExtrude(omuArguments&);
    omuPrimitive* ShellExtrude(omuArguments&);
    omuPrimitive* SolidRevolve(omuArguments&);
    omuPrimitive* ShellRevolve(omuArguments&);
    omuPrimitive* ShellCutRevolve(omuArguments&);
    omuPrimitive* CutExtrude(omuArguments&);
    omuPrimitive* CutRevolve(omuArguments&);
    omuPrimitive* CutPlanar(omuArguments&);
    omuPrimitive* Shell(omuArguments&);
    omuPrimitive* Wire(omuArguments&);
    omuPrimitive* SolidSweep(omuArguments&);
    omuPrimitive* ShellSweep(omuArguments&);
    omuPrimitive* CutSweep(omuArguments&);
    omuPrimitive* SolidLoft(omuArguments&);
    omuPrimitive* ShellLoft(omuArguments&);
    omuPrimitive* CutLoft(omuArguments&);
    omuPrimitive* Loft(omuArguments&, ptsKFeatureType type);

    //////////////////////////////////////////////////////////////
    // Non-Base, non-sketched features

    omuPrimitive* Wire2pts(omuArguments&);
    omuPrimitive* WireSpline(omuArguments&);
    //     omuPrimitive *WirePolyLine (omuArguments &);
    omuPrimitive* WireThroughPoints(omuArguments&, bool isSpline);
    omuPrimitive* HoleBlind(omuArguments&);
    omuPrimitive* HoleThruAll(omuArguments&);
    omuPrimitive* HolePlanar(omuArguments&);
    omuPrimitive* Round(omuArguments&);
    omuPrimitive* Chamfer(omuArguments&);
    omuPrimitive* RigidBodyPoint(omuArguments&);
    omuPrimitive* RigidBodyNodeFromDatum(omuArguments&);

    omuPrimitive* NewLoft(omuArguments&, ptsKFeatureType type);
    //     omuPrimitive *AssignSection (omuArguments &);
    //     omuPrimitive *AssignBeamOrientation (omuArguments &);
    //     omuPrimitive *AssignMaterialOrientation (omuArguments &);
    //     omuPrimitive *AssignRebarOrientation (omuArguments &);
    //     omuPrimitive *UnassignSection (omuArguments &);
    //     omuPrimitive *UnassignBeamOrientation (omuArguments &);
    //     omuPrimitive *UnassignMaterialOrientation (omuArguments &);
    //     omuPrimitive *UnassignRebarOrientation (omuArguments &);
    omuPrimitive* Reinforcement(omuArguments&);

    //////////////////////////////////////////////////////////////
    // Misc
//     omuPrimitive *PrintAssignedSections (omuArguments &);
    omuPrimitive* InterestingPoint(omuArguments&);
    omuPrimitive* CreateHealedPart(omuArguments&);
    omuPrimitive* RepairPart(omuArguments&);
    omuPrimitive* removeInvalidGeometry(omuArguments&);
    omuPrimitive* WriteHealedPart(omuArguments&);
    omuPrimitive* SetValues(omuArguments&);
    omuPrimitive* ReplaceMesh(omuArguments&);
    omuPrimitive* MakeSketchPlacement(omuArguments&);

    //Feature List info- out of date
    omuPrimitive* IsOutOfDate(void);
    omuPrimitive* SetOutOfDate(omuArguments&);

    omuPrimitive* IsOrphan() const;

    ///////////////////////////////////////////////////////////////
    // Set Information

    omuPrimitive* NodeSet(omuArguments&);
    omuPrimitive* ElementSet(omuArguments&);
    omuPrimitive* CopySetFromPart(omuArguments&);

    //////////////////////////////////////////////////////////////
    // Regenerate & restore (UNDO)

    omuPrimitive* Regenerate(omuArguments&);
    omuPrimitive* Restore(omuArguments&);
    omuPrimitive* Backup(omuArguments&);

    //////////////////////////////////////////////////////////////
    // Get methods for member access.

    //////////////////////////////////////////////////////////////
    // Housework & debug info
    omuPrimitive* SetPrimaryObject(omuArguments&);
    omuPrimitive* AddGeomToSketch(omuArguments&);
    omuPrimitive* CheckGeometry(omuArguments&);
    omuPrimitive* QueryGeometry(omuArguments&);
    omuPrimitive* QueryAttributes(omuArguments&);
    omuPrimitive* QueryVolumeProperties(omuArguments&);

    // Only valid for analytic rigid surface parts
    omuPrimitive* IsAlignedWithSketch(omuArguments&);

    omuPrimitive* GetReinforcement();
    omuPrimitive* GetEdge();
    omuPrimitive* GetFace();
    omuPrimitive* GetCell();
    omuPrimitive* GetVertex();
    omuPrimitive* GetDatum();
    omuPrimitive* GetIP();
    omuPrimitive* GetElement(void);   // part['lug'].element
    omuPrimitive* GetNode(void);      // part['lug'].node
    omuPrimitive* GetElemFace(void);   // part['lug'].elemFace
    omuPrimitive* GetElemEdge(void);   // part['lug'].elemEdge
    omuPrimitive* GetElemFaceFromMask(void);   // part['lug'].elemFaceMask
    omuPrimitive* GetElemEdgeFromMask(void);   // part['lug'].elemEdgeMask
    omuPrimitive* GetName(void);
    omuPrimitive* GetModelName(void);
    omuPrimitive* GetSpace() const;
    omuPrimitive* GetGeometryRefinement() const;
    omuPrimitive* GetGeometryValidity() const;
    omuPrimitive* GetGeometryPrecision() const;
    omuPrimitive* GetReferencePoint();
    omuPrimitive* GetAnalysisType(void) const;
    omuPrimitive* GetTwist(void) const;
    omuPrimitive* GetStartNodeLabel(void) const;
    omuPrimitive* GetStartElemLabel(void) const;

    //CAD Paramter write
    omuPrimitive* WriteCADParameters(omuArguments&);

    // virtual topology ignored entities
    omuPrimitive* GetIgnoredEdge();   // part['part-1'].ignoredEdges
    omuPrimitive* GetIgnoredVertex();   // part['part-1'].ignoredVertices

    // flipping element direction
    omuPrimitive* FlipNormal(omuArguments&);
    omuPrimitive* FlipTangent(omuArguments&);

    omuPrimitive* AssignThickness(omuArguments&);
    omuPrimitive* FixFlipSweepPathDirection(omuArguments&);

    ////Plate & compart identification
    //omuPrimitive* AutoCreatePlatesFromSection(omuArguments&);
    //omuPrimitive* AutoCreatePlatesFromAngle(omuArguments&);
    //omuPrimitive* AutoCreateComparts(omuArguments&);    
    //omuPrimitive* Plate(omuArguments&);
    //omuPrimitive* Compart(omuArguments&);

    //omuPrimitive* EditPlate(omuArguments&);
    //omuPrimitive* EditCompart(omuArguments&);
    //omuPrimitive* DelPlate(omuArguments&);
    //omuPrimitive* DelCompart(omuArguments&);
    ////Export to Xml
    //omuPrimitive* ExportDataToXml(omuArguments&);

    // Dump geometry data to CLI
    static void GeometryData(const ptoKPart&, QVector<int>& info,
        bool printResuls = true);

    const ptoKPart& ConstGetPart() const;
    ptoKPart& GetPart();

    ftrPrimaryObjShortcut PartShortcut() const { return poShortcut; }

    void VerifyFeatureType(
        ptsKFeatureType ft) const;

    virtual omuPrimitive* CallMethod(
        const char* path,
        const char* methodName,
        omuArguments& args
    )const;

    // allow fragments to modify command path for queries
    virtual QString CommandPath(
        const QString&,
        const QString&,
        omuArguments&) const;

    virtual omuPrimitive* GetMember(const char* memName) const;

    virtual bool IsMethod(const char*) const;

    virtual cowListString MemberList() const;
    virtual cowListString MethodList() const;

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    virtual omuPrimitive* IsLocked(omuArguments&);
    virtual omuPrimitive* Lock(omuArguments&);
    virtual omuPrimitive* UnLock(omuArguments&);
    virtual omuPrimitive* DatabaseLocked(omuArguments&);

    virtual omuPrimitive* SetName(omuArguments&);

    //
    // - Update the region owner name after upgrade.
    //
    virtual omuPrimitive* UpdateRegionOwnerName(omuArguments&);
    virtual omuPrimitive* UpdateReinforcements(omuArguments&);

    virtual omuPrimitive* HasFlippedWireCoedges(omuArguments&);

private:

    bool IsGeomPart() const;// { return (GetPart.Type() == bdo_TypeGeomPart); }
    //QString CowFromPoint(const gslPoint);
    omuPrimitive* CreateSweepFeature(omuArguments& args, ftrFeatureType& ftype);
    omuExtendableIntObj<ptsKPartIntObj> myExtensions;
};

#endif  // #ifdef ptsK_PartIntObj_h