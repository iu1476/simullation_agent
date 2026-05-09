/* -*- mode: c++ -*- */
#ifndef ptsKShellThicknessPDO_h
#define ptsKShellThicknessPDO_h

// Begin local includes

#include <gdyPDO.h>
#include <cowMap.h>
#include <sesCDisplayOptions.h>
#include <utlBtreeString2Int.h>
#include <gdrRenderer.h>

class ftrPrimaryObject;
class gdrASelector;
class dgpKScene;
class ptoKPart;
class omiBlkBitVect;
class ptsKShellThicknessEditor;
class bmgElemColorTable;
class bmeMesh;

class ptsKShellThicknessPDO : public gdyPDO
{
public:
    // Constructor, destructor
    ptsKShellThicknessPDO(int instId, const ptsKShellThicknessEditor*);
    ~ptsKShellThicknessPDO();

    // Display interface
    void Draft(gdrRenderer&);
    void Paint(gdrRenderer&);

    virtual void DrawHighlights(gdrRenderer& r) {}
private:

    void ClearData();
    void DrawShellThickness(gdrRenderer&);
    //void RenderMesh(gdr_Renderer&);
    bool Displayed()const;
    void GetMesh();
    void SetTransform(gdrRenderer&)const;
    void SetBBox()const;
    void DrawFacets(gdrRenderer&);
    void DrawEdges(gdrRenderer&);

    const ptsKShellThicknessEditor* m_shellThicknessEditor; // 24, 3
    int m_instId; // 32, 8
    int m_dispTS; // 36, 9

    const int m_nMesh; // 40, 10
    bmeMesh* m_dispMesh[2]; // 48, 6; 56, 7
    bmgElemColorTable* m_colorTable[2]; // 64, 8; 72, 9
    // todo, bool 80
    // todo, int 84, 21
    bool m_hasTranslucency[2]; // 88; 89

    // todo, cowListInt instIds; // 96
    // todo, omuVarrayPtr m_ShellColors; // 128

    gdrDLId m_idWire;
    gdrDLId m_idHiddenFacets;
    gdrDLId m_idHiddenEdges;
    gdrDLId m_idShadedFacets;
    gdrDLId m_idShadedEdges;
};

#endif /* ptsKShellThicknessPDO_h */