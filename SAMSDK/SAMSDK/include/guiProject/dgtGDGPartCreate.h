/* -*- mode: c++ -*- */
#ifndef dgtGDGPartCreate_h
#define dgtGDGPartCreate_h

class mmgGRemoteModeInstaller;
class dgtGDGCreateDB;

// Begin local includes
#include <dgtGDGBaseCreate.h>
#include <qryGProxy.h>
#include <cowListString.h>

class dgtGDGPartCreate : public dgtGDGBaseCreate
{
    Q_OBJECT

public:

    /// Constructor.
    dgtGDGPartCreate(
        dgtGDGCreateDB* parent,
        QWidget* owner
    );

    ~dgtGDGPartCreate();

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

    //dummy proxy class for part name (returned as Keys)
    class dgtGDummyPartInstProxy : public qryGProxy
    {
    public:
        dgtGDummyPartInstProxy();
        ~dgtGDummyPartInstProxy();
        cowListString Keys();
    };

    mmgGRemoteModeInstaller* pickInstaller; // 592, 74
    static void PickInstallCB(void*, void*, omuPrimitive*&);
    static void PickEndCB(void*, void*);

    dgtGDGCreateDB* myDialog; // 600, 75
    cowListString sel_item_str; // 608

};

#endif  // #ifdef dgtGDGPartCreate_h