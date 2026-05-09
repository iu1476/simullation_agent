/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: pxyKToolset.h
// 

#ifndef pxyKToolset_h
#define pxyKToolset_h

//
// Begin Local Includes
//
#include <omiSingleton.h>
#include <omiBtree.h>
#include <cowBtreeCompare.h>
#include <cowListString.h>
// TODO
//#include <pxyKModeFactory.h>
#include <pxyKSceneManager.h>
#include <pxyKPytModule.h>
//#include <SMAPltCorCurve.h>
//#include <SMAPltCorToolset.h>

//
// Forward Declarations
//
class pxyKScene;
class pxyKSceneManager;
class pxyKAnimClient;
class pxyKProbeToolsetClient;
class pxyKLayerFragment;
class pxyKSessionFragment;
class pxyKCurveIntObj;
class gdrRenderer;
class gdyEditor;
class xypKScene;
class SMAPltCorChart;

// TODO
class pxyKToolsetClient;
typedef  pxyKToolsetClient* pxyKToolsetClientP;
COWLIST_ITER_DECL(pxyKToolsetClientP, pxyKToolsetClientList);

class pxyKCurveData;
typedef  pxyKCurveData* pxyKCurveDataPtr;
OMIBTREE_DECL(QString, pxyKCurveDataPtr, pxyKCurveDataDict);
COWLIST_ITER_DECL(pxyKCurveDataPtr, pxyKCurveDataList);

//
// Class definition
//

class pxyKToolset : public omiSingleton<pxyKToolset>
{
    friend class omiSingleton<pxyKToolset>;

public:
    pxyKToolset();
    ~pxyKToolset();

    // Get the plot utility toolset
    // // TODO
    //SMAPltCorToolset &PlotToolset() { return m_plotToolset; }

    // Get the scene manager
    pxyKSceneManager &SM() { return  *m_pSceneManager; }
    pxyKScene        &CurrentScene();

    // Set and Get Client
    void  AddClient   ( pxyKToolsetClient * );
    void  RemoveClient( pxyKToolsetClient * );
    void  ActivatePlot( int );

    //pxyKProbeToolsetClient* ProbeToolsetClient() { return m_pProbeClient; }

    void  CleanupViewport   ( int  vpId );
    void  CleanupFromFile   ( const QString  &fileName );
    void  RespondToUpdateOdb( const QString  &fileName );

    // Get Python module of the toolset
    pyoModule* PytModule();

    const pxyKCurveDataDict &getCurveDataDict() const { return m_curveDataDict; }
    bool insertCurveData(const QString &, pxyKCurveData *data);
    int deleteCurveData(const QString &);
    bool removeCurveData(const QString &, bool isScalar);
    void renameCurveData(const QString &oldName, const QString &newName, bool check=true);
    bool curveDataExists(const QString &name) const { return m_curveDataDict.IsMember(name); }
    pxyKCurveData *getCurveData(const QString &name) { return m_curveDataDict.Get(name); }
    pxyKCurveData *getCurveDataModify(const QString &name);

    bool isValidXY(const QString &name) const;
    cowListString curveDataKeys(bool sort = true) const;
    omuPrimitive *curveDataSummary() const;
    omuPrimitive *curveDataSummaryRow(const QString &) const;

    void getTmpCurveDataName(QString &, bool isScalar = false) const;
    void cleanTmpCurveData();

    // read curve data from user xy data
    omuPrimitive *ReadCurveDataFromUserData(const QString &, omuArguments &);
    omuPrimitive *ReadCurveDataFromPath(omuArguments &, bool);
    omuPrimitive *ReadCurveDataFromThickness(omuArguments &, bool);
    omuPrimitive *ReadCurveDataFromField(omuArguments &, bool);

    // get complex defaults
    void setComplexDefaults(int numericForm, float angle)
    {
        m_numericForm = numericForm;
        m_complexAngle = angle;
    }
    void getComplexDefaults(int &numericForm, float &angle) const
    {
        if ( m_numericForm < 0 )
            updateComplexDefaults();
        numericForm = m_numericForm;
        angle = m_complexAngle;
    }
    void resetComplexDefaults() { m_numericForm = -1; }
    /*
    // create curve
    omuPrimitive *createCurve(omuArguments &);
    omuPrimitive *createCurveSet(omuArguments &);
    
    // Curve color management
    void setCurveFloatingSym( SMAPltCorCurve &curve, 
	 bool doLines = true, bool colorSymbols = true, bool doSymbols = true,
	 int idx=-1 );  // Set to next auto-color
    void distributeCurveFloatingSym( SMAPltCorCurveList& lstCurves,
		   bool doLines, bool colorSymbols, bool doSymbols);
    void resetCurveIndex( int nColor = 0, int nMarker = 0 )
	{ m_nPrevCurveColorIdx = nColor-1; m_nPrevCurveMarkerIdx = nMarker-1; }

    
    omuPrimitive *plotSummary() const;
    omuPrimitive *plotSummaryRow(const QString &key) const;
    omuPrimitive *chartSummary() const;
    omuPrimitive *chartSummaryRow(const QString &key) const;
    cowListString axesKeys(SMAPlt_AxisDir) const;
    omuPrimitive *axesSummary(SMAPlt_AxisDir) const;

    static void plotCB(const QString &, int);
    static void chartCB(const QString &, int);
    static void curveCB(const QString &, int);
    void disableChartCB();
    void enableChartCB();
    bool isChartCBActive() { return m_chartCB_active; }

    void freeCurveData(const SMAPltCurveData *);

    void fireChangeCmd(const cowListString &list,
                       SMAPltCorChart *chart,
                       bool insert);
    void resetCurveRange(SMAPltCurveData *data);
    */

private:
    void RemoveAllClients();

    void updateComplexDefaults() const;

    // curve creation auxiliary method
    //pxyKCurveIntObj* createSingleCurve(pxyKCurveData *data,
    //                                    const QString &cName = "");

   // SMAPltCorToolset             m_plotToolset;

    // toolset client
    pxyKToolsetClientList   m_listClients;

    //pxyKModeFactory         m_factory;

    pxyKSceneManager       *m_pSceneManager;
    //pxyKLayerFragment      *m_pPlotLayerFragment;
    //pxyKSessionFragment    *m_pPlotSessionFragment;
    pxyKPytModule          *m_pPytModule;
    //pxyKProbeToolsetClient *m_pProbeClient;
    //pxyKAnimClient         *m_pAnimClient;

    pxyKCurveDataDict       m_curveDataDict;

    // Curve color management
    int  m_nPrevCurveColorIdx; // Index for previous curve color
    int  m_nPrevCurveMarkerIdx; // Index for previous curve marker

    bool m_chartCB_active;
    mutable unsigned int m_tmpCntr;

    int m_numericForm;
    float m_complexAngle;
};

#endif //#ifndef pxyKToolset_h

