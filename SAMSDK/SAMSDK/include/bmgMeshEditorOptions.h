/* -*- mode: c++ -*- */
#ifndef bmgMeshEditorOptions_h
#define bmgMeshEditorOptions_h

// Begin local includes
#include <qglobal.h>
// Forward Declarations

class bmgMeshEditor;
class gdyCompositeHitSet;

class bmgMeshEditorOptions
{

public:
    bmgMeshEditorOptions() {};
    bmgMeshEditorOptions(bmgMeshEditor* editor);
    virtual ~bmgMeshEditorOptions() {}

    virtual bool HighlightHitSet(
        const gdyCompositeHitSet* hitset,
        bool tf, 
        uint level = 0
    ) = 0;

protected:
    bmgMeshEditor* meshEditor; // 8, 1

private:

    bmgMeshEditorOptions(const bmgMeshEditorOptions&) {}
    bmgMeshEditorOptions& operator = (const bmgMeshEditorOptions&) { return *this; }

};

#endif /* bmgMeshEditorOptions_h */