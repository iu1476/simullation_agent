/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: smgLayer.h
// 
// Description:
//      The layer object is an aggregation of object and attributes to 
//      display. A viewport can contain several layers and display more 
//      than one object at a time.
//

#ifndef smgLayer_h
#define smgLayer_h

// Begin Local Includes
#include <sesCTriadOptions.h>
#include <sesCCanvasEnums.h>
#include <cowList.h>
#include <cowMap.h>
#include <QString>

// Forward Declarations
class smgScene;
class smgLayer;
class smgCompositeScene;

// Template Declarations
COWLIST_ITER_DECL(smgLayer, smgLayerList)
COWMAP_ITER_DECL(int, smgLayerList, smgViewportToLayerMap)


class smgLayer
{
public:
    smgLayer();
    ~smgLayer();

    // Low level interface for the scene manager
    smgScene* Scene() const { return sesC_DisplaySingle == m_eDisplayMode ? m_pScene : (smgScene*)m_pSceneComposite; }
    void SetScene(smgScene* scn) { m_pScene = scn; }
    void SetCompositeScene(int vp, smgLayerList layerList, float fFactor = 0.f);

    bool SetDisplayMode(int vp, sesCDisplayModeEnm eMode);
    sesCDisplayModeEnm DisplayMode() { return m_eDisplayMode; }
    bool IsComposite() const { return (sesC_DisplayOverlay == m_eDisplayMode); }

    int	 SmIdx() const { return m_idxSM; }
    void SetSmIdx(int idx) { m_idxSM = idx; }

    const sesCTriadOptions& ConstGetTriadOptions() const { return m_triadOptions; }
    sesCTriadOptions& GetTriadOptions() { return m_triadOptions; }
    void SetTriadOptions(const sesCTriadOptions& triadOptions, bool bDefaultOptions);
    bool UsesDefaultTriadOptions() const { return m_bDefaultTriadOptions; }
    void ResetCompositeScene();

    smgLayer& operator=(const smgLayer& copy);
    const QString& Name() const { return m_name; }
    void SetName(QString name) { m_name = name; }

private:
    smgScene* m_pScene; // 0, 0
    smgCompositeScene* m_pSceneComposite; // 8, 1
    int                     m_idxSM; // 16, 4
    sesCDisplayModeEnm     m_eDisplayMode; // 20, 5

    sesCTriadOptions       m_triadOptions; // 24
    bool                    m_bDefaultTriadOptions; // 104
    // true if the triad options are a copy of the default triad options
    // false otherwise

    QString              m_name; // 112, 14; 120, 15
};


////////////////////////////////////////////////////////////
// inlines

inline void smgLayer::SetTriadOptions(const sesCTriadOptions& triadOptions, bool bDefaultOptions)
{
    m_triadOptions = triadOptions;
    m_bDefaultTriadOptions = bDefaultOptions;
}

#endif  // #ifndef smgLayer_h