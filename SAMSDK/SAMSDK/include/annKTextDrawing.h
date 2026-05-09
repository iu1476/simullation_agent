// -*- Mode: C++ -*-
#ifndef annKTextDrawing_h
#define annKTextDrawing_h

// Begin local includes
#include <annCText.h>
#include <gruText3D.h>
#include <g3dColor.h>
#include <cowList.h>

// Forward declarations
class gdrASelector;
class gdrRenderer;
class g3dCamera;

// This structure represents a single line in the multiline text drawing.
class annKTextDrawingLine
{
public:
    annKTextDrawingLine() {}
    annKTextDrawingLine(const gruText3D& text) : text3d(text) {}

    gruText3D text3d;
    double width;
};

COWLIST_ITER_DECL(annKTextDrawingLine, annKListTextDrawingLine);

// This class encapsulates drawing of a text annotation
class annKTextDrawing
{
public:
    annKTextDrawing(const annCText& text);

    // Camera and Xform are used for computation of 3D-based anchor locations.
    void Draft(gdrRenderer& renderer, const g3dCamera& camera, const g3dXForm& xform);
    int Select(gdrASelector& renderer, const g3dCamera& camera, const g3dXForm& xform, bool handle);
    void Highlight(gdrRenderer& renderer, const g3dCamera& camera, const g3dXForm& xform,
        const g3dVector& offset = g3dVector());
    void DrawHandles(gdrRenderer& renderer, const g3dCamera& camera, const g3dXForm& xform);

    double GetWidth() const;
    double GetHeight() const;

private:
    void Initialize();
    void SplitLines(const QString& text);
    void MeasureLines();
    bool ComputeLocation(gdrRenderer& renderer, const g3dCamera& camera, const g3dXForm& xform,
        const g3dVector& offset = g3dVector());
    void DraftBackground(gdrRenderer& renderer);
    void DraftBox(gdrRenderer& renderer);
    void DraftText(gdrRenderer& renderer);
    void DraftTextLine(double x, double y, annKTextDrawingLine& line, gdrRenderer& renderer);
    void DraftHandle(gdrRenderer& renderer);
    void DraftAnchor(gdrRenderer& renderer);
    void SetContrastMode(gdrRenderer& renderer);

    const annCText& m_text; // 0, 0
    annKListTextDrawingLine m_lines; // 8
    g3dColor m_textColor; // 40, 10; 44, 11; 48, 12; 52, 13
    g3dColor m_boxColor; // 56, 14;
    g3dColor m_backgroundColor; // 72
    g3dXForm m_baseXform; // 88
    double m_margin; // 152, 19
    double m_lineHeight; // 160, 20
    double m_descent; // 168, 21
    double m_fontScale; // 176, 22
    double m_width; // 184, 23
    double m_blX; // 192, 24
    double m_blY; // 200, 25
    bool m_useStyle; // 208

    g3dPoint m_anchor; // 212, 53
    g3dPoint m_referencePoint; // 228, 57
};

#endif