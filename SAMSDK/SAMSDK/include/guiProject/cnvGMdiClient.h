/* -*- mode: c++ -*- */
#ifndef cnvGMdiClient_h
#define cnvGMdiClient_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <QMdiArea>
#include <omnSimpleCallback.h>

// Forward declarations
class cnvCPostingData;
class cnvGDummyCancelDB;
class cnvGMdiClient;
class SAMMenuPane;
class SAMMenuCommand;


typedef omnSimpleCallback<cnvGMdiClient> cnvGMdiClientCancelCB;


class cnvGMdiClient : public QMdiArea
{
    Q_OBJECT
public:

    // Constructors, Destructor
    cnvGMdiClient(QWidget* p = nullptr);
    ~cnvGMdiClient();

    // Override to minimize flickering.
    bool setActiveChild(
        QMdiSubWindow* child = NULL,
        bool notify = true
    );

    int getDefaultWidth();
    int getDefaultHeight();

    void raiseChild(QMdiSubWindow* child);
    void lowerChild(QMdiSubWindow* child);

private:
    double maxWidth;
    double maxHeight;

    // Delayed handling of lower()/raise() requests

    enum { RAISE, LOWER };
    struct Command
    {
        int type;
        QMdiSubWindow* child;
        Command* next;
        Command(int t, QMdiSubWindow* c, Command* n) :
            type(t), child(c), next(n) {}
    };
    Command* cmds;

    void execute(Command* cmd);

    SAMMenuPane* pmCompassPopup;
    SAMMenuCommand* pMenuCmdXY;
    SAMMenuCommand* pMenuCmdXZ;
    SAMMenuCommand* pMenuCmdYZ;
};

////////////////////////////////////////////////////////////////////////

class cnvGCancelProcsCB : public omnCallback<bool>
{
    QObject* m_sender;
    QObject* m_target;
    uint    m_message;
    void* m_data;
public:
    cnvGCancelProcsCB(QObject* sender, QObject* target, uint message, void* data);
    void OperationComplete(bool ok);
};

#endif  // #ifdef cnvGMdiClient_h
