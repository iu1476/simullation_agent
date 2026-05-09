/* -*- mode: c++ -*- */
#ifndef visKScene_h
#define visKScene_h

//
// Begin local includes
//
#include <gdyBaseScene.h>
#include <g3dColorArray.h>
#include <odpCEnums.h>
#include <dgbCEnums.h>
#include <dtsCEnums.h>
#include <expLeaf.h>
#include <gdyCompositeHit.h>
#include <gdrRenderer.h>

#include <cowListString.h>

#include <cowList.h>
#include <cowListInt.h>
#include <g3dPoint.h>
#include <dtuDatumCsys.h>


#include <visKSceneColor.h>
#include <visKCoupling.h>
#include <typTypeTag.h>

//
// SECTION: Forward declarations
//
class g3dSphere;
class g3dPoint;
class visKSceneControl;
class visKContourLegend;
class visKTensorLegend;
class visKDeformedLegend;
class visKOrientLegend;
class visKStateBlock;
class visKTitleBlock;
class gdyEditor;
class gdyCompositeHitSet;
class odaOdbIntObj;
class odiKAssembly;
class odmModel;
class odmInstance;
class rgnCSetData;
class gdyDisplayRep;
class visKDisplayGroupInstance;

//
// SECTION: Class definition
//

struct visKProbeHighlightInfo
{
	const odmInstance* partInstance; // 0
	int nodeId; // 8, 2
	int classId; // 12, 3
	int classElemId; // 16, 4
	cowListString ownerNames; // 24

	visKProbeHighlightInfo()
	{
		partInstance = 0;
		nodeId = -1;
		classId = -1;
		classElemId = -1;
	}
};

OMIBTREE_DECL(int, visKProbeHighlightInfo, visKProbeHighlightInfoMap);

class visKScene : public gdyBaseScene
{
public:
	visKScene(int vp);
	// Copy method to copy the current scene but associate it with the
	// specified viewport.
	visKScene(int vp,
		const QString& layerName,
		const visKScene& copy);
	~visKScene();

	// Type identification (not for messaging)
	virtual typTypeTag DynTypeId() const;
	static typTypeTag TypeId();

	//////////////////
	// Access this scene's control
	visKSceneControl* Control() { return control; }
	const visKSceneControl* ConstControl() const { return control; }

	//////////////////
	// check if mapped
	bool IsMapped() const { return mapped; }
	void Map();
	void Unmap();
	void Refresh();
	void DisplayOptionsUpdate();
	void ViewAnnOptionsUpdate(bool bRefresh = true);
	void Resize(float width, float height);

	void SketchCB(gdrRenderer&);
	void DraftCB(gdrRenderer&);
	void PaintCB(gdrRenderer&);
	void ApplyMovingCamera(bool& stateSynchronized, bool viewMode);
	void ASelectCB(gdrASelector&);
	void DSelectCB(gdrASelector&);
	void RenderCB(gdrRenderer&, bool bViewDynamicsOn);
	void Highlight(gdrRenderer& r);

	virtual void SetCamera(const g3dCamera&);
	virtual void SetCameraNoRefresh(const g3dCamera&);
	virtual void SetCameraProjection(g3dProjectionEnum eProjection);

	void ViewDynamicsOn();
	void ViewDynamicsOff();
	void ResetCamera();
	void UpdateExtent(const g3dPoint& bBoxMin,
		const g3dPoint& bBoxMax);

	virtual void GetBoundingVolumeWorldCoords(
		g3dBoundingVolume* pBoundingVolume) const;
	// This method sets the bouding volume passed in with
	// a set of vertexes in world coordinates that define
	// a bounding box enclosing the model
	// 
	// 
	// TO DO: The GetExtent method retrieves the scene bounding sphere
	// which might not be the same as the model 'bounding sphere'
	// It is necessary to check whether that scene bounding sphere 
	// can be replaced by a g3dPoint representing the scene center.

	bool BestFitOverride();
	void SetModel(odmModel*);

	// Force a refit of camera (used when resetting the model or bestfit)
	void SetForceCameraReFit(const bool value = true) { forceCameraReFit = value; }
	// Force reset of camera (both fit and location)
	void SetForceCameraReset(const bool value = true) { forceCameraReset = value; }

	bool IsAnimationLoaded() const;
	bool FrameInc(int fIdx);
	bool FrameDec(int fIdx);
	bool Frame(int frame, float frameValue);
	void CheckCurrentFrame();

	void AnimationEndCB();
	int GetNumActiveFrames() const;
	bool GetAnalysisPeriod(float&, float&) const;
	// Probe methods
	int Probe(const g3dPoint& mousePos);
	void FillIdBuffer();
	void ReleaseMapId();

	//////////////////
	// Editor Access
	gdyEditor* Editor();

	//////////////////
	// Update notifications
	// Highlighting methods.
	void HighlightQuery(const gdyCompositeHitSet& hitset);

	void HighlightForDG(const cowListString&,
		dgbCHighlightMethodEnm,
		const QString& instName,
		bool tf);

	void HighlightForIds(dgbCHighlightMethodEnm,
		omuPrimTuple&,
		bool tf);

	void HighlightStressLine(const cowListString&);
	void ClearHighlights();

	void HighlightProbeEntity(
		const odmInstance* partInstance,
		int id1, 
		int id2
	);
	void ClearProbeHighlights();

	void HighlightPointPath(const g3dListPoint& pointList,
		const cowListInt& labelsList);

	void HighlightFreeBody(int meshIndex,
		const omiBlkBitVect& elements,
		const omiBlkBitVect& nodes);

	void ClearPathHighlights();

	void HighlightForDiagnostics(
		dtsCHighlightMethodEnm highlightMethod,
		cowListInt& nodeLabels,
		cowListString& nodeInstNames,
		cowListInt& elemLabels,
		cowListString& elemInstNames
	);

	bool SpecialFlag() const { return specialFlag; }

	// picking editors handling
	void UpdatePickingEditors();
	void InvalidatePickingEditors();
	void UpdateEditorPage();
	bool ProcessingRefresh() { return processingRefresh; }
	void SetOdbFileChanged(const bool value = true) { odbFileChanged = value; }

	// pick step used during rotation about a point
	virtual modCPickStep* getPickPointStep(int seq);
	virtual modCPickStep* getPickStep(const sesCPickGC& args, int seq);

	void SetCameraOnCsys(bool val) { cameraOnCsys = val; }

	// This method returns whether the model is shaded or not.
	// The name of the method may not reflect the exact behaviour.
	// The display groups may have different render styles and can not 
	// return a unique value.
	// The method was created to get the lighting for VRML.
	// For multiple display groups, the renderstyle will return the
	// last display group render style if shaded is not encountered in the
	// loop.
	sesCRenderStyleEnm GetRenderStyle(); // Please see the implementation
	// before you use this method

	bool IsTextureRequired() const;

	void UpdateSetHighlightList(gdyCompositeHitSet& hitset,
		const rgnCSetData&,
		dgbCHighlightMethodEnm) const;
	void UpdateDGHighlightList(gdyCompositeHitSet& hitset,
		const cowListString& labelList);
	void UpdateFreeBodyHighlightList(gdyCompositeHitSet& hitset,
		const cowListString& labelList);
	void UpdateCsysHighlightList(gdyCompositeHitSet& hitset,
		const cowListString& labelList,
		dgbCHighlightMethodEnm highMethod);

	smgSceneColor* SceneColor() { return _sceneColor; }
	void SetSceneColor(visKSceneColor* sceneColor) { _sceneColor = sceneColor; }
	bool GetFacetNormalsNeededFlag() { return false; }

	virtual void setRotationCenter(const g3dPoint& pick, omuPrimTuple& node);
	virtual g3dPoint getRotationCenter() const;

	void UpdateExpTreeForCsys(const QString& name, bool add);

	virtual void unpackRotationCenter(const QString&,
		int ndLbl,
		g3dPoint& pt,
		omuPrimTuple&) const;
	void ShowDisplayGroup(omuArguments& args) const;

	void ClearCouplingSymbols() { if (CouplingObj) CouplingObj->ClearCouplingSymbols(); }

public:
	void SetModelAndDisplay(odmModel*);
	void SetModelAndDisplay(const QString& name) { odbName = name; }
	const QString& GetModel() const { return odbName; }

private:
	void SketchPathHighlight(gdrRenderer& sketcher,
		const g3dListPoint&,
		bool labels = true);
	void UseDepthTest();

	bool ConvertToPoint(QString, g3dPoint&, int&);

	// coupling object
	visKCoupling* CouplingObj; // 1216, 152

	void UpdateLabelHighlightList(gdyCompositeHitSet& hitset,
		const cowListString& labelList,
		odiKBaseInstanceShortcut piSC,
		dgbCHighlightMethodEnm
	);

	void UpdateDiagnosticHighlightList(gdyCompositeHitSet& hitset,
		gdyCompHitType hitType,
		cowListInt& labels,
		cowListString& instNames);

	visKProbeHighlightInfo probeHighlightObj; // 1224, 153
	visKProbeHighlightInfoMap probeHighlightObjMap; // 1280
	cowListInt pathLabelList; // 1352
	g3dListPoint pointPathHighlightList; // 1384, 346
	g3dListPoint interHighlightList; // 1416
	omiBlkBitVect constraintHilites; // 1448
	//////////////////
	// Scene data 
	visKSceneControl* control; // 1504, 188 intrinsic
	visKContourLegend* contourLegend; // 1512, 189
	visKTensorLegend* tensorLegend; // 1520, 190
	visKDeformedLegend* deformedLegend; // 1528, 191
	visKOrientLegend* orientLegend; // 1536, 192
	visKStateBlock* stateBlock; // 1544, 193
	visKTitleBlock* titleBlock; // 1552, 194
	visKSceneColor* _sceneColor; // 1560, 195

	bool sketchWasCalled; // 1568
	bool mapped; // 1569
	bool lastTimeCameraWasMoving; // 1570

	// Used to indicate an interrupt has been detected.
	// This is used as a temporary work around to allow
	// the graphics media to finish the rendering (i.e.
	// post the partially rendered image) so that the
	// FastMode image can be drawn in a new buffer.
	bool detectedInterrupt; // 1571
	// todo, bool 1572
	bool clearedHighlight; // 1573
	dgbCHighlightMethodEnm prevHighlightMethodEnm; // 1576, 394
	dtsCHighlightMethodEnm prevDiagnosticHighlightMethodEnm; // 1580, 395

	// Used to trap recursive interrupt calls.
	bool processingInterrupt; // 1584
	// Used to trap recursive refresh calls.
	bool processingRefresh; // 1585
	bool odbFileChanged; // 1586

	bool forceCameraReFit; // 1587
	bool forceCameraReset; // 1588

	gdyEditor* odb_editor; // 1592, 199

	// members for picking handling
	gdyDisplayRep* dispRep; // 1600, 200
	bool hasUpdatedPickingEditors; // 1608

	// rotation center members
	int m_rotationCenterPiId; // 1612, 403
	int m_rotationCenterNodeId; // 1616, 404

	// probe members
	int mapId; // 1620, 405
	bool fillIdBuffer; // 1624
	// Display list for dynamics members
	gdrDLId uDynamicsDL; // 1632, 408; 1636, 409; 1640, 410, 1648, 206
	odpCShpRenderStyleEnm eRenderStyleDL; // 1656, 414
	bool bSkipDeleteDL; // 1660

	///////////////////
	// Utility methods
	// Set the renderer's camera to the viewport coorindate system 
	// (origin = lower left)
	void UseVPCamera(gdrRenderer& renderer);
	void DrawAnimationAnnotation(gdrRenderer&) const;
	bool ErrorDetected(gdrRenderer&);

	bool useDepthTest; // 1661
	void FinalizeScene(gdrRenderer&);
	void DrawMinMaxLocation(gdrRenderer&) const;

	bool specialFlag; // 1662
	dtuDatumCsys savedTriadForCamera; // 1664
	bool cameraOnCsys; // 2008
	QString old_cameraCsysName; // 2016, 252; 2024, 253

	// state of highlight
	bool m_diagHighlight; // 2032


	QString odbName; // todo, use for temporary
	//////////////////
	// Hidden
	visKScene(const visKScene&);
	visKScene& operator=(const visKScene&);
	int operator==(const visKScene&) const;
	int operator!=(const visKScene&) const;
};

#endif // #ifdef visKScene_h