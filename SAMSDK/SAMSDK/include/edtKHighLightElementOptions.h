/* -*- mode: c++ -*- */
#ifndef edtKHighLightElementOptions_h
#define edtKHighLightElementOptions_h

// Begin local includes
#include <bmgMeshEditorOptions.h>

class edtKHighLightElementOptions : public bmgMeshEditorOptions
{

public:
    edtKHighLightElementOptions() {};
    edtKHighLightElementOptions(bmgMeshEditor* editor);

    virtual ~edtKHighLightElementOptions() {}

    virtual bool HighlightHitSet(
        const gdyCompositeHitSet* hitset,
        bool tf, 
        uint level
    );

private:

    // edtKHighLightElementOptions( const edtKHighLightElementOptions& ) {}
    edtKHighLightElementOptions& operator=(const bmgMeshEditorOptions&) { return *this; }

};

#endif /* edtKHighLightElementOptions */