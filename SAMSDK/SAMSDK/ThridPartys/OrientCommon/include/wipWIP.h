/* -*- mode: c++ -*- */
#ifndef  wipWIP_h
#define  wipWIP_h

// Forward declarations

class QString;
class omuPrimTuple;
template <class Item> class cowList;
typedef cowList<QString> cowListString;

// Begin local includes

#include <wipWipReporter.h>
#include <thrThreadSingleton.h>
// End Local Includes


// Class definition - wipWIP

class wipWIPBase
{
public:

    virtual void SetWipReporter(wipWipReporter*);
    wipWipReporter* GetWipReporter();
    void Error(const QString&, wiperrorLevelEnm errLevel = wip_ERROR_DEFAULT);
    void Warning(const QString&);
    void ErrorList(const cowListString&, wiperrorLevelEnm errLevel = wip_ERROR_DEFAULT);
    void WarningList(const cowListString&);

    // Interface for facility messages internationalization.
    void FacilityMessage(const QString& defaultText, int postType, int facId, int msgId, omuPrimTuple& msgArgs);

    void Verbose(const QString&);
    void Milestone(const QString&);
    void Landmark(const QString&);
    void HistoryLandmark(const QString&);
    void PrintSelected(const QString&);
    void Print(const QString&);
    void Display(const QString&);
    void Milestone(const QString&, const QString&, int, int);
    void Milestone(const QString&, int);
    int  Interrupted();
    void CommandDone();
    void InterruptedThrow();
    void RemoveWipReporter(wipWipReporter*);

    virtual ~wipWIPBase();

protected:

    wipWIPBase();
    wipWipReporter* WipReporter;

};

class wipWIP : public thrThreadSingleton<wipWIP>, public wipWIPBase
{
public:

    //    static void Finalize();    
    static int Finalize();

private:

    friend class thrThreadSingleton<wipWIP>;
    friend class thrThrSingletonRegistry;
    wipWIP();
};

#endif //#ifdef wipWIP_h