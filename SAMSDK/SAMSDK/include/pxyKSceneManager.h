/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: pxyKSceneManager.h
// 

#ifndef pxyKSceneManager_h
#define pxyKSceneManager_h

//
// Begin local includes
//
#include <smgSceneManager.h>

//
// SECTION: Forward declarations
//
class  pxyKScene;
class  QString;
class  SMAPltCurveData;
class  SMAPltCorObject;
class  SMAPltQuantityType;

//
// SECTION: Class definition
//

class pxyKSceneManager : public smgSceneManager
{
public:
    pxyKSceneManager();
    ~pxyKSceneManager();

    bool IsAllocated(int vpId) const;

    // Fetch the default scene for the viewport
    pxyKScene& Scene(int vpId);   // Asserts that scene of `vpId` is allocated.

    // Fetch the named layer scene for the given viewport
    pxyKScene& Scene(int vpId, const QString &layerName);
    // if the name is the empty string, then the default scene will be 
    // returned.

    int  NumScenes() const { return m_nNumScenes; }
    /*
    int  ViewportId( int sceneId ) const;

    
    // Refresh all scenes
    void Refresh();

    // Refresh all scenes using specified plot object
    void RefreshPlot( const QString  &plotName );
    void ExposePlot ( const QString  &plotName );
    void RefreshObject( SMAPltCorObject *pObject );
    void ExposeObject(  SMAPltCorObject *pObject );
    void UpdateAnim ( const QString  &plotName );
    void ExposeQuantityType( SMAPltQuantityType *pObject );
    void ExposeCurveData(    SMAPltCurveData    *pObject );

    // unset plot
    void unsetPlotForScene(const QString &plotName);

    // Cleanup specified viewport to remove any temporary curves.
    // This is done when the primary object on the specified viewport
    // is changed thereby invalidating any temporary curves in the plot.
    void CleanupViewport( int vpId );
    */
protected:

    smgScene *AllocScene(int vpId);
    smgScene *AllocScene(int vpId, const QString &layerName);

    void FreeScene(int vpId);
    void FreeLayer(int vpId, const QString &layerName);

    void NewCurrentViewport();
    
private:
    // todo
    //int  Find(int vpId) const;

    pxyKScene  **m_ppScenes;
    int          *m_pViewport;
    int		  m_nMaxScenes;
    int		  m_nNumScenes;

    // Used to prevent infinite recursion.
    bool          m_bAllocatingScene;

    int           m_nCurrVP;
    int		  m_nPrevVP;

    ////////////////
    // Hidden
    pxyKSceneManager(const pxyKSceneManager&);
    pxyKSceneManager& operator=(const pxyKSceneManager&);
    int operator==(const pxyKSceneManager&) const;
    int operator!=(const pxyKSceneManager&) const;
};

#endif  // #ifdef pxyKSceneManager_h
