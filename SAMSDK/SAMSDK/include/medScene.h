/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: medScene.h
// 

#ifndef medScene_h
#define medScene_h

// begin local includes
#include <sesCCanvasEnums.h>

//
// Forward declarations
//

class gdrRenderer;
class gdrASelector;

//
// Class definition
//


class medScene
{
public:

    medScene();
    virtual ~medScene();

    //////////////////////////////
    // Basic Events
    virtual void Refresh();		    
    virtual void RefreshOverlay();
    virtual void Resize(float width, float height);

    //////////////////////////////
    // Callbacks for drawing and picking
    virtual void SketchCB(gdrRenderer&);
    virtual void DraftCB(gdrRenderer&);
    virtual void PaintCB(gdrRenderer&);
    virtual void ASelectCB(gdrASelector&);
    virtual void DSelectCB(gdrASelector&);

    // This callback was created for layers.  Calling the RenderCB
    // on the layer will have the layer scene determine if the
    // message should be transferred to DraftCB or PaintCB.
    // NOTE: The renderer must be set up for painting.
    virtual void RenderCB(gdrRenderer&,bool bViewDynamicsOn=false);

    virtual sesCRenderStyleEnm GetRenderStyle();
    virtual bool PreferSolidBackground();
    virtual bool GetFacetNormalsNeededFlag();

    virtual void ViewDynamicsOn()   { m_bViewDynamicsOn = true;  }
    virtual void ViewDynamicsOff()  { m_bViewDynamicsOn = false; }
            bool InDynamics() const { return m_bViewDynamicsOn;  }

private:

    bool m_bViewDynamicsOn; // 8, 8

};


#endif  // #ifdef medScene_h
