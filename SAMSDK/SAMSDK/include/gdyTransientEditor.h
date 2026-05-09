/* -*- mode: c++ -*- */
// gdyTransientEditor.h
// An editor to draw transients (e.g., arrows).
#ifndef gdyTransientEditor_h
#define gdyTransientEditor_h

// Begin local includes

#include <omuVarrayPtr.h>
#include <gdrDraftGC.h>
#include <gdrPaintGC.h>
#include <g3dPoint.h>
#include <g3dColor.h>
#include <gruListArrowCOW.h>
#include <gruListCircleCOW.h>
#include <gruListSphereCOW.h>
#include <gruListSymbolCOW.h>
#include <gruListTriadCOW.h>
#include <gruListStLineCOW.h>
// End local includes

class gruArrow;
class gruCircle;
class gruSphere;
class gruSymbol;
class gruTriad;
class gruStLine;
class g3dPoint;
class g3dColor;
class g3dLine;
class gdrRenderer;
class gdyEditor;

class gdyTransientEditor
{
public:
    // Dont worry whats already been drawn, just get rid of it
    void ClearAll();

    /////////////////////////////////////
    // Access to arrows for clients.
    uint NumArrows() const;
    const gruArrow& Arrow(uint) const;    // 0 .. N-1
    void AddArrow(const gruArrow&, const g3dColor* c = 0);
    void AddArrows(const gruListArrowCOW&);
    void ClearArrows();

    /////////////////////////////////////
    // Access to circles for clients.
    uint NumCircles() const;
    const gruCircle& Circle(uint) const;    // 0 .. N-1
    void AddCircle(const gruCircle&);
    void AddCircles(const gruListCircleCOW&);
    void ClearCircles();

    /////////////////////////////////////
    // Access to spheres for clients.
    uint NumSpheres() const;
    const gruSphere& Sphere(uint) const;    // 0 .. N-1
    void AddSphere(const gruSphere&, const g3dColor* c = 0);
    void AddSpheres(const gruListSphereCOW&);
    void ClearSpheres();

    /////////////////////////////////////
    // Access to symbols for clients.
    uint NumSymbols() const;
    const gruSymbol& Symbol(uint) const;    // 0 .. N-1
    void AddSymbol(const gruSymbol&);
    void AddSymbols(const gruListSymbolCOW&);
    void ClearSymbols();

    /////////////////////////////////////
    // Access to symbols for clients.
    uint NumTriads() const;
    gruTriadCOW Triad(uint) const;          // 0 .. N-1
    void AddTriad(const gruTriad&);
    void AddTriads(const gruListTriadCOW&);
    void ClearTriads();

    /////////////////////////////////////
    // Access to points and lines for clients.
    void AddPoint(const g3dPoint&);
    void ClearPoints();
    void AddLine(const g3dPoint&, const g3dPoint&);
    void AddLines(const gruStLine&);
    void ClearLines();
    uint NumLines() const;
    const gruStLine& Line(uint) const;    // 0 .. N-1

    /////////////////////////////////////
    // Interface for gdyEditor.
    gdyTransientEditor(gdyEditor*);
    ~gdyTransientEditor();
    void Draft(gdrRenderer&) const;
    void Paint(gdrRenderer&) const;

    /////////////////////////////////////
    // Interface for to set defaults (color, linestyle,...)
    void SetDefaultGC();
    void SetDraftGC(gdrDraftGC draft) { _draft_gc = draft; }
    void SetPaintGC(gdrPaintGC paint) { _paint_gc = paint; }

private:
    /////////////////////////////////////
    // Copy constructor and assignment not allowed.
    gdyTransientEditor(const gdyTransientEditor&);
    gdyTransientEditor& operator=(const gdyTransientEditor&);

    void Draw(gdrRenderer&) const;

    /////////////////////////////////////

    omuVarrayPtr _points;   // 0, 0 g3dPoint*
    gruListArrowCOW _arrows; // 32
    gruListCircleCOW _circles; // 64
    gruListSphereCOW _spheres; // 96
    gruListSymbolCOW _symbols; // 128
    gruListTriadCOW _triads; // 160
    gruListStLineCOW _lines; // 192
    gdrDraftGC _draft_gc; // 224
    gdrPaintGC _paint_gc; // 280

};

#endif /* gdyTransientEditor_h */