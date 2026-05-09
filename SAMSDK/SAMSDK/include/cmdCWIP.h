/* -*- mode: c++ -*- */
#ifndef  cmdCWIP_h
#define  cmdCWIP_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: cmdCWIP.h
//
// Description: This file contains the definitions of the cmdCWIP class.
// This class is the participant named Context of the Strategy pattern 
// described by GOF on page 316 .
// This class maintains a reference to a Strategy object.
// This class is a singleton class.  
//

// Forward declarations

class cmdCMessageType;

// Begin local includes

#include <wipWIP.h>
#include <omiSingleton.h>

// Class definition - cmdCWIP

class cmdCWIP : public wipWIPBase, public omiSingleton<cmdCWIP>
{
public:

    void SetWipReporter(wipWipReporter*);
    void Warning(const cmdCMessageType&);
    void Milestone(const cmdCMessageType&);
    void Landmark(const cmdCMessageType&);

    void Landmark(const QString&);
    void HistoryLandmark(const QString&);
    void PrintSelected(const QString&);
    void Milestone(const QString&);
    void Milestone(const QString&, const QString&, int, int);
    void Milestone(const QString&, int);
    void Warning(const QString&);
    void Error(const QString&, wiperrorLevelEnm errLevel = wip_ERROR_DEFAULT);
    void WarningList(const cowListString&);
    void ErrorList(const cowListString&, wiperrorLevelEnm errLevel = wip_ERROR_DEFAULT);

    // Called to surround kernel intensive processing so wip messages will print to prompt
    void ProcessStart();
    void ProcessComplete();

    virtual ~cmdCWIP();
    static void Finalize();

private:

    friend class omiSingleton<cmdCWIP>;
    cmdCWIP();
};

#endif //#ifdef cmdCWIP_h