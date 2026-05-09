/* -*- mode: c++ -*- */
#ifndef ubiTreeToolsetGui_h
#define ubiTreeToolsetGui_h

//
// Begin Local Includes
//
#include <ubiUBIAPI.h>
#include <SAMToolsetGui.h>
#include <mmgGRemoteModeInstaller.h>
#include <omiSingleton.h>

//
// Forward declarations
//

class ubiModelTreeTipDB;
class QIcon;


//
// Class definition
//

class UBIAPI ubiTreeToolsetGui : public SAMToolsetGui, public omiSingleton<ubiTreeToolsetGui>
{
    Q_OBJECT

public slots:
    /* todo
    int onSelModelTree(QObject*, uint, void*);
    int onCmdTip(QObject*, uint, void*);
    int onCmdFilterTip(QObject*, uint, void*);
    */
public:

    // Constructor.
    ubiTreeToolsetGui();

    // Destructor.
    ~ubiTreeToolsetGui();

    /// Activates the toolset.
    virtual void activate();

    /// Shows the tree and other GUI.
    virtual void show(uint loc);

    /// Hides the tree and other GUI.
    virtual void hide(uint loc);

    /// Creates all tabs of the tree.
    virtual void makeTabs();

protected:

    virtual void onModuleChanged();

    /// Creates the Model tab.
    void makeModelTab();

    /// Creates the Results tab.
    void makeResultsTab();

    /// Creates the Material Library tab.
    void makeMaterialLibraryTab();

private:

    static void MdbInstallCB(void*, void*, omuPrimitive*&);
    static void VwrInstallCB(void*, void*, omuPrimitive*&);

    mmgGRemoteModeInstaller miHighlight_mdb; // 280
    mmgGRemoteModeInstaller miHighlight_vwr; // 488
    bool m_treeCreated; // 696
    bool m_treeShown; // 697
    bool m_modelTreeRegistered; // 698
    bool m_viewerTreeRegistered; // 699
    ubiModelTreeTipDB* m_treeTipDB; // 704, 88

    QIcon* m_upIcon; // 709, 89
};

#endif  // #ifdef ubiTreeToolsetGui_h