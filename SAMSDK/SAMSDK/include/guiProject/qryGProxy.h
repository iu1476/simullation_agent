/* -*- mode: c++ -*- */
#ifndef qryGProxy_h
#define qryGProxy_h
//
// Includes
//

// Begin local includes
#include <cowList.h>
#include <cowListString.h>
#include <cow2DArrayString.h>
#include <omuPrimitiveCowList.h>
#include <omuPrimPath.h>
#include <omuPrimStrDictionary.h>
#include <qryGContext.h>

//
// Forward declarations
//

class omuPrimEnumBase;
class omuPrimitive;
class omuPrimTuple;
class omuPrimType;
class omuPrimList;
class omuPrimNone;
class omuQueryPathMsg;

template <class T> class omuPrimDictionary;
class qryGCallbackBase;
class QString;
// signature of static method supplied for registered qry notification
typedef void (*QryCBProc)(		// callback procedure
    void*,		// client data - client's this ptr
    bool		// flag indicating id dict valid
    );

typedef void* voidP;

// list typedefs
COWLIST_DECL(voidP, DataListType)
COWLIST_DECL(QryCBProc, ProcListType)


//
// Class definition
//

class qryGProxy
{
public:

    virtual ~qryGProxy();

    // These methods are already declared in the DictProxy
    // Their declaration should be removed from here as soon as
    // rgnG_RegionProxy is made derived from DictProxy (martins)
    // virtual cow_2DArrayString Summary();
    // void SplitPath(QString &containerContext, QString &name) const;
    // QString CopyCommand(const QString &source, 
    // const QString &target) const;
    void Reset();

    // interface for registering and unregistering a notification method

    // client notification method
    // client this ptr data
    void Register(QryCBProc, void*, bool triggerCBOnRegister = true);

    // client notification method
    // client this ptr data
    void AsynchRegister(QryCBProc, void*);

    void UnRegister();

    //  client notification method
    //  client this ptr data
    void UnRegister(QryCBProc, void*);

    omuPrimitiveCowList Values();

    virtual cowListString Keys(); // translation of DictKeys (martins)
                                    // meaningful for Containers but still
                                    // applicable for other objects

    omuPrimPath getIntObjPath() { return intObjPath; }


    // test to see if query returns valid dictionary
    virtual bool IsValid();
    virtual bool IsValidAsynch();

    // membership test for proxy's dictionary or given dictionary
    bool IsMember(int Key);
    bool IsMember(const QString&);

    bool IsMember(int Key, const omuPrimDictionary<int>& dict) const;
    bool IsMember(const QString&, const omuPrimDictionary<QString>& dict) const;

    //  Registered query cb.  This is the cb that gets registered with the qry
    //  role.  It will be called when interface member data changes. The new 
    //  data is  sent back and the proxy resets the dictionary.  The client is 
    //  notified that data has changed and the client can retrieve the data 
    //  through the appropriate get  method.
    virtual void QryHandler(const omuQueryPathMsg*);

    const qryGContext& Context() const { return context.ConstGet(); }

    void ResetContext(const qryGContext&);

protected:

    // Constructor and destructor:

    qryGProxy(bool synch = true);

    // Utility methods to extract data from proxy's dictionary
    // will get an int, real bool, QString&,omuPrimTuple *,omuPrimDictionary *
    void Get(const QString& attribute, float& retVal);
    void Get(const QString& attribute, double& retVal);
    void Get(const QString& attribute, int& retVal);
    void Get(const QString& attribute, uint& retVal);
    void Get(const QString& attribute, bool& retVal);
    void Get(const QString& attribute, QString& retVal);
    void Get(const QString& attribute, omuPrimNone& retVal);
    void Get(const QString& attribute, omuPrimEnumBase& retVal);
    void Get(const QString& attribute, omuPrimTuple& retVal);
    void Get(const QString& attribute, omuPrimType& retVal);
    void Get(const QString& attribute, omuPrimDictionary<QString>& retVal);
    void Get(const QString& attribute, omuPrimDictionary<int>& retVal);


    const omuPrimitive& Get(const QString& attribute);
    const omuPrimitive& Get(int attribute);


    // Utility method to get data from proxy dictionary when integer subscript
    void Get(int key, omuPrimDictionary<QString>& retVal);
    void Get(int key, omuPrimDictionary<int>& retVal);


    // Utility methods to extract data from given dictionary
    void Get(
        const QString& attribute,
        omuPrimEnumBase& retVal,
        omuPrimDictionary<QString>& dict);
    void Get(
        const QString& attribute,
        omuPrimNone& retVal,
        omuPrimDictionary<QString>& dict);
    void Get(
        const QString& attr,
        float& retVal,
        omuPrimDictionary<QString>& dict);
    void Get(
        const QString& attr,
        double& retVal,
        omuPrimDictionary<QString>& dict);
    void Get(
        const QString& attr,
        int& retVal,
        omuPrimDictionary<QString>& dict);
    void Get(
        const QString& attr,
        bool& retVal,
        omuPrimDictionary<QString>& dict);
    void Get(
        const QString& attr,
        QString& retVal,
        omuPrimDictionary<QString>& dict);
    void Get(
        const QString& attr,
        omuPrimTuple& retVal,
        omuPrimDictionary<QString>& dict);
    void Get(
        const QString& attr,
        omuPrimType& retVal,
        omuPrimDictionary<QString>& dict);
    void Get(
        const QString&,
        omuPrimDictionary<QString>& retVal,
        omuPrimDictionary<QString>& dict);
    void Get(
        const QString& attr,
        omuPrimDictionary<int>& retVal,
        omuPrimDictionary<QString>& dict);

    void Get(
        int attr,
        omuPrimDictionary<int>& retVal,
        omuPrimDictionary<int>& dict);
    void Get(
        int attr,
        omuPrimDictionary<QString>& retVal,
        omuPrimDictionary<int>& dict);

    void Notify(bool flag = true);

    // This function can be used to update data members stored in a proxy
    // class derived from this one.

    virtual void NotifyHook(bool);

    virtual void ResetPath(const omuPrimPath&, bool forceQuery = false);
    virtual void CheckDict();

    omuPrimPath intObjPath; // 8

    virtual void SynchRegister();

    virtual void SynchUnRegister();

    // Is called every time the dict is rebuilt
    virtual void SetDict(omuPrimStrDictionary* newDict);

    //utility method to check primitive returned for query
    bool ProcessResult(const omuPrimitive*);

    //method to conver a tuple into a dictionary
    omuPrimStrDictionary* CreateDictionary(omuPrimitive*);


    // maintain the context.
    qryGContextCOW context; // 88
    bool            registered; // 104
    bool            synchronize; // 105

private:

    // Copy constructor and operators with no definitions:
    qryGProxy(const qryGProxy&);
    qryGProxy& operator=(const qryGProxy&);
    int operator==(const qryGProxy&) const;
    int operator!=(const qryGProxy&) const;

    omuPrimDictionary<QString>* dict; // 112, 14, interface object dictionary 
    omuPrimDictionary<int>* idict;     // 120, 15, integer dictionaries e.g. viewports

    // TDB: move this member to a derived ContainerProxy (martins)
    cowListString baseKeys; // 128

    // save notification method and client data supplied during registration
    DataListType    dataList; // 160
    ProcListType    procList; // 192
    void CheckIdict();

    //  list to keep track of registers that occur during notify processing
    DataListType    pendingRegDataList; // 224
    ProcListType    pendingRegProcList; // 256

    //  list to keep track of unregisters that occur during notify processing
    DataListType    pendingUnregDataList; // 288
    ProcListType    pendingUnregProcList; // 320
    bool            notifyingClients; // 352

};


#endif  // #ifdef qryG_Proxy_h