/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: pxyKScene.h
// 

#ifndef pxyKScene_h
#define pxyKScene_h

//
// Begin local includes
//
#include <gdyBaseScene.h>
#include <typTypeTag.h>
//TODO
//#include <SMAPltCorObject.h>
#include <QString>
//
// SECTION: Forward declarations
//
class  g3dSphere;
class  g3dPoint;
class  gdyEditor;
class  pxyKPlotIntObj;
class  SMAPltCorChart;
class  SMAPltCorPlot;
class  pxyKSelectionControl;
//class  sesC_PickGC;
//class  modC_PickStep;


//
// SECTION: Class definition
//

class pxyKScene : public gdyBaseScene
{
public:

    pxyKScene(int vp);
    // Copy method to copy the current scene but associate it with the
    // specified viewport.
    pxyKScene( int  vp, const QString &layerName, const pxyKScene &copy );
    ~pxyKScene();
    
    // Type identification (not for messaging)
    virtual typTypeTag      DynTypeId() const;
    static typTypeTag       TypeId();

    //////////////////
    // check if mapped
    bool IsMapped() const { return m_bMapped; }

    //TODO
    //void SetPlotObject(const pxyKPlotIntObj *xypObj);

    void Map();
    void Unmap();
    void Refresh();
    void DisplayOptionsUpdate();
    void ViewAnnOptionsUpdate();
    void Resize(float width, float height);

    void SketchCB(gdrRenderer&);
    void DraftCB(gdrRenderer&);
    void PaintCB(gdrRenderer&);
    void ASelectCB(gdrASelector&);
    void DSelectCB(gdrASelector&);
    void RenderCB(gdrRenderer&, bool bViewDynamicsOn);
    bool PreferSolidBackground() { return true; }
    
    void GetCamera( g3dCamera & ) const;
    void SetCamera(const g3dCamera &);
    void SetCameraNoRefresh(const g3dCamera &);
    void UpdateExtent( g3dPoint& bBoxMin,
		       g3dPoint& bBoxMax );

    void SetViewer( gruViewer * = NULL );
    void ResetViewer( );
	
    void UseSceneCamera( gdrRenderer &renderer, bool bSetStudio=false );
    void FitVolume( g3dCamera *pCamera, g3dBoundingVolume *pBoundingVolume=NULL );

    bool BestFitOverride();

    // helper method for mouse-wheel zoom handling
    bool GetZoomAt( float fXmm, float fYmm, float fPct,
	            g3dCamera &cameraStart, g3dCamera &cameraEnd,
		    bool bApply, bool bRefresh );
    // TODO
    //SMAPltCorObject *FindAt( float fXmm, float fYmm, SMAPltCorObjectList *pObjList=0 );

    //////////////////
    // Editor Access
    // todo
    //gdyEditor* Editor() { return m_pOdbEditor; }

    const QString &PlotName() const { return m_sPlotName; }
    void UnsetPlot();

    // clear probe tags
    bool removeTags();

    // set and get methods for enabling probe
    bool  GetFillIdBuffer() const { return m_bFillIdBuffer; }

    void  EnableProbe()  { m_bProbeEnabled = true; }
    /*
    void  DisableProbe(bool clearData);
    void  ReleaseMapId();
    void  UpdateScene( bool expose = true );
    int   Probe( const g3dPoint & );

    // xy picking
    //TODO
    //virtual modC_PickStep *getPickStep(const sesC_PickGC &args, int seq);


    // Animation
    virtual bool FrameInc(int);
    virtual bool FrameDec(int);
    virtual bool Frame(int, float);
    virtual void CheckCurrentFrame();

    virtual void AnimationEndCB();
    virtual bool GetAnalysisPeriod(float& , float& ) const;
    virtual int  GetNumActiveFrames() const;

    void  ClearAnimPoints(bool refresh);
    void  LoadAnimPoints();
    bool  IsTimeBased(bool& odbFound);

    float CurrentTime() const {return m_fCurrentTime;}
    bool  IsAnimValid() const {return (m_uTimeStamp == m_nAnimTimeStamp);}

    virtual smgSelectionControl *GetSelectionControl();

    void  pickStepDone();
    
protected:
        
    float GetModelTime (const QString& fileName, bool next, int fIdx);
    bool  NextFrame(int fIdx, bool forward);
    void  SetAnimOptions();

    //void  SetSelectionControl( gdySelectionControl *sc ) {}
    */
private:

    //////////////////
    // Scene data   

    bool                  m_bMapped;
    //todo
    //SMAPltCorChart           *m_pChart;   ///< Chart being manipulated by m_pgruViewer

    bool                  m_bFirstTime;

    int                   m_nCurrentFrame;
    float                 m_fCurrentTime;
    int			  m_nAnimTimeStamp;

    // probe
    bool                  m_bProbeEnabled;
    int                   m_nMapId;
    unsigned int          m_uTimeStamp;
    bool                  m_bFillIdBuffer;

    void                  FillIdBuffer();

    QString            m_sPlotName;      // Identifier for plot object to be drawn by this scene.

    /*  TODO
    //pxyKSelectionControl *m_pSelectionCtrl;
    // pick step stuff
    //bool m_inPickStep;
    */
    // Test xyp plotting
    //gdyEditor* m_pOdbEditor;
    ///////////////////
    // Utility methods
    // Set the renderer's camera to the viewport coorindate system 
    // (origin = lower left)
    /*
    void UseVPCamera( gdrRenderer  &renderer );

    void FitView();

    void SetLegend(gdrRenderer &drafter, SMAPltCorPlot *pPlot);
    */
    //////////////////
    // Hidden
    pxyKScene(const pxyKScene&);
    pxyKScene& operator=(const pxyKScene&);
    int operator==(const pxyKScene&) const;
    int operator!=(const pxyKScene&) const;
};


#endif  // #ifdef pxyKScene_h
