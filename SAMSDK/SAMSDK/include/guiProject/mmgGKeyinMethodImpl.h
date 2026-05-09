/* -*- mode: c++ -*- */
#ifndef mmgGKeyinMethodImpl_h
#define mmgGKeyinMethodImpl_h

#ifdef InterfacePragma
#pragma interface
#endif


//
// Begin Local Includes
//
#include <QString>
#include <QObject>
#include <modCStringMethodImpl.h>
//
// Forward Declarations
//
class SAMPromptArea;
class modCStepStateInfo;


//
// Class definition
//

class mmgGKeyinMethodImpl : public modCStringMethodImpl
{
public:
    // Constructors, Destructor

    enum VerifyType
    {
        VERIFY_STRING,
        VERIFY_INT,
        VERIFY_FLOAT,
        VERIFY_POINT,
        VERIFY_ARRAY
    };

    mmgGKeyinMethodImpl(
        const QString& defaultValue,
        const QString& widgetAlias,
        int _low,
        int _high,
        bool _lowInclusive,
        bool _highInclusive,
        VerifyType,
        int numPts = 2,       //used for VERIFY_POINT
        bool emptyMb2ok = false,
        int numCol = 20,
        double fill = 0.0,
        int maxSz = -1       //used for VERIFY_Array
    );

    mmgGKeyinMethodImpl(
        const QString& defaultValue,
        const QString& widgetAlias,
        VerifyType,
        int numCol = 20,
        double fill = 0.0,
        int maxSz = -1       //used for VERIFY_Array
    );

    mmgGKeyinMethodImpl(
        const QString& defaultValue,
        const QString& widgetAlias,
        double _low,
        double _high,
        bool _lowInclusive,
        bool _highInclusive,
        VerifyType,
        int numPts = 2,       //used for VERIFY_POINT
        bool emptyMb2ok = false,
        int numCol = 20,
        double fill = 0.0,
        int maxSz = -1       //used for VERIFY_Array
    );

    ~mmgGKeyinMethodImpl();
    //
     // Standard methods
     //
    virtual void Execute();
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    //
    // External interface to the method implementation.
    //
    virtual void ExternalDone(const  modCStepStateInfo*);
    virtual void ExternalValueChanged(const  modCStepStateInfo*);
    virtual void ExternalDirectManipulation(
        const mdmCMouseInfo*
    );
    static void CommitTextProc(void*, void*);


    // CommitData is used to force the method impl to commit the data
    virtual void CommitData();

    virtual void ResetData(const QString&);

    static void onActivateKeyin(QObject*);
    static int onVerifyKeyin(const QString&);
private:
    static void NewValueProc(void*, void*);
    static int IntVerifyTextProc(void*, void*);
    static int PointVerifyTextProc(void*, void*);
    static int ArrayVerifyTextProc(void*, void*);
    static int StringVerifyTextProc(void*, void*);

    bool parseFloat(const omuPrimString& num, int& start, int fin, double& fnum);

    SAMPromptArea* sam_promptArea; // 168, 21


    bool            isSuspended;  // 176 guard repeating suspend logic in cancel
    bool            resentMB2; // 177
    VerifyType      verifyType; // 180, 45 
    int             numPoints;    // 184, 46 used for verify point to distinguish 2-3dim
    bool            inputEntered;   // 188 distinguishes enter from mb2 done
    bool            committingData; // 189 flag indicating commit data called
    int             myNum; // 192, 48
    int             maxSize; // 196, 49 allows array to grow during keyin
    double          fillVal; // 200, 25
};


#endif  // #ifdef mmgGKeyinMethodImpl_h