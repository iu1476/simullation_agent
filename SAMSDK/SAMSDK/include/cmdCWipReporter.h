/* -*- mode: c++ -*- */
#ifndef  cmdCWipReporter_h
#define  cmdCWipReporter_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: cmdCWipReporter.h
//
// Description: This class implements the strategy participant of the pattern
// Strategy described in GOF (pg 315).
//      

// Forward declarations

class QString;
class cmdCMessageType;

// Begin local includes

#include <wipWipReporter.h>

// Class definition - cmdCWipReporter
//

class cmdCWipReporter : public wipWipReporter
{
public:

    cmdCWipReporter();
    virtual ~cmdCWipReporter();

    virtual void Warning(const cmdCMessageType&) = 0;
    virtual void Milestone(const cmdCMessageType&) = 0;
    virtual void Landmark(const cmdCMessageType&) = 0;

    // Put these here to get the compiler to shut up

    virtual void Error(const QString&, wiperrorLevelEnm errLevel = wip_ERROR_DEFAULT) = 0;
    virtual void Warning(const QString&) = 0;
    virtual void ErrorList(const cowListString&, wiperrorLevelEnm errLevel = wip_ERROR_DEFAULT) = 0;
    virtual void WarningList(const cowListString&) = 0;
    virtual void Milestone(const QString&) = 0;
    virtual void Landmark(const QString&) = 0;
    virtual void Milestone(const QString&, const QString&, int, int) = 0;
    virtual void Milestone(const QString&, int) = 0;
    // Called to surround kernel intensive processing so wip messages will print to prompt
    virtual void ProcessStart() = 0;
    virtual void ProcessComplete() = 0;

};

#endif //ifdef cmdCWipReporter_h