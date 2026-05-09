/* -*- mode: c++ -*- */
#ifndef dgtGDGAssyCreate_h
#define dgtGDGAssyCreate_h

class mmgGRemoteModeInstaller;
class dgtGDGCreateDB;

// Begin local includes
#include <dgtGDGBaseCreate.h>
#include <qryGProxy.h>
#include <cowListString.h>

class dgtGDGAssyCreate : public dgtGDGBaseCreate
{
    Q_OBJECT
public:

    /// Constructor.
    dgtGDGAssyCreate(
        dgtGDGCreateDB* parent,
        QWidget* owner
    );

    ~dgtGDGAssyCreate();

    qryGProxy* buildSelectListProxy();
    void highlightSelected();
    void highlightPicked();
    void highlightLabels();
    qryGProxy* getPartInstanceProxy();
    void getPick();
    void setItem();
    void setMethod();
    QString getLeafCommand();

private:

    mmgGRemoteModeInstaller* pickInstaller; // 592, 74
    static void PickInstallCB(void*, void*, omuPrimitive*&);
    static void PickEndCB(void*, void*);

    dgtGDGCreateDB* myDialog; // 600, 75
    cowListString sel_item_str; // 608
};

#endif  // #ifdef dgtGDGAssyCreate_h