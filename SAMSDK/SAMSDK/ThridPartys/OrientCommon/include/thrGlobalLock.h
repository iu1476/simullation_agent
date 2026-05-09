#ifndef thrGlobalLock_h
#define thrGlobalLock_h

#include <omiSingleton.h>


class QMutex;

class thrGlobalLock : public omiSingleton<thrGlobalLock>
{
    friend class omiSingleton<thrGlobalLock>;
public:
    ~thrGlobalLock();

    void Lock();
    void Unlock();
private:
    thrGlobalLock();

    QMutex* m_baseLock;
};

#endif