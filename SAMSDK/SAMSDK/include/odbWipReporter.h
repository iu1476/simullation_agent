/* -*- mode: c++ -*- */
#ifndef odbWipReporter_h
#define odbWipReporter_h

// Forward declarations

// Begin local includes
#include <wipWipReporter.h>
class aioostream;

class odbWipReporter : public wipWipReporter
{
public:
     odbWipReporter(aioostream& reporter);
     virtual void Error(const QString&,  wiperrorLevelEnm errLevel = wip_ERROR_DEFAULT);
     virtual void Warning(const QString&);
     virtual void ErrorList  (const cowListString&,  wiperrorLevelEnm errLevel = wip_ERROR_DEFAULT);
     virtual void WarningList(const cowListString&);



     virtual void Verbose(const QString&);
     virtual void Milestone(const QString&);
     virtual void Landmark(const QString&);
     virtual void Milestone(const QString&, const QString&, int, int);
     virtual void Milestone(const QString&, int);
     virtual void Print(const QString&);
     virtual void Display(const QString&);
     virtual void HistoryLandmark(const QString&);
     virtual void PrintSelected(const QString&);

     virtual int Interrupted();
     virtual void CommandDone();
     virtual void InterruptedThrow();
     void GenerateWipMessages(bool  value = false );

private:
    // Static data member for turning on/off generation of
    // WIP messages for all objects. Used in compFilOdb
    // program. Note that it really only needs to be used
    // on informational WIP messages which will be journaled
    // (e.g. Landmarks, Verbose)
    static bool  generateWipMessages;

     aioostream& reporter;
};

#endif //ifdef odbWipReporter_h



