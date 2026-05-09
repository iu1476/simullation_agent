#ifndef rgnGSetProxy_h
#define rgnGSetProxy_h


//
// Begin Local Includes
//
#include <qryGDictProxy.h>
#include <cowListString.h>

class rgnGSetProxy : public qryGDictProxy
{
public:
    // default is AssemblyAndPartInstance
    rgnGSetProxy(bool internal = false);
    ~rgnGSetProxy();

    void SetAssemblyContext(bool withInstances = true);
    void SetPartContext();
    void getPartContext(QString name);

    void RegisterSessionProxy();
    void UnregisterSessionProxy();

    cow2DArrayString Summary();

private:

    static void SessionCB(void* clientData, bool);

    bool showInstanceSets; // 704
    bool internalFlag; // 705

    // Copy constructor and operators with no definitions:
    rgnGSetProxy(const rgnGSetProxy&);
    rgnGSetProxy& operator=(const rgnGSetProxy&);
    int operator==(const rgnGSetProxy&) const;
    int operator!=(const rgnGSetProxy&) const;
};

#endif  // #ifdef rgnGSetProxy_h