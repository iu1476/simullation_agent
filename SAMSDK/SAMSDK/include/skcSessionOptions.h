/* -*- mode: c++ -*- */
#ifndef skcSessionOptions_h
#define skcSessionOptions_h

//
// Begin Local Includes
//
#include <omiSingleton.h>
#include <sesCPickGC.h>
#include <cowListInt.h>
#include <skcTypes.h>
#include <gslPoint.h>

//
// Class definition
//
enum skcSketchPlacementOptions
{
    skc_SketchAutoOrigin = 1,
    skc_SketchDynamicOrigin,
    skc_SketchSessionOrigin
};


class skcSessionOptions : public omiSingleton<skcSessionOptions>
{
    friend class omiSingleton<skcSessionOptions>;
public:
    double GetSnapRadius()const { return _snapRadius; }
    void SetSnapRadius(double snapRadius) { _snapRadius = snapRadius; }

    bool GetSnapToGrid()const { return _snapToGrid; }
    void SetSnapToGrid(bool tf) { _snapToGrid = tf; }

    bool GetPreSelectOn()const { return _preSelectOn; }
    void SetPreSelectOn(bool preSelectOn) { _preSelectOn = preSelectOn; }

    int GetNumMinorGridIntervals() const { return _numMinorGridIntv; }
    void SetNumMinorGridIntervals(int num) { _numMinorGridIntv = num; }

    // When SetUndoMark() is called on the Sketch, should it save a copy of
    // the sketch?
    // this may be temporarily disabled by changing the following bool)
    bool GetSaveUndoSketch()const { return _saveUndoSketch; }
    void SetSaveUndoSketch(bool tf) { _saveUndoSketch = tf; }

    const cowListInt& GetAutoConstrainOptions()const { return _autoConstrainOptions; }
    void SetAutoConstrainOptions(const cowListInt& opts) { _autoConstrainOptions = opts; }

    const cowListInt& GetAutoDimensionOptions()const { return _autoDimensionOptions; }
    void SetAutoDimensionOptions(const cowListInt& opts) { _autoDimensionOptions = opts; }

    double GetAutoConstrainLinTolerance()const { return _autoConLinTolerance; }
    void SetAutoConstrainLinTolerance(double tol) { _autoConLinTolerance = tol; }

    double GetAutoConstrainAngTolerance()const { return _autoConAngTolerance; }
    void SetAutoConstrainAngTolerance(double tol) { _autoConAngTolerance = tol; }

    bool GetDisplayDimensions()const { return _displayDimensions; }
    void SetDisplayDimensions(bool tf) { _displayDimensions = tf; }

    bool GetDisplayConstraints()const { return _displayConstraints; }
    void SetDisplayConstraints(bool tf) { _displayConstraints = tf; }

    bool GetDisplayDimensionsName()const { return _displayDimensionsName; }
    void SetDisplayDimensionsName(bool tf) { _displayDimensionsName = tf; }

    bool GetAddImpliedConstraints() const { return _addImpliedConstraints; }
    void SetAddImpliedConstraints(bool tf) { _addImpliedConstraints = tf; }

    skcSolutionType GetDragSolutionType()const { return _dragSolutionType; }
    void SetDragSolutionType(skcSolutionType typ) { _dragSolutionType = typ; }

    void SetEditSolutionType(skcSolutionType typ) { _editSolutionType = typ; }
    skcSolutionType GetEditSolutionType()const { return _editSolutionType; }

    bool GetConstructionDisplayOn()const { return _constructionDisplayOn; }
    void SetConstructionDisplayOn(bool tf) { _constructionDisplayOn = tf; }

    uint GetMaxNumberOfCoplanarEdgesToProject() const { return _maxNumberOfCoplanarEdgesToProject; }
    void SetMaxNumberOfCoplanarEdgesToProject(uint num) { _maxNumberOfCoplanarEdgesToProject = num; }

    skcSketchPlacementOptions GetSketchPlacementOptions()const { return _sketchPlacementOpts; }
    void SetSketchPlacementOption(skcSketchPlacementOptions in) { _sketchPlacementOpts = in; }

    const gslPoint* GetSketchPlacementOrigin() const { return _sketchPlacementOrigin; }
    void SetSketchPlacementOrigin(const gslPoint& in);

private:
    skcSessionOptions();

    bool              _preSelectOn; // 0, 0
    bool              _snapToGrid; // 1, 1
    double            _snapRadius; // 8, 1
    bool              _saveUndoSketch; // 16
    cowListInt _autoConstrainOptions; // 24
    cowListInt _autoDimensionOptions; // 56
    double             _autoConLinTolerance; // 88, 11
    double             _autoConAngTolerance; // 96, 12

    bool               _displayDimensions; // 104
    bool               _displayConstraints; // 105
    bool               _displayDimensionsName; // 106

    bool _addImpliedConstraints; // 107

    skcSolutionType _dragSolutionType; // 108, 27 for DCM
    skcSolutionType _editSolutionType; // 112, 28 for DCM    

    bool _constructionDisplayOn; // 116

    uint _maxNumberOfCoplanarEdgesToProject; // 120, 30
    int  _numMinorGridIntv; // 124, 31

    skcSketchPlacementOptions _sketchPlacementOpts; // 128, 32
    gslPoint* _sketchPlacementOrigin; // 136, 17
};

#endif  // #ifdef skcSessionOptions_h
