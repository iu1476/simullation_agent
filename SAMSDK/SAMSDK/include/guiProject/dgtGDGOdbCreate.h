/* -*- mode: c++ -*- */
#ifndef dgtGDGOdbCreateDB_h
#define dgtGDGOdbCreateDB_h

class mmgGRemoteModeInstaller;
class QCheckBox;
class QLabel;
class SAMTable;
class dgtGDGCreateDB;
class odpGPlotStateProxy;

// Begin local includes
#include <dgtGDGBaseCreate.h>
/*todo
#include <odpGProxies.h>
*/

class dgtGDGOdbCreate : public dgtGDGBaseCreate
{
    Q_OBJECT
public:
    /// Constructor.
    dgtGDGOdbCreate(
        dgtGDGCreateDB* parent,
        QWidget* owner
    );

    ~dgtGDGOdbCreate();

    qryGProxy* buildSelectListProxy();
    void highlightSelected();
    void highlightPicked();
    void highlightLabels();
    void getPick();
    void setItem();
    void setMethod();
    QString getLeafCommand();
    qryGProxy* getPartInstanceProxy();

public slots:
    /* todo
    int onCmdResult(FXObject*, FXSelector, void*);
    int onCmdFieldOutput(FXObject*, FXSelector, void*);
    */

private:
    // Members
    mmgGRemoteModeInstaller* pickInstaller; // 592, 74
    // Widgets
    SAMTable* resultTable;
    QLabel* primVarLbl;

    static void PickInstallCB(void*, void*, omuPrimitive*&);
    static void PickEndCB(void*, void*);
    static void OdbProxyCB(void* clientData, bool val);
    static void PlotStateCB(void* clientData, bool val);
    /*
    odpGOdbDisplayProxyHandle odbDisplayProxy;  // 648, 81
    */
    odpGPlotStateProxy* plotStateProxy; // 656, 82

    QString GetVarRangeString();
    void highlightExpList(omuPrimList& exp, unsigned int typ);

    dgtGDGCreateDB* myDialog;  // 664, 83

};

#endif  // #ifdef dgtGDGOdbCreateDB_h