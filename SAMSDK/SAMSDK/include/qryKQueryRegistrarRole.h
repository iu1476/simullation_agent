/* -*- mode: c++ -*- */
#ifndef qryKQueryRegistrarRole_h
#define qryKQueryRegistrarRole_h

//
// Includes
//

// Begin local includes

#include <cowListString.h>
#include <qryKGuiClntBase.h>
#include <qryKKerSrvrBase.h>
#include <omuListPath.h>
#include <omuPrimitive.h>
#include <omiSingleton.h>

//
// forward declarations
//
class basMdbIntObj;
class sesKSessionIntObj;

typedef omuPrimitive* (*abaMdbCallbackFunction)(void);

//
// Class definition
//

class qryKQueryRegistrarRole 
    :   public omiSingleton<qryKQueryRegistrarRole>,
        public qryKKerSrvrBase
{
    friend class omiSingleton<qryKQueryRegistrarRole>;
    qryKQueryRegistrarRole();

public:

    ~qryKQueryRegistrarRole();

    void Eval();

    void FireQuery(QString&);

    //
    // IPC methods
    // 
    virtual int QryRegisterPath(const void*);

    virtual int QryAsynchRegister(const void*);

    virtual int QryRegisterInclusive(const void*);

    virtual int QryUnRegisterPath(const void*);

    virtual int QryUnRegisterInclusivePath(const void*);

    virtual int QryRequest(const void*);

    virtual int MethodValue(const void*);

    void RegisterMdbCallback(abaMdbCallbackFunction fptr) { m_mdbCallback = fptr; }

    void ExecuteMdbCallback();

    static void EvalCommands();


private:
    void EvalCmdList(cowListString);

    void ProcessArg(const omuPrimPath*, bool sendReply = true);

    bool CurrentViewCmd(const QString& cmdView, const QString& cmdString) const;

    //  Nested qryKGuiClient class.  No reply methods need be implemented

    bool deltaOK; // 49, 49

    class qryKGuiClient : public qryKGuiClntBase
    {
    public:

        // constructor/destructor

        qryKGuiClient();
        ~qryKGuiClient();

    private:

        // copy and assignment explicitly not provided

        qryKGuiClient(const qryKGuiClient&);
        qryKGuiClient& operator = (const qryKGuiClient&);

    };

    qryKGuiClient* proxy; // 56, 7
    sesKSessionIntObj* session;  // 64, 8 session interface object passed at startup
    basMdbIntObj* mdb;	   // 72, 9 session interface object passed at startup
    omuListPath	pathList; // 80, 10
    omuListPath	inclusivePathList; // 112, 
    //added to solve dependency between qry/ker and KER
    abaMdbCallbackFunction m_mdbCallback; // 144, 18
};

#endif  // #ifdef qryKQueryRegistrarRole_h