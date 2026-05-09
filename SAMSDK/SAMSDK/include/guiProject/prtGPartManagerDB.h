/* -*- mode: c++ -*- */
#ifndef prtGPartManagerDB_h
#define prtGPartManagerDB_h

//
// Includes
//
// Begin local includes

#include <cowListString.h>
#include <gfwManagerDB.h>
#include <omnSimpleCallback.h>

//
// Forward declarations
//

class gfwRepository;
class prtGPartManagerForm;

//
// Class definition
//

class prtGPartManagerDB : public gfwManagerDB
{
    Q_OBJECT

public Q_SLOTS:
    int DoubleClickCB();

public:

    // Constructor and destructor:
    prtGPartManagerDB(prtGPartManagerForm*,
        const QString& title,        ///< Dialog title.
        uint opts,                    ///< Dialog options.
        gfwRepository* repo            ///< Repository.
    );

    ~prtGPartManagerDB();

private:
    typedef omnSimpleCallback<prtGPartManagerDB> prtGCancelModesCB;

    /// Callback triggered when cancelling all modes when switching parts
    prtGCancelModesCB* cancelAllModesCB; // 448, 56

    /// Callback method called to change part after modes are canceled.
    void cancelModesSetPart(bool);

    void SendSwitchPartCmd();

    QString partToSwitch; // 456, 57; 464, 58
};

#endif  // #ifdef prtGPartManagerDB_h