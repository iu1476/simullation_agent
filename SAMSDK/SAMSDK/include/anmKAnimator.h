#ifndef anmKAnimator_h
#define anmKAnimator_h

//
// Includes
//

//
// Begin Local Includes
//
#include <QObject>

class QTimer;

class anmKAnimator : public QObject
{
    Q_OBJECT
public:
    anmKAnimator();
    ~anmKAnimator();

    // NOTE: When the timer times out it sets a chore and the resulting
    //       chore calls actual callback function: timeout has a higher 
    //       priority, than the standard python commands,
    //       to still handle events while the animation is running the chore is set (which has the lowest priority)
    bool addTimeout(int nMilliSec, void (*pFunction)(), int nUserData);

public slots:

    // Message handlers
    void onTimeout();
    void onChore();

public:
    bool isTimerInstalled();

private:

    QTimer* m_pTimerAnim; // 8, 1
    QTimer* m_pChoreAnim; // 16, 2
    void (*m_pfnAnimCallback)(); // 32, 4
};

#endif // #ifndef anmKAnimator_h


