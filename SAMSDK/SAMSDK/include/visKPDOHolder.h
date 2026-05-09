#ifndef visKPDOHolder_h
#define visKPDOHolder_h

// Begin Local Includes
#include <bmeFEMElemList.h>
#include <bmeFEMNodeList.h>
#include <odpCEnums.h>
#include <g3dColor.h>
#include <g3dColorArray.h>
#include <g3dVector.h>
#include <gdrTypes.h>
#include <gdyPDO.h>
#include <odiKBaseInstanceShortcut.h>
#include <utiCoordCont3D.h>
#include <visCEnums.h>
#include <visKDrawBCs.h>
#include <odpCDisplayCTX.h>
#include <odpCCommonCTX.h>
#include <odmBaseDefs.h>

// Forward Declarations
//

class bmeElementClass;
class bmeFEMFaceList;
class odiKMesh;
class visKBasePDO;
class gdrRenderer;
class g3dXForm;
class visKDisplayGroupInstance;
class visKSceneControl;
class visKSceneState;
class visKSceneColor;
class odpCOdbPlotOptionsCTX;
class odpCContourCTX;
class odpCResultOptionsCTX;
class visCContourCTX;
class odpCOrientCTX;
class odpCSymbolCTX;
class visCSymbolCTX;
struct g3dElemAttr;
class bmgContourColor;
class bmgCutField;
class bmgShpUserOptions;
class odmVariable;
class dtuDatumCsys;
class shpArsDataHolder;
class visKStatusDG;
class odmDataSet;
class odmStatusSet;
class odmInstance;

#define visK_NUM_PDO_TYPES 11
#define visK_SPECIAL_PDO 0
#define visK_LINE2D_SWP_PDO 1
#define visK_LINE2D_EXT_PDO 2
#define visK_LINE3D_PDO 3
#define visK_FACET2D_SWP_PDO 4
#define visK_FACET2D_EXT_PDO 5
#define visK_FACET3D_PDO 6
#define visK_SOLID_PDO 7
#define visK_CONTSHELL_PDO 8
#define visK_DATUM_CSYS_PDO 9
#define visK_THICKSHELL_PDO 10

enum HolderProbeModeEnm 
{
	probe_NONE,
	probe_DRAFT,
	probe_PAINT
};

// Class Definition

class visKPDOHolder : public gdyPDO
{
public:
	visKPDOHolder(const visKDisplayGroupInstance* parent,
		visKSceneControl* control,
		unsigned int mesh_id,
		unsigned int part_id);

	virtual ~visKPDOHolder();

	//initialize PDO lists
	void SetupLists(const bmeFEMElemList* elemList,
		const bmeFEMFaceList* surfFcList,
		const bmeFEMEdgeList* surfEdList,
		const bmeFEMNodeList* nodeMask,
		const omiBlkBitVect* odbDatumList,
		const omiBlkBitVect* userDatumList);
	void SetupListsForCsys(const omiBlkBitVect* odbDatumList,
		const omiBlkBitVect* userDatumList);
	void Sketch(gdrRenderer&);
	void Draft(gdrRenderer&);
	void Paint(gdrRenderer&);
	void FinalizeDisplay(gdrRenderer&);

	// Highlighting methods.
	void DrawHighlights(gdrRenderer&);
	void SketchElementHighlights(gdrRenderer&,
		int classId,
		int classElemId);
	void SketchNodeHighlights(gdrRenderer&, int nodeId);

	void UpdateEdges();

	const odpCDisplayCTX& DisplayCTX() const { return m_displayCTX; }
	const odpCCommonCTX& CommonCTX() const;
	virtual const odpCOdbPlotOptionsCTX& OdbPlotOptionsCTX() const;

	static void SetClassElements(bmeFEMElemList& list,
		const bmeElementClass* cls);
	void SetDeformedOffset();

	//values for the Draw methods
	const utiCoordArray3D* BaseCoords() const
	{
		return baseCoords;
	}
	const utiCoordArray3D* ThickShellCoordsBot(int region) const;
	const utiCoordArray3D* ThickShellCoordsTop(int region) const;

	const utiCoordArray3D* DeformedCoords() const
	{
		return deformedCoords;
	}

	const utiCoordArray3D* XFEMCoords() const;

	const utiCoordArray3D* RawCaxaCoords() const
	{
		return rawCaxaCoords;
	}

	const utiCoordArray3D* OrigCoords() const
	{
		return origCoords;
	}

	void DefScaleFactors(float& xscale,
		float& yscale,
		float& zscale) const
	{
		xscale = xDefScale;
		yscale = yDefScale;
		zscale = zDefScale;
	}

	odpCShpVisibleEdgeEnm CurrentEdgeDisplay() const
	{
		return currEdgeDisplay;
	}

	const g3dColorArray& ColorArray() const
	{
		return *colorArray;
	}

	const g3dColor& CurrentEdgeColor() const
	{
		return currentEdgeColor;
	}

	const g3dColor& CurrentFaceColor() const
	{
		return currentFaceColor;
	}

	void SetCurrentFaceColor(const g3dColor& c) {
		currentFaceColor = c;
	}

	bool UseShaded() const
	{
		return shadeFlag;
	}

	bool IsHiddenLine() const
	{
		return hiddenLineFlag;
	}

	const g3dElemAttr* const* ElementColors() const
	{
		return elementColors;
	}

	odpCShpRefinementLevelEnm RefinementLevel() const
	{
		return refinementLevel;
	}

	g3dElemAttrIndex ElemAttrIndex() const
	{
		return elemAttrIndex;
	}

	//Contour arg access methods
	const odmDataSet* PrimaryField() const
	{
		return primaryField;
	}

	const odmVariable& PrimVariableSelection() const;

	float AnimScaleFactor() const
	{
		return animScaleFactor;
	}

	const bmgContourColor* ContourMap() const
	{
		return contourMap;
	}

	visCContourStyleEnm ContourStyle() const
	{
		return contourStyle;
	}

	void ContourColorMapping(gdrRenderer& renderer, bool useTexture, bool, bool);

	gdrGLTextureDimEnum TextureDimension() const
	{
		return textureDimension;
	}

	bool UseTexture() const
	{
		return (textureName != 0);
	}

	bool SoftTexture() const
	{
		return softTexture;
	}

	float FeatureAngle() const
	{
		return currFeatAngle;
	}

	//
	// Probe mode args
	int PartMapId() const
	{
		return partMapId;
	}

	float ArrowScaleFactor(odpCArrowDisplayLengthEnm arrowLength,
		float shrinkFactor) const;
	float ArrowScaleFactor(float arrowLength,
		float shrinkFactor,
		bool basedOnWholeModel = false) const;

	void SetShpUserOptions(const g3dColor& bgColor,
		bmgShpUserOptions& opts,
		bool useArs = false) const;

	const bmeFEMElemList& ElementList() const
	{
		return *elemList;
	}

	const bmeFEMNodeList& NodeList() const
	{
		return *nodeList;
	}

	const odmDataSet* ProbeField() const
	{
		return probeField;
	}

	const odmVariable& ProbeVariableSelection() const;

	//takes point element suppression into account for picking
	void GetElements(bmeFEMElemList& elist) const;

	void GetFaces(bmeFEMFaceList& faceList) const;

	const visCContourCTX& GetVPContourCTX() const;

	const odpCContourCTX& GetDGContourCTX() const;

	const visCSymbolCTX& GetVPSymbolCTX() const;

	const odpCSymbolCTX& GetDGSymbolCTX() const;

	const odpCOrientCTX& GetDGOrientCTX() const;

	const odpCResultOptionsCTX& GetResultOptionsCTX() const;

	dtuDatumCsys* GetActiveCsys() const;

	bool IsAnimLoaded() const;

	shpArsDataHolder GetARSData(unsigned int clsIdx, unsigned int elclIdx) const;

	visKSceneColor* SceneColor() const;

	//beam normal access
	bool ClassHasBeamNormals(int classIndex) const;
	void GetBeamNormal(int classIndex, int clsElemIdx,
		odmQuaternion& quat) const;

	const visKSceneControl* GetSceneControl() const
	{
		return sceneControl;
	}

	// non const accessor method
	visKSceneControl* SceneControl()
	{
		return sceneControl;
	}

	unsigned int MeshId() const
	{
		return meshId;
	}

	const odmDataSet* OrientField() const;

	unsigned int PartId() const { return partId; }

	bool UseDeformed() const { return deformedFlag; }

	bool DrawTickmarks() const { return drawTickmarks; }

	bool HasCaxaElems() const { return caxaFlag; }
	bool TestCompatibility() const { return bTestCompatibility; }
	void DisableTexture(gdrRenderer& renderer) const;
	void EnableTexture(gdrRenderer& renderer) const;

	const visKDisplayGroupInstance* ParentDG() const { return parentDG; }

	void RemoveHiddenElems(bmeFEMElemList& elist) const;
	bool TranslucencyOn() const { return translucencyFlag; }
	bool SwitchFrontFace() const { return switchFrontFace; }

	bool NodeProbeOn() const;

	HolderProbeModeEnm ProbeRenderMode() const { return probeMode; }

	bool CullSolidBackFaces(gdrRenderer&) const;

	//Cut Mode
	odpCCutModeEnm CutMode() const { return cutMode; }
	const bmgCutField* CutField() const { return cutField; }
	float CutValue() const;
	bool DrawCap() const;
	bool DrawAbove() const;
	bool DrawBelow() const;
	bool IsCutFilled(odpCCutModeEnm mode) const;

	const bmeFEMElemList* StatusSet() const { return statusSet; }
	const visKStatusDG* StatusDG() const { return statusDG; }
	const odmStatusSet* StatusSetViaSceneState() const;

	odpCCutTypeEnm CutType() const;

	/// Pointsize for capping lines 
	float CutPointSize() const { return cutPointSize; }

	/// Check wether faces are triangulated (tet subdivision)
	bool Triangulate() const;
	/// Check wether edges have to be drawn as edges on the cap
	bool DrawCapEdges() const;

	const odmDataSet* SymbolField() const
	{
		return symbolField;
	}

	const odmVariable& SymVariableSelection() const;

	/// Method to check if bounding box is computed for Cut 
	bool IsCutBbox() const;

	bool IsAuxiliary() const { return isAuxiliaryHolder; }
	void SetElementsForPlyBased(const bmeFEMElemList*);
	void UnsetElementsForPlyBased();


protected:
	void InitContextsAndCoords(bool allowAux = true);
	g3dXForm SetUpModelTransform();

	g3dVector deformedOffset; // 28, 7; 32, 8; 36, 9
	bool hasDisplayConstraint; // 40

	void SetupLists();
	void InitStatus();
	void DeinitStatus();

	void InitializeCut(const QString& cutName);
	void DeinitializeCut();

private:
	//
	int PlotState() const;

	// initialization 
	void InitPrimVariable();
	void InitWire(gdrRenderer&);
	void InitFilled(gdrRenderer&);
	void InitContour(gdrRenderer&, bool& detailFlag, bool, bool);
	void InitProbe(gdrRenderer&);
	void InitSymbols(gdrRenderer&);
	void InitLabels(gdrRenderer&);
	void InitModelTransForm(gdrRenderer&);
	void ProcessEdges();
	void SetCutEdges(odpCCutModeEnm mode);
	void OrderCutPass(int& numOpaquePass,
		int& numTranslucentPass,
		odpCCutModeEnm* opaqueModes,
		int* translucentModes);

	// draw
	void PaintOnePass(gdrRenderer&, odpCCutModeEnm mode);
	void DrawBasic(gdrRenderer&, int);
	void DrawContour(gdrRenderer&, int);
	void DrawSymbolsOrient(gdrRenderer&, int);
	void DrawNodalOrientations(gdrRenderer&);
	void DrawCut(gdrRenderer&);
	void DrawIsoSurfaceContour(gdrRenderer&);

	// deinitialization
	void DeinitCoords();
	void DeinitPrimVariable();
	void DeinitWire(gdrRenderer&);
	void DeinitFilled(gdrRenderer&);
	void DeinitContour(gdrRenderer&);
	void DeinitProbe(gdrRenderer&);
	void DeinitSymbols(gdrRenderer&);
	void DeinitLabels(gdrRenderer&);
	void DeInitModelTransForm(gdrRenderer&);

	// additional draw functions
	void DrawForProbe(gdrRenderer&);
	void DrawDynamic(gdrRenderer&);
	void DrawStuff(gdrRenderer&, bool);
	void DrawModel(gdrRenderer&);

	//other basic draw methods for individual PDOs
	void DrawWire(gdrRenderer&, bool useShrink);
	void DrawFilled(gdrRenderer&, bool useShrink);
	void DrawElemLabels(gdrRenderer&);
	void DrawCriticalPlyLabels(gdrRenderer&);
	void DrawFreeBodyDiagram(gdrRenderer&);
	void DrawNodes(gdrRenderer&); //Labels too if required
	void DrawBCs(gdrRenderer&);
	void DrawNormals(gdrRenderer&);
	void DrawTickmarks(gdrRenderer&);

	void ClearSymbolMaps();
	void ClearPDOs();

	visKBasePDO* pdoArray[visK_NUM_PDO_TYPES]; // 48, 6

	void UpdateHiddenElemMasks();

	const odpCCommonCTX& CommonCTX(odpCCutModeEnm mode) const;

	bool IsTranslucent(odpCCutModeEnm mode) const;
	void SetTranslucency(gdrRenderer&);
	void UnsetTranslucency(gdrRenderer&);

	void SetCaxaFlag();
	void GetCurrEdgeModes(odpCShpVisibleEdgeEnm& edgeDisp,
		odpCShpVisibleEdgeEnm& aboveDisp,
		odpCShpVisibleEdgeEnm& belowDisp,
		float& featAng) const;

	const visKDisplayGroupInstance* parentDG; // 136, 17
	visKSceneControl* sceneControl; // 144, 18
	const odmInstance* m_instance; // 152, 19
	unsigned int meshId; // 160, 40
	unsigned int partId; // 164, 41
	bool isDisplayBody; // 168
	bool isSector; // 169
	int m_regularInstanceId; // 172, 43
	int m_sectorIndex; // 176, 44
	bmeFEMElemList* elemList; // 184, 23
	bmeFEMNodeList* nodeList; // 192, 24
	omiBlkBitVect odbDtmList; // 200
	omiBlkBitVect userDtmList; // 248

	odpCDisplayCTX m_displayCTX; // 296
	odpCCommonCTX m_commonCTX; // 320

	// data members to track state of feature edges
	// to minimize updates
	float currFeatAngle; // 736, 184
	odpCShpVisibleEdgeEnm currEdgeDisplay; // 740, 185
	odpCShpVisibleEdgeEnm currBelowEdgeDisplay; // 744, 186
	odpCShpVisibleEdgeEnm currAboveEdgeDisplay; // 748, 187

	//Draw method arguments
	const utiCoordArray3D* baseCoords; // 752, 94
	const utiCoordArray3D* deformedCoords; // 760, 95
	const utiCoordArray3D* xfemPlusCoords; // 768, 96
	const utiCoordArray3D* xfemMinusCoords; // 776, 97
	const utiCoordArray3D* rawCaxaCoords; // 784, 98
	const utiCoordArray3D* origCoords; // 792, 99
	float xDefScale; // 800, 200
	float yDefScale; // 804, 201
	float zDefScale; // 808, 202
	const g3dColorArray* colorArray; // 816, 102
	g3dColor currentEdgeColor; // 824, 206; 828, 207; 832, 208; 836, 209
	g3dColor currentFaceColor; // 840, 210; 844, 211; 848, 212; 852, 213 
	const g3dElemAttr* const* elementColors; // 856, 107
	bool shadeFlag; // 864
	bool hiddenLineFlag; // 865
	bool deformedFlag; // 866
	bool drawTickmarks; // 867
	bool caxaFlag; // 868
	bool disableTexture; // 869
	bool bTestCompatibility; // 870
	bool translucencyFlag; // 871
	bool switchFrontFace; // 872
	odpCShpRefinementLevelEnm refinementLevel; // 876, 219
	g3dElemAttrIndex elemAttrIndex; // 880, 220

	//Contour arguments
	const odmDataSet* primaryField; // 888, 111
	bmgCutField* isoContourField; // 896, 112
	cowListFloat m_isoContourValues; // 904
	g3dColorArray m_isoContourColors; // 936
	bmgContourColor* contourMap; // 960, 120
	visCContourStyleEnm contourStyle; // 968, 242
	unsigned int textureName; // 972, 243
	gdrGLTextureDimEnum textureDimension; // 976, 244
	float animScaleFactor; // 980, 245
	float contourRangeTol; // 984, 246
	bool softTexture; // 988

	//Probe arguments
	const odmDataSet* probeField; // 992, 124
	int partMapId; // 1000, 250
	HolderProbeModeEnm probeMode; // 1004, 251

	// Symbol field
	const odmDataSet* symbolField; // 1008, 126

	// Status field
	const bmeFEMElemList* statusSet; // 1016, 127
	const visKStatusDG* statusDG; // 1024, 128

	//Cut Mode
	odpCCutModeEnm cutMode; // 1032, 258
	float cutPointSize; // 1036, 259
	// tood
	const bmgCutField* cutField; // 1048, 131
	QString m_cutName; // 1056, 132; 1064, 133

	// bc symbol map
	utlBtreeInt2Ptr m_bcSymbolMap; // 1072
	utlBtreeInt2Ptr m_bcSweepSymbolMap; // 1096
	bool m_symbolMapInit; // 1120

	// mask to keep track of when the symbol maps need to be updated,
	// obtained from sceneState
	unsigned int m_updateMask; // 1124, 281

	//Point Element masking data members
	unsigned char pointMaskFlags; // 1128
	omiBlkBitVect allPointClassMask; // 1136, 142
	omiBlkBitVect hiddenElemClassMask; // 1184, 148
	omiBlkBitVect connectorClassMask; // 1232, 154

	bool isAuxiliaryHolder; // 1280
	visKPDOHolder* auxHolder; // 1288, 161 used to display undeformed superimpose

	int numContourIntervalValues; // 1296, 324
	cowListFloat m_contourValues; // 1304
	g3dColor* m_contourColorArray; // 1336, 167
	// 
	//hide and do not implement
	visKPDOHolder();
	visKPDOHolder(const visKPDOHolder& copy);
	visKPDOHolder& operator = (const visKPDOHolder& assign);
};


#endif //visKPDOHolder_h