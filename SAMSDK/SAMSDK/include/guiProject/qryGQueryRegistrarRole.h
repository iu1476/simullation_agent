/* -*- mode: c++ -*- */
#ifndef qryGQueryRegistrarRole_h
#define qryGQueryRegistrarRole_h

//
// Includes
//

// Begin local includes
#include <cowList.h>
#include <cowMap.h>
#include <omuPrimPath.h>
#include <omuListPath.h>
#include <omiSingleton.h>
#include <nexException.h>

//
// Forward declarations
//
class qryGCallbackBase;
class omuPrimitive;
class omuArguments;
class omuPrimTuple;
class qryGProxy;
class qryGQueryRegistrarPrv;

typedef qryGProxy* proxyP;


class QWidget;
typedef void (*postExceptionMessageCallback)(const nexException&, QWidget*);

// list typedefs
COWLIST_ITER_DECL(proxyP, ProxyListType);
COWMAP_ITER_DECL(omuPrimPath, ProxyListType, Path2ProxyMap);

//
// Class definition
//

class qryGQueryRegistrarRole : public omiSingleton<qryGQueryRegistrarRole>
{

    friend class qryGProxy;
    friend class omiSingleton<qryGQueryRegistrarRole>;
    friend class qryGQueryRegistrarPrv;
    qryGQueryRegistrarRole();
public:

    // Constructor and destructor:

    ~qryGQueryRegistrarRole();


    void SetupActor(int);
    int IsActorValid() const { return actorValid; }

    // Interface for un/registration:

    // Interface for one shot query request used by proxy
    omuPrimitive* QryRequest(const omuPrimPath*);

    omuPrimitive* getMethodValue(const omuPrimPath*, const QString& methodName, omuArguments& args);

    // Interface for un/register used by proxy
    omuPrimitive* Register(const omuPrimPath&, proxyP);

    omuPrimitive* RegisterInclusive(const omuPrimPath&, proxyP);

    void UnRegister(const omuPrimPath&, proxyP);

    void UnRegisterForRenames(const omuPrimPath&, proxyP);

    void AsynchRegister(const omuPrimPath&, proxyP);

    void RegisterForRenames(const omuPrimPath&, proxyP);

    void RegisterPostExceptionMessageCallback(postExceptionMessageCallback fptr) { m_postExceptionMessageCallback = fptr; }

    void PostExceptionMessage(const nexException&, QWidget* w = 0);

private:

    // Copy constructor and operators with no definitions:
    qryGQueryRegistrarRole(const qryGQueryRegistrarRole&);
    qryGQueryRegistrarRole& operator=(const qryGQueryRegistrarRole&);
    int operator==(const qryGQueryRegistrarRole&) const;
    int operator!=(const qryGQueryRegistrarRole&) const;

    void AddProxy(const omuPrimPath&, proxyP, bool useInclusiveMap);

private:
    int actorValid; // 0, 0
    //added to solve dependency between qry/gui and cmd/gui
    postExceptionMessageCallback m_postExceptionMessageCallback; // 8, 1
    omuListPath pathList; // 16, 
    omuListPath inclusivePathList; // 48
    bool inEvalLoop; // 80
    // These two map are used hold the data needed for registering
    // and unregistering for omu_PrimPaths.  This form of qry registeration
    // is used exclusively by the proxy classes.
    Path2ProxyMap proxyMap; // 88, 11
    Path2ProxyMap registerMap; // 112, 14
    ProxyListType unregList; // 136
    ProxyListType delList; // 168
    Path2ProxyMap inclusiveProxyMap; // 200, 25
};

#endif  // #ifdef qryG_QueryRegistrarRole_h
