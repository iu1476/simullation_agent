/* -*- mode: c++ -*- */
#ifndef skcPDO_h
#define skcPDO_h

//
// Includes
//

// Begin local includes
#include <g3dPoint.h>
#include <g3dPlane.h>
#include <g3dXForm.h>

#include <gruHitList.h>

#include <gslPoint.h>
#include <gslVector.h>
#include <cowListInt.h>
#include <sesCPickGC.h>
#include <skcTypes.h>
#include <skcSketchDO.h>
#include <skcConstraintDisplay.h>
#include <omiBlkBitVect.h>

//
// Forward declarations
//

class skcSketch;
class skcDisplayOptions;
class skcConstraint;
class gdrASelector;
class gdrRenderer;
class gruList;
class skcGeom;
class skcEntity;
class skcVertex;
class skcDim;
class gslBBox;
class g3dColor;

//////////////////////////////////
// HitRecord.
class skcHitRecord
{
public:
	skcHitRecord();
	sesCSkcObjectType type; // 0
	int id; // 4, 1
	gslPoint point; // 8, 2
	int owner_geom_id; // 48, 12 valid if point
	skcIPFlavor ipFlavor; // 52, 13
};

COWLIST_DECL(skcHitRecord, skcHitRecordArray);

//
// Class definitions
//

class skcPDO
{
	friend class skcConstraintDisplay;

public:

	enum skcSketchType
	{
		skc_Regular = 100,
		skc_PatternPreview
	};

	enum skcSlotType
	{
		skc_Slot0 = 0,
		skc_SlotLast
	};

	skcPDO(const skcSketch* sketch, skcSketchType skType = skc_Regular);
	~skcPDO();

	//////////////////////////////////
	// Number of Sketch entities sought

	enum VertexTypes {
		Foreground = 0x1,
		Background = 0x2
	};

	enum EntityTypes
	{
		NoTypes = 0x0,
		AllTypes = sesC_Skc_VERTEX | sesC_Skc_GEOM | sesC_Skc_DIM | sesC_Skc_POINT,
		NoSubTypes = 0x0
	};

	enum RubberMode
	{
		None = 0,
		ModifyVtx,
		Line,
		Rect,
		Pnt,
		Spline,
		ArcSE,
		ArcCSE,
		Arc3Points,
		Circle,
		Ellipse,
		EllipseDisplay,
		HorDim1,
		HorDim2,
		VerDim1,
		VerDim2,
		RadDim,
		AngDim1,
		AngDim2,
		OblDim1,
		OblDim2,
		ConstructionLine2pts,
		ConstructionLineHor,
		ConstructionLineVer,
		ConstructionLineAng,
		TrimCurve,
		ExtendCurve,
		BreakCurve,
		DynamicDim,
		EllipseMajRadDim,
		EllipseMinRadDim,
		DistDim1,
		DistDim2,
		Drag
	};

	static int old_SNAP;
	//////////////////////////////////
	// Display methods
	void Draft(gdrRenderer&) const;
	void Sketch(gdrRenderer&) const;
	void DrawXYPos(gdrRenderer&) const;
	void setDrawXY(bool setxy) { _drawXY = setxy; }
	void ClearSettings();

	//////////////////////////////////
	// RubberBanding
	RubberMode GetDynamicRubberMode(const gslPoint& pt)const;

	void SetRubberMode(RubberMode mode) { rubberMode = mode; }
	RubberMode GetRubberMode()const { return rubberMode; }
	void AnchorP1(const gslPoint& pickPt) { anchorP1 = pickPt; }
	void AnchorP2(const gslPoint& pickPt) { anchorP2 = pickPt; }
	void AnchorV1(const gslVector& dir) { anchorV1 = dir; }
	void Motion(const g3dPoint& cursorPos) { cp = cursorPos; }

	g3dPoint GetMotion() const { return cp; }
	/// in sketch coordinate space
	gslPoint GetMousePosition() const { return *mouse; }

	void AnchorNthPoint(int, const gslPoint&);
	void SetNmrAnchors(int n) { nmrAnchorPoints = n; }
	void DisableRubberbanding(bool b) { disableRubberbanding = b; }

	// Rubberbanding for dimensions
	void AnchorVtx(int index, const skcVertex* v)
	{
		skv[index] = v;
	}

	void AnchorGeom(int index, const skcGeom* g)
	{
		geom[index] = g;
	}

	//////////////////////////////////
	// Pick Control
	void SetPickFilter(uint = AllTypes, uint = NoSubTypes, bool PickOne = true);
	uint GetPickFilter() const { return pickFilter; }
	void SetPreSelectOn(bool onoff); // { preSelectionIsOn = onoff; }
	void SetSnapToGridOn(bool onoff) { snapToGrid = onoff; }
	void SetSelectByChainOn(bool onoff) { doSelectByChain = onoff; }
	bool GetPreSelectOn() { return preSelectionIsOn; }
	bool GetSnapToGridOn() { return snapToGrid; }

	//////////////////////////////////
	// Pick Methods
	void Pick(gdrASelector&);
	void PreSelect(gdrASelector&);

	void ClearSelection();
	void AppendSelection(const skcHitRecord&);
	void RemoveSelection(const skcHitRecord&);
	void RepopulateHitlist();

	//////////////////////////////////
	// Misc Utils
	void Load();
	void Rebuild(); ///< recreates the display representation

	// if getOriginal is false, will add default bbox if no geoms found,
	// will offset for axisymm case, etc.
	gslBBox GetBBox(bool getOriginal) const;

	const skcSketch* GetSketch() const { return _sketch; }
	void SetSketch(const skcSketch* sk);

	const skcSketchDO& GetSketchDO()const { return _sketchDO; }
	skcSketchDO& GetSketchDO() { return _sketchDO; }

	void SetInvisibleInstanceIds(const cowListInt& ids)
	{
		invisibleInstances = ids;
	}

	bool IsArcAntiClockwise() const { return isArcAntiClockwise; }

	bool& DeSelecting() { return deSelecting; }

	void SetHitList(gruHitList* hitList) { _hitList = hitList; }
	void SetSelectionsArray(skcHitRecordArray* arr) { report = arr; }
	void Highlight();
	void HighlightHit(const skcHitRecord& hit, bool tf);

protected:

private:
	bool PreselectOnPoint(gdrASelector& as);
	bool PreselectOnCurve(gdrASelector& as);
	bool PreselectPointOnGeomAndGrid(const skcDisplayGeom* dispGeom,
		skcIPFlavor ipFlavor,
		const gslPoint& nearPt,
		gdrASelector& as);

	void DrawPreselectedGeom(gdrRenderer& sketcher,
		int index) const;

	bool IsGeomChainable(int index) const;

	void ReservedIP(const gslPoint& p1,
		skcIPRules rule,
		skcIPFlavor flavor,
		int owner_geom_id);

	void DrawSymbol(gdrRenderer& sketcher,
		const QString& txt,
		const g3dPoint& p,
		const gslVector& rubberLine,
		float length) const;

	////////////////
	// Make this next class a friend

   // HACK - for now make it public - Sameer
public:

	class Hit;
	friend class Hit;

	class Hit : public gruHitList::Hit
	{
	public:

		Hit(skcHitRecord, skcPDO&);
		~Hit();

		gruHitList::Hit* Copy() const;

		void Report(int highlightLevel);
		void Highlight(bool tf, int highlightLevel);
		bool HitDetected(gdrASelector&);

		skcHitRecord comp; // 24, 8
		skcPDO& spdo; // 80, 10
	};

private:
	///////////////////////////
	// Mapping utilities
	g3dPoint MapCursorToWorld(gdrRenderer&) const;
	g3dPoint MapCursorToSketchG3D(gdrRenderer&) const;
	gslPoint MapCursorToSketchGSL(gdrRenderer&) const;
	// returns true if it was successful in moving to grid point based on zone
	bool GravitateToGrid(const gslPoint& p, gdrRenderer&, gslPoint& gridPoint,
		bool ignoreZone = false) const;
	float ScreenLengthToWorldLength(gdrRenderer&,
		float screenlength,
		const g3dPoint& pnt) const;

	///////////////////////////
	// Internal drawing routines
	void GetHiddenGeomsAndVerts(omiBlkBitVect& hiddenGeomIds, omiBlkBitVect& hiddenVertIds) const;
	void DrawGeoms(gdrRenderer&, const omiBlkBitVect& hiddenGeomIds) const;
	void DrawDim(gdrRenderer&, const skcDim* dim,
		bool forPicking = false)const;
	void DrawDims(gdrRenderer&, const omiBlkBitVect& hiddenGeomIds,
		const omiBlkBitVect& hiddenVertIds) const;
	void DrawVertices(gdrRenderer&, const omiBlkBitVect& hiddenVertIds) const;
	void DrawIDs(gdrRenderer&, const omiBlkBitVect& hiddenGeomIds,
		const omiBlkBitVect& hiddenVertIds) const;
	void DrawGrid(gdrRenderer&) const;
	void DrawConstraints(gdrRenderer& renderer, const omiBlkBitVect& hiddenGeomIds,
		const omiBlkBitVect& hiddenVertIds) const;
	void DrawConstraint(gdrRenderer& renderer,
		const skcConstraint* con) const;

	void DrawRubberbandEntities(gdrRenderer&)const;

	void FindClosestIntersection(gdrASelector& as,
		const gslPoint& nearPt,
		const cowListInt& geomIds,
		gslPoint& closestPoint,
		int& closestGeomId);


	///////////////////////////

	void GenerateGrid();

	// visibility
	bool IsGeomVisible(const skcGeom* geom) const;
	bool IsVertVisible(const skcVertex* skv) const;
	cowListInt invisibleInstances; // 0, 0

	///////////////////////////
	// corresponding skcSketch
	const skcSketch* _sketch; // 32, 4
	const skcDisplayOptions* _displayOptions; // 40, 5
	skcSketchDO _sketchDO; // 48
	skcConstraintDisplay _conDisplay; // 376

	///////////////////////////
	// Modeling transform
	g3dXForm mxform; // 416, 52

	///////////////////////
	// Operational state - mainly for picking
	uint pickFilter; // 480, 120
	uint subtypeFilter; // 484, 121
	bool pickOne; // 488
	bool showVertices; // 489

	///////////////////////
	// Work plane and cursor position
	g3dPoint cp; // 492, 
	g3dPlane workPlane; // 508, 127

	// PreSelected item
public: // HACK - for now - Sameer
	skcHitRecord preSelection; // 536
	skcIPRules preSelectionRule; // 592
	bool preSelectionValid; // 596
	bool preSelectionIsOn; // 597

private:
	///////////////////////
	// snap to grid
	bool snapToGrid; // 598

	///////////////////////
	// rubber info
	RubberMode rubberMode; // 600, 150
	bool disableRubberbanding; // 604, 604
	gslPoint anchorP1; // 608, 76
	gslPoint anchorP2; // 648, 81
	gslArrayPoint anchorPoints; // 688
	int nmrAnchorPoints; // 736, 184
	gslVector anchorV1; // 744, 93
	bool _drawXY; // 776, 776 if true draw xy coords.

	// arc CW/CCW direction info
	void FindArcDirection(
		gdrRenderer& sketcher,
		const gslPoint& arc_sp,
		const gslPoint& arc_cp) const;

	gslVector arcDirn; // 784, 784

	bool wasLastPtInTheZone; // 816, 816
	g3dPoint anchoredCursor; // 820
	bool isArcAntiClockwise; // 836, 836

	// secondary cursor position, ptr so it can be set in a const function
	gslPoint* mouse; // 840

	bool doSelectByChain; // 848

	// selected vertices/geoms used in dimensioning
	const skcVertex* skv[2]; // 856
	const skcGeom* geom[2]; // 872

	///////////////////////
	// Selection List
	skcHitRecordArray* report; // 888, 111 set from outside, pdo does not own it
	gruHitList* _hitList; // 896, 112 set from outside, pdo does not own it
	bool deSelecting; // 904, 904 deselection going on?


	///////////////////////
	// Hidden
	skcPDO(const skcPDO&);
	skcPDO& operator=(const skcPDO&);
	int operator==(const skcPDO&) const;
	int operator!=(const skcPDO&) const;

	skcSketchType sketchType; // 908, 227
};

#endif // #ifdef skcPDO_h