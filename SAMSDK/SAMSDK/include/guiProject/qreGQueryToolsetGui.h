#ifndef qreGQueryToolsetGui_h
#define qreGQueryToolsetGui_h

// Begin Local Includes
#include <SVAGMODGAPI.h>
#include <SAMToolsetGui.h>
#include <mmgGRemoteModeInstaller.h>
#include <omiSingleton.h>
#include <qreGModeFactory.h>
#include <SAMMenuCommand.h>
/* todo
#include <qreGQueryCreateForm.h>
*/
// Forward declarations
class qreGQueryGeomAspectsForm;
class qreGQueryRegionEditorForm;
class qreGQueryMassPropOptionsForm;
class SAMMenu;
class SAMToolBar;
class SAMComboBox;
class SAMMenuCommand;

class SVAGMODGAPI qreGQueryToolsetGui: public SAMToolsetGui, public omiSingleton<qreGQueryToolsetGui>
{
    Q_OBJECT
    friend class omiSingleton<qreGQueryToolsetGui>;

public:

    virtual ~qreGQueryToolsetGui();

    /// Returns a instance.
    static qreGQueryToolsetGui* getqreGQueryToolsetGui();

    void createMenuItems(SAMMenu* parent);
    void createToolbarItems();

    virtual void activate();
    virtual void deactivate();

    virtual modGModeFactory *getModeFactory() ;

	void setAttributeQueryVisible(bool visible) {
		if (attrQueryManagerCmd) 
			attrQueryManagerCmd->setVisible(visible);
		
	}

    mmgGRemoteModeInstaller& generalCoordinates() { return miGeneralCoordinates; }
    mmgGRemoteModeInstaller& generalDistance()    { return miGeneralDistance; }
    mmgGRemoteModeInstaller& generalAngle()       { return miGeneralAngle; }
    mmgGRemoteModeInstaller& generalFeature()     { return miGeneralFeature; }
    mmgGRemoteModeInstaller& generalElement()     { return miGeneralElement; }
    mmgGRemoteModeInstaller& generalMesh()        { return miGeneralMesh; }
    mmgGRemoteModeInstaller& generalMassProperties() { return miGeneralMassProperties; }
    mmgGRemoteModeInstaller& generalShellNormals() { return miShellNormals; }
    mmgGRemoteModeInstaller& generalMeshStack()    { return miGeneralMeshStack; }
    mmgGRemoteModeInstaller& generalBeamTangents() { return miBeamTangents; }
    mmgGRemoteModeInstaller& partAttributes()      { return miPartAttributes; }
    mmgGRemoteModeInstaller& generalRegenWarnings() { return miGeneralRegenWarnings; }

    mmgGRemoteModeInstaller& partGeomAspects()          { return miPartGeomAspects; }
    mmgGRemoteModeInstaller& propSectionAssignments()   { return miPropSectionAssignments; }
    mmgGRemoteModeInstaller& propMissingSections()      { return miPropMissingSections; }
    mmgGRemoteModeInstaller& propBeamOrientations()     { return miPropBeamOrientations; }
    mmgGRemoteModeInstaller& propMaterialOrientations() { return miPropMaterialOrientations; }
    mmgGRemoteModeInstaller& propRebarOrientations()    { return miPropRebarOrientations; }
    mmgGRemoteModeInstaller& propDetailPlot()           { return miPropDetailPlot; }
    mmgGRemoteModeInstaller& propDisjointPlies()        { return miPropDisjointPlies; }

    mmgGRemoteModeInstaller& asmbInstancePosition()   { return miAsmbInstancePosition; }
    mmgGRemoteModeInstaller& asmbInstanceAttributes() { return miAsmbInstanceAttributes; }
    mmgGRemoteModeInstaller& asmbFindContact()        { return miAsmbFindContact; }

    mmgGRemoteModeInstaller& itnAssemblyWires()       { return miItnAssemblyWires; }

    mmgGRemoteModeInstaller& meshProximity()         { return miMeshProximity; }
    mmgGRemoteModeInstaller& meshFreeNonManiEdges()  { return miMeshFreeNonManiEdges; }
    mmgGRemoteModeInstaller& meshUnmeshedRegions()   { return miMeshUnmeshedRegions; }

    mmgGRemoteModeInstaller& visCoordinates() { return miVisCoordinates; }
    mmgGRemoteModeInstaller& visDistance()    { return miVisDistance; }
    mmgGRemoteModeInstaller& visAngle()       { return miVisAngle; }
    mmgGRemoteModeInstaller& visElement()     { return miVisElement; }
    mmgGModeInstaller&       visMesh()        { return miVisMesh; }
    mmgGRemoteModeInstaller& visMassProp()    { return miVisMassProp; }
    mmgGRemoteModeInstaller& visProbeValues() { return miProbeValues; }
    mmgGModeInstaller&       visStressLine()  { return miStressLine; }
    mmgGRemoteModeInstaller& visDetailPlot()  { return miVisDetailPlot; }
    mmgGRemoteModeInstaller& visProfilePlot() { return miVisProfilePlot; }

    mmgGModeInstaller& sketchDistance()    { return miSketchDistance; }
    mmgGModeInstaller& sketchAngle()       { return miSketchAngle; }
    mmgGModeInstaller& sketchDetails()     { return miSketch; }
    mmgGModeInstaller& sketchConstraints() { return miSketchConstraints; }

  // Note: These enums must match with those defined in qreGQueryCreateDB.C
    /// Query dialog frame ID's.
    enum QueryDbGeneralEnum 
    {
        QUERY_GENERAL_ALL=0,
        QUERY_GENERAL_VISUALIZATION,
        QUERY_GENERAL_NONE
    };
    enum QueryDbModuleEnum 
    {
        QUERY_MODULE_PART=0,
        QUERY_MODULE_PROPERTY,
        QUERY_MODULE_ASSEMBLY,
        QUERY_MODULE_INTERACTION,
        QUERY_MODULE_MESH,
        QUERY_MODULE_SKETCH,
        QUERY_MODULE_VISUALIZATION,
        QUERY_MODULE_NONE
    };

    /// Sets the top group in the Query dialog box--used for custom modules.
    void setGeneralQueryGroup(QueryDbGeneralEnum groupId) { generalQueryGroupId = groupId; }
    /// Sets the bottom group in the Query dialog box--used for custom modules.
    void setModuleQueryGroup(QueryDbModuleEnum groupId) { moduleQueryGroupId = groupId; }
    // Returns the top group ID in the Query dialog box--used for custom modules.
    QueryDbGeneralEnum getGeneralQueryGroupId() { return generalQueryGroupId; }
    // Returns the bottom group ID in the Query dialog box--used for custom modules.
    QueryDbModuleEnum getModuleQueryGroupId() { return moduleQueryGroupId; }

protected:
    qreGQueryToolsetGui();

private:
    // Mode Installers
    mmgGRemoteModeInstaller miGeneralDistance; // 280
    mmgGRemoteModeInstaller miGeneralAngle; // 488
    mmgGRemoteModeInstaller miGeneralCoordinates; // 696
    mmgGRemoteModeInstaller miGeneralFeature; // 904
    mmgGRemoteModeInstaller miGeneralElement; // 1112
    mmgGRemoteModeInstaller miGeneralMesh; // 1320
    mmgGRemoteModeInstaller miGeneralMassProperties; // 1528
    mmgGRemoteModeInstaller miPartAttributes; // 1736
    mmgGRemoteModeInstaller miShellNormals; // 1944
    
    mmgGRemoteModeInstaller miGeneralMeshStack; // 2152
    mmgGRemoteModeInstaller miBeamTangents; // 2360
    mmgGRemoteModeInstaller miGeneralRegenWarnings; // 2568
    mmgGRemoteModeInstaller miGeneralSubstrStatsProc; // 2766

    mmgGRemoteModeInstaller miPartGeomAspects; // 2984
    mmgGRemoteModeInstaller miPropSectionAssignments; // 3192
    mmgGRemoteModeInstaller miPropBeamOrientations; // 3400
    mmgGRemoteModeInstaller miPropMaterialOrientations; // 3608
    mmgGRemoteModeInstaller miPropRebarOrientations; // 3816
    mmgGRemoteModeInstaller miPropDetailPlot; // 4024
    mmgGRemoteModeInstaller miPropDisjointPlies; // 4232
    mmgGRemoteModeInstaller miPropMissingSections; // 4440
    mmgGRemoteModeInstaller miAsmbInstancePosition; // 4648
    mmgGRemoteModeInstaller miAsmbInstanceAttributes; // 4856
    mmgGRemoteModeInstaller miAsmbFindContact; // 5064
    mmgGRemoteModeInstaller miItnAssemblyWires; // 5272
    mmgGRemoteModeInstaller miMeshProximity; // 5480
    mmgGRemoteModeInstaller miMeshFreeNonManiEdges; // 5688
    mmgGRemoteModeInstaller miMeshUnmeshedRegions; // 5896
    mmgGRemoteModeInstaller miVisCoordinates; // 6104
    mmgGRemoteModeInstaller miVisDistance; // 6312
    mmgGRemoteModeInstaller miVisAngle; // 6520
    mmgGRemoteModeInstaller miVisElement; // 6728
    mmgGRemoteModeInstaller miVisMesh; // 6936
    mmgGRemoteModeInstaller miVisMassProp; // 7144
    mmgGRemoteModeInstaller miProbeValues; // 7352
    mmgGModeInstaller       miStressLine; // 7560
    mmgGRemoteModeInstaller miVisDetailPlot; // 7752
    mmgGRemoteModeInstaller miVisProfilePlot; // 7960

    mmgGRemoteModeInstaller miSketchDistance; // 8168
    mmgGRemoteModeInstaller miSketchAngle; // 8376
    mmgGRemoteModeInstaller miSketch; // 8584
    mmgGRemoteModeInstaller miSketchConstraints; // 8792

    /// Undefined copy constructor (this class does not have copy semantics).
    qreGQueryToolsetGui( const qreGQueryToolsetGui & source  );

    /// Undefined assignment operator (this class does not have copy semantics).
    qreGQueryToolsetGui & operator=( const qreGQueryToolsetGui &source );

    qreGModeFactory* modeFactory; // 9000, 1125
    // todo, qreGQueryCreateForm	afxQueryCreateForm; // 9008
    qreGQueryGeomAspectsForm* queryGeomAspectsForm; // 9224, 1153
    qreGQueryRegionEditorForm* queryRegionEditorForm; // 9232, 1154
    qreGQueryMassPropOptionsForm* queryMassPropOptionsForm; // 9240, 1155

    QueryDbGeneralEnum generalQueryGroupId; // 9248, 
    QueryDbModuleEnum  moduleQueryGroupId;

	 SAMMenuCommand* attrQueryManagerCmd;

private:
	SAMComboBox* elemSelectTypeComboBox;
	QAction* pointDataAction;
	QAction* cellDataAction;
	QAction* DistanceAction;

public Q_SLOTS:	
	void onCmdPickPoint(bool);
	void onCmdPickCell(bool);
	void onCmdP2PDistance(bool);
	void onCmdOpenMeshInfomation();
	void onCmdQueryMassProperties();
};
#endif  // #ifdef qreGQueryToolsetGui_h
