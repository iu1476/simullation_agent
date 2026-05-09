/* -*- mode: c++ -*- */
#ifndef visKSceneControl_h
#define visKSceneControl_h

#include <QElapsedTimer>
//
// Begin Local includes
//
#include <visKSceneState.h>
#include <visKScene.h>

#include <g3dPoint.h>

#include <visCPlotModeCTX.h>
#include <odpCBasicOptionsCTX.h>
#include <odpCDisplayCTX.h>

#include <visKCutDict.h>
#include <fbdKFreeBodyDict.h>

#include <ddbModel.h>
#include <ddrModelShortcut.h>

#include <cowList.h>
#include <omuPrimStrDictionary.h>

//
// SECTION: Forward declarations
//
class visKErrorControl;
class odpCOdbPlotOptionsCTX;
class sesCViewAnnCTX;
class visKDisplayGroupInstanceCat;
class visKDisplayGroupInstance;
class bmgCut;

enum visKDLTypeEnum
{
	visK_GroupDL = 0,
	visK_LegendDL,
	visK_ConnectorDL
};

//
// SECTION: Class definition
//

class visKSceneControl
{
private:
	visKScene* scene; // 0

	// Keep track of the current and true plot modes. The current
	// plot mode is only different from the true during a VM with fast mode on.
	odpCDisplayTypeEnm m_displayType; // 8, 2

	bool m_useDefPlotOptions; // 12
	float m_deformedMagAutoValue; // 16, 4
	float m_contourAutoMaxValue; // 20, 5
	float m_contourAutoMinValue; // 24, 6
	float m_vectorAutoMaxValue; // 28, 7
	float m_vectorAutoMinValue; // 32, 8
	float m_tensorAutoMaxValue; // 36, 9
	float m_tensorAutoMinValue; // 40, 10
	int m_vectorAutoMaxPos; // 44, 11
	int m_vectorAutoMaxElement; // 48, 12
	int m_vectorAutoMaxElementClass; // 52, 13
	int m_vectorAutoMaxPartInst; // 56, 14
	int m_vectorAutoMinPos; // 60, 15
	int m_vectorAutoMinElement; // 64, 16
	int m_vectorAutoMinElementClass; // 68, 17
	int m_vectorAutoMinPartInst; // 72, 18
	int m_tensorAutoMaxPos; // 76, 19
	int m_tensorAutoMaxElement; // 80, 20
	int m_tensorAutoMaxElementClass; // 84, 21
	int m_tensorAutoMaxPartInst; // 88, 22
	int m_tensorAutoMinPos; // 92, 23
	int m_tensorAutoMinElement; // 96, 24
	int m_tensorAutoMinElementClass; // 100, 25
	int m_tensorAutoMinPartInst; // 104, 26
	visCPlotModeCTX m_plotModeCTX; // 112
	const visCPlotModeCTX* m_curPlotModeCTX; // 4560, 570
	odpCBasicOptionsCTX m_basicOptionsCTX; // 4568
	const odpCBasicOptionsCTX* m_curBasicOptionsCTX; // 5056, 632
	odpCDisplayCTX m_displayCTX; // 5064, 633
	visKSceneState* sceneState; // 5088, 636
	// Indicates whether the model should be redrawn.
	// All errors and some warnings will prevent redraw.
	bool redrawModel; // 5096

	// indicates whether probe mode is enabled
	bool probeEnabled; // 5097

	bool drawnOrientationX; // 5098
	bool drawnOrientationY; // 5099
	bool drawnOrientationZ; // 5100

	// set probe mode options when plot mode s set to probe
	void UpdateProbeModeCTX();

	// Indicates whether surfaces should be displayed. This is dependent
	// on the current variable and the plot mode.
	bool showSurfaces; // 5101

	// Indicates whether state block should contain the refinement
	// label when in symbol plot mode
	bool m_hasContour; // 5102
	bool m_hasSymbol; // 5103
	bool m_hasOrient; // 5104

	// List of cuts defined for this view port
	visKCutDict m_cutDict; // 5112
	cowListString m_activeCutNames; // 5136
	bool m_cutMode; // 5168
	bool m_cutBbox; // 5169
	g3dPoint m_cutBBoxMin; // 5172, 1293
	g3dPoint m_cutBBoxMax; // 5188, 1297

	// free body diagram
	cowListString m_activeFreeBodyNames; // 5208
	bool m_freeBodyMode; // 5240

	cowListString m_activeStreamNames; // 5248
	bool m_streamMode; // 5280
	
	bool m_hasUndefAndDef; // 5281
	bool m_updateCategories; // 5282
	bool m_updatePlyBasedElem; // 5283
	// todo byte 5284
	// anim control variables with overlays
	QString m_curLyrPrimVarLbl; // 5288, 661; 5296; 662
	QString m_curLyrDefoVarLbl; // 5304, 663; 5312, 664
	resOutputPositionEnm m_curLyrPrimOutPos;  // 5320, 1330
	void CreateDefaultCut();

	visKErrorControl* errorControl; // 5328, 666

	// Verifies that the current variable is usable for the current plot mode.
	bool VerifyPlotMode();
	bool VerifyDeformedVariable();

	void UpdateResults();
	void UpdateFreeBody();
	void UpdateContour();

	void UpdateSymbol();
	void ComputeSymbolVectorRange();
	void ComputeSymbolTensorRange();

	void UpdateContexts();

	void UpdateFaceEdgeLists();

	void FireOdbChangedQueries();

	// Bounding box for the image to be displayed
	g3dPoint bBoxMin; // 5336, 1334
	g3dPoint bBoxMax; // 5352, 1338
	g3dPoint modelBBoxMin; // 5368, 1342
	g3dPoint modelBBoxMax; // 5384, 1346

	// min max annotations
	bool m_showMinLocation; // 5400
	bool m_showMaxLocation; // 5401
	g3dPoint m_endMin; // 5404, 1351
	g3dPoint m_endMax; // 5420, 1355
	g3dVector m_vecMin; // 5436, 1359
	g3dVector m_vecMax; // 5448, 1362
	float m_minValue; // 5460, 1365
	float m_maxValue; // 5464, 1366

	// Ted Diehl PhotoShop symmetry
	g3dXForm* mirrorXfm; // 5472, 684
	g3dXForm* mirrorXfmNM; // 5480, 685
	int numGhosts; // 5488, 1372

	void Kaleidoscope(bool mirrorXY, bool mirrorXZ, bool mirrorYZ,
		QString csysName, odpCCsysTypeEnm csysType,
		int& numGhosts, g3dXForm*&, g3dXForm*&,
		g3dPoint* bBoxMin, g3dPoint* bBoxMax);
	void FloorTile(int numX, int numY, int numZ,
		float dx, float dy, float dz,
		QString csysName, odpCCsysTypeEnm csysType,
		int& numGhosts, g3dXForm*&, g3dXForm*&,
		g3dPoint* bBoxMin, g3dPoint* bBoxMax);
	void Windmill(int axis, float angle, int numTheta,
		QString csysName, QString circCsysName,
		odpCCsysTypeEnm csysType,
		int& numGhosts, g3dXForm*&, g3dXForm*&,
		g3dPoint* bBoxMin, g3dPoint* bBoxMax);

	bool ModelHas2DElement() const;
	bool ModelHasBeamLikeElements() const;
	bool ModelHasContinuumShell() const;
	bool ModelHasARS() const;

	void CheckShapeBoundingBox(g3dPoint& bMin, g3dPoint& bMax, bool isDeformed = false);

	void CheckCutAndShrink(const odpCCommonCTX& context, bool cutMode, bool hasActiveCutObjects) const;
	void CheckIsoContourAndShrink(const odpCCommonCTX& context, const visCContourCTX&) const;
	void ComputeMinMaxPosition();

	QElapsedTimer verifyModelTimer; // 5496

	static const float radiusMinLimit;

public:
	visKSceneControl(visKScene* scn);
	visKSceneControl(visKScene* scn,
		const visKSceneControl& copy);
	~visKSceneControl();

	const visKScene* Scene() const { return scene; }
	visKSceneColor* SceneColor();

	// Maintain the catalog id of this scene's model, rather than
	// a handle to the model, as the model may be deleted with this object
	// knowing.
	void SetModel(odmModel* model);

	void SetPlotModeCTX(const odpCOdbPlotOptionsCTX& context);
	void SetPlotModeCTX(const visCPlotModeCTX& context);
	void SetDisplayCTX(const odpCDisplayCTX& ctx, bool updateFlag = true, bool refreshFlag = true);
	void SetDisplayType(odpCDisplayTypeEnm);

	const visCPlotModeCTX& scnPlotModeCTX() const { return m_plotModeCTX; }
	const visCPlotModeCTX* curPlotModeCTX() const { return m_curPlotModeCTX; }

	const odpCDisplayCTX& DisplayCTX() const { return m_displayCTX; }
	bool UseDefaultPlotOptions() const { return m_useDefPlotOptions; }
	void SetDefaultPlotOptions(bool val);

	bool ModelHasCaxaElement() const;
	bool ModelHas2DAxiSymmetricElements() const;
	bool ModelHasElementsRelatedToAxisymmetry() const;

	float DeformedMagAutoValue() const { return m_deformedMagAutoValue; }
	float ContourAutoMaxValue() const { return m_contourAutoMaxValue; }
	float ContourAutoMinValue() const { return m_contourAutoMinValue; }
	float VectorAutoMaxValue() const { return m_vectorAutoMaxValue; }
	float VectorAutoMinValue() const { return m_vectorAutoMinValue; }
	float TensorAutoMaxValue() const { return m_tensorAutoMaxValue; }
	float TensorAutoMinValue() const { return m_tensorAutoMinValue; }
	int VectorAutoMaxPos() const { return m_vectorAutoMaxPos; }
	int VectorAutoMaxElement() const { return m_vectorAutoMaxElement; }
	int VectorAutoMaxElementClass() const { return m_vectorAutoMaxElementClass; }
	int VectorAutoMaxPartInst() const { return m_vectorAutoMaxPartInst; }
	int VectorAutoMinPos() const { return m_vectorAutoMinPos; }
	int VectorAutoMinElement() const { return m_vectorAutoMinElement; }
	int VectorAutoMinElementClass() const { return m_vectorAutoMinElementClass; }
	int VectorAutoMinPartInst() const { return m_vectorAutoMinPartInst; }
	int TensorAutoMaxPos() const { return m_tensorAutoMaxPos; }
	int TensorAutoMaxElement() const { return m_tensorAutoMaxElement; }
	int TensorAutoMaxElementClass() const { return m_tensorAutoMaxElementClass; }
	int TensorAutoMaxPartInst() const { return m_tensorAutoMaxPartInst; }
	int TensorAutoMinPos() const { return m_tensorAutoMinPos; }
	int TensorAutoMinElement() const { return m_tensorAutoMinElement; }
	int TensorAutoMinElementClass() const { return m_tensorAutoMinElementClass; }
	int TensorAutoMinPartInst() const { return m_tensorAutoMinPartInst; }

	const sesCViewAnnCTX& ConstViewAnnCTX() const;

	bool SetBasicOptionsCTX(const odpCBasicOptionsCTX& context);
	void SetBasicOptionsCTXAccessed() { m_basicOptionsCTX.setAccessed(); }
	const odpCBasicOptionsCTX& scnBasicOptionsCTX() const { return m_basicOptionsCTX; }
	const odpCBasicOptionsCTX& BasicOptionsCTX() const { return *m_curBasicOptionsCTX; }
	void setPlyBased(const QString& plyName);

	visKSceneState* SceneState() { return sceneState; }
	const visKSceneState* ConstSceneState() const { return sceneState; }

	bool ShowSurfaces() const { return showSurfaces; }
	bool HasContour() const { return m_hasContour; }
	bool HasSymbol() const { return m_hasSymbol; }
	bool HasOrient() const { return m_hasOrient; }
	bool StreamPrimary() const;

	odpCDisplayTypeEnm DisplayType() const { return m_displayType; }

	bool HasUndefAndDef() const { return m_hasUndefAndDef; }

	// set and get methods for enabling probe
	void EnableProbe() { probeEnabled = true; }
	void DisableProbe(bool clearData);
	bool ProbeEnabled() const { return probeEnabled; }

	void SetDrawnOrientationX(bool value) { drawnOrientationX = value; }
	void SetDrawnOrientationY(bool value) { drawnOrientationY = value; }
	void SetDrawnOrientationZ(bool value) { drawnOrientationZ = value; }
	bool DrawnOrientationX() const { return drawnOrientationX; }
	bool DrawnOrientationY() const { return drawnOrientationY; }
	bool DrawnOrientationZ() const { return drawnOrientationZ; }

	// fills id buffer when probe mode is enabled
	void FillIdBuffer();

	// Cleanup animations
	void CleanupAnimation(bool updatePeriods);
	void DisconnectAnim() { scene->DisconnectAnim(); }
	void SetAnimOverlayAttr(
		const QString& primVarLbl,
		resOutputPositionEnm primOutPos,
		const QString& defoVarLbl
	);

	// Method to ensure that the model is valid. If it is invalid
	// a new model object is created and the previous is marked for
	// deletion. The return status indicates whether there is now
	// a valid model.
	bool VerifyModel();
	bool UpdateCurrentOdb();

	// this method is used to update the mesh editor pages with dg change
	void UpdateEditorPage() { scene->UpdateEditorPage(); }

	// This method should be called to synchronize the plot options with the model state AND
	// refresh the viewport.
	void UpdateScene(bool doRefresh = true, bool propagateException = true);
	void Refresh();
	void ExposeVP();

	// This method should be called to synchronize the plot options with the model state.
	void UpdateModel();

	void UpdateDeformedMagCTX(const float demag);
	void UpdateLimits(const float max, const float min);

	void UpdateDeformedCoord();

	void UpdateBasicOptionsCTX(const odmModel*);

	// this method is called to update the d mag setting
	void UpdateDMagSettings(g3dVector& scaleFactors) const;

	// DNOTE: This one is useful during animations
	void SyncState(bool viewMode);

	bool RedrawModel() const { return redrawModel; }
	void SetRedrawModel(bool redraw) { redrawModel = redraw; }

	visKErrorControl* ErrorControl() const { return errorControl; }

	// Return the bounding box for the image
	const g3dPoint& BBoxMin() const { return bBoxMin; }
	const g3dPoint& BBoxMax() const { return bBoxMax; }
	const g3dPoint& ModelBBoxMin() const { return modelBBoxMin; }
	const g3dPoint& ModelBBoxMax() const { return modelBBoxMax; }

	// min max
	bool ShowMinLocation() const { return m_showMinLocation; }
	bool ShowMaxLocation() const { return m_showMaxLocation; }

	const g3dVector& MinPositionVect() const { return m_vecMin; }
	const g3dPoint& MinPositionEnd() const { return m_endMin; }
	const g3dVector& MaxPositionVect() const { return m_vecMax; }
	const g3dPoint& MaxPositionEnd() const { return m_endMax; }

	float MinValue() const { return m_minValue; }
	float MaxValue() const { return m_maxValue; }

	// Ted Diehl PhotoShop symmetry
	int NumGhosts() const { return numGhosts; }
	const g3dXForm* MirrorXfm() const { return mirrorXfm; }
	const g3dXForm* MirrorXfmNM() const { return mirrorXfmNM; }

	void ClearSceneHighlight();
	// This is a temperal fix before the shrink and sweep/extrude implementation
	void CheckSweepExtrudeAndShrink(
		const visCPlotModeCTX*,
		const odpCBasicOptionsCTX*
	) const;

	void CheckRenderBeams(
		const visCPlotModeCTX*,
		const odpCBasicOptionsCTX*,
		bool cutMode,
		bool hasActiveCutObjects,
		const odpCDisplayCTX&
	) const;

	bool CheckNotSupportedForCyc(
		const odmVariable& testPrimary,
		const odpCDisplayCTX&,
		int stepIndex,
		bool userDefinedStep,
		bool = false
	) const;
	void CheckSweepStartAngleAndSymbol() const;

	bool HasActiveCoordSystem() const;
	bool UsesNonDefaultSystem() const;
	const dtuDatumCsys& GetCoordSystem(const QString& datumName) const;
	const dtuDatumCsys& GetActiveCoordSystem() const;
	QString GetActiveCoordSystemName() const;

	// access to free body diagrams
	const cowListString& ActiveFreeBodyNames() const
	{
		return m_activeFreeBodyNames;
	}

	void SetActiveFreeBodyNames(const cowListString& list);
	bool FreeBodyMode() const { return m_freeBodyMode; }

	// access to cuts

	visKCutDict& CutDict() { return m_cutDict; }
	const visKCutDict& ConstCutDict() const { return m_cutDict; }
	const cowListString& ActiveCutNames() const { return m_activeCutNames; }
	bool RenameActiveCut(const QString& oldName, const QString& newName);
	bool SetActiveCut(cowListString cutnames, bool cMode);
	void SetCutMode(bool cMode);
	bool CutMode() const { return m_cutMode; }
	bmgCut* ActiveCut(const QString& name);
	bool HasActiveCutObjects() const;
	const bmgCut* ConstCut(const QString& name) const;
	bool IsCutBbox() { return m_cutBbox; }
	bool DrawCutFreeBody() const;

	// Return the bounding box for the cut image
	const g3dPoint& CutBBoxMin() const { return m_cutBBoxMin; }
	const g3dPoint& CutBBoxMax() const { return m_cutBBoxMax; }
	g3dPoint& GetCutBBoxMin() { return m_cutBBoxMin; }
	g3dPoint& GetCutBBoxMax() { return m_cutBBoxMax; }

	void UpdateCut();
	void RenameCut(const QString& oldKey, const QString& newKey);
	void SetDefaultCut();

	void CheckCutAndRefLevel(
		const odpCBasicOptionsCTX& context,
		bool cutMode,
		bool hasActiveCutObjects
	);
	void CheckIsoContourAndRefLevel(
		const odpCBasicOptionsCTX& context,
		const visCContourCTX&
	);
	void CheckCutAndSweepExtrude(
		const odpCBasicOptionsCTX& context,
		bool cutMode,
		bool hasActiveCutObjects
	);
	void CheckIsoContourAndSweepExtrude(
		const odpCBasicOptionsCTX& context,
		const visCContourCTX&
	);
	bool CheckCutAndContourOptions(
		const visCContourCTX& context,
		bool cutMode,
		bool hasActiveCutObjects,
		bool displayError
	);
	bool CheckIsoContourAndContourOptions(
		const visCContourCTX& context,
		bool displayError
	);
	void CheckDoubleSidedShell(const visCPlotModeCTX& context);
	bool CheckCutAndCaxa(bool cutMode, bool hasActiveCutObjects, bool displayError);
	bool CheckIsoContourAndCaxa(const visCContourCTX&, bool displayError);
	bool CheckCutAndDGCTX(
		const visKDisplayGroupInstanceCat* dgCat,
		bool cutMode,
		bool hasActiveCutObjects,
		bool displayError
	);
	bool CheckIsoContourAndDGCTX(
		const visKDisplayGroupInstanceCat* dgCat,
		const visCContourCTX&,
		bool displayError
	);
	bool CheckCutCoordSys(
		const bmgCut* cut,
		const QString& cutname,
		bool displayerror
	) const;
	void CheckCsysModified(bool deleted, const QString& csysName);
	void CheckBoundingBox(g3dPoint& bMin, g3dPoint& bMax);
	void ExpandBoundingBoxIfNecessaryToAccommodatePoint(const g3dPoint& pt);
	void UpdateBBoxForOneFreeBody(
		const odmVector& resultant_force,
		const odmVector& resultant_moment,
		const odmVector& comp1_force,
		const odmVector& comp2_force,
		const odmVector& comp3_force,
		const odmVector& comp1_moment,
		const odmVector& comp2_moment,
		const odmVector& comp3_moment,
		const odmVector& centroid,
		const odmVector& origCentroid,
		float maxForceInModel,
		float maxMomentInModel
	);
	void UpdateBBoxForFreeBodyDiagram();
	float AcquireScaling(const g3dPoint& p, bool isForce) const;
	float ArrowScaleFactor(float arrowLength, float shrinkFactor, bool based_on_whole_model) const;
	void ComputeBoundingBox();

	void GetActiveElemLabels(bool useCut, bool printResults, omuPrimStrDictionary* lblDict) const;
	void GetActiveNodeLabels(bool useCut, bool printResults, omuPrimStrDictionary* lblDict) const;
};

#endif // #ifndef visKSceneControl_h