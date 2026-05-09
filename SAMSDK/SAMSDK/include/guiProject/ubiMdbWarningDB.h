/* -*- mode: c++ -*- */
#ifndef ubiMdbWarningDB_h
#define ubiMdbWarningDB_h


// Begin local includes
#include <SAMDialog.h>
#include <cowListString.h>

class SAMIntTarget;

//
// Class Definition
//
class ubiMdbWarningDB : public SAMDialog
{
    Q_OBJECT
//todo
// public slots:

//     virtual void onCmdOk(int);

// public:

//     /// Mode for this dialog.
//     enum Mode 
//     {
//         EXIT,
//         OPEN,
//         NEW
//     };

//     // Constructor.
//     ubiMdbWarningDB(
//         const cowListString& badModelList, /// List of bad model names.
//         uint mode,                        /// Warning invocation context.
//         QObject* target = NULL,            /// Target to receive notification on popdown.
//         uint msgId = 0                /// Message ID that will be sent to the target.
//     );

//     /// Destructor.
//     ~ubiMdbWarningDB();

// protected:

//     SAMIntTarget* m_selectionTgt;
};

#endif // ubiMdbWarningDB_h