/* -*- mode: c++ -*- */
#ifndef  wipWipReporter_h
#define  wipWipReporter_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: wipWipReporter.h
//
// Description: This class implements the strategy participant of the pattern
// Strategy described in GOF (pg 315).
//      

// Begin local includes

// Forward declarations

class QString;
template <class Item> class cowList;
typedef cowList<QString> cowListString;


enum wiperrorLevelEnm 
{
    wip_ERROR_DEFAULT = 0,
    wip_ERROR_CONTINUE = 1,
    wip_ERROR_FATAL = 2
};

enum wipMessagePostTypeEnm
{
    wip_WARNING_NO_DIALOG,
    wip_WARNING_DIALOG_POSTING,
    wip_DISMISSABLE_WARNING_DIALOG_POSTING,
    wip_ITEM_LIST_WARNING_DIALOG_POSTING,
    wip_MILESTONE,
    wip_MILESTONE_PERCENT,
    wip_MILESTONE_COUNT,
    wip_LANDMARK,
    wip_VERBOSE
};

class omuPrimTuple;

// Class definition - wipWipReporter

class wipWipReporter
{
public:

    wipWipReporter() :
        showWarnings(true),
        showMilestones(true),
        showLandmarks(true),
        showHistoryLandmarks(true),
        showPrintSelected(true),
        showVerboses(true),
        showDisplays(true) {}

    virtual ~wipWipReporter();

    virtual void Error(const QString&, wiperrorLevelEnm errLevel = wip_ERROR_DEFAULT) = 0;
    virtual void Warning(const QString&) = 0;
    virtual void ErrorList(const cowListString&, wiperrorLevelEnm errLevel = wip_ERROR_DEFAULT) = 0;
    virtual void WarningList(const cowListString&) = 0;

    // Interface for facility messages internationalization.
    virtual void FacilityMessage(const QString& defaultText, int postType, int facId, int msgId, omuPrimTuple& msgArgs);

    virtual void Verbose(const QString&) = 0;
    virtual void Milestone(const QString&) = 0;
    virtual void Landmark(const QString&) = 0;
    virtual void HistoryLandmark(const QString&) = 0;
    virtual void PrintSelected(const QString&) = 0;
    virtual void Print(const QString&) = 0;
    virtual void Display(const QString&) = 0;

    // Used by the kernel
    virtual void Milestone(const QString&, const QString&, int, int) = 0;
    virtual void Milestone(const QString&, int) = 0;

    virtual int  Interrupted() = 0;
    virtual void CommandDone() = 0;
    virtual void InterruptedThrow() = 0;

    // methods for enabling/disabling messages by type.
    void SetShowWarningsState(bool val) { showWarnings = val; }
    void SetShowMilestonesState(bool val) { showMilestones = val; }
    void SetShowLandmarksState(bool val) { showLandmarks = val; }
    void SetShowHistoryLandmarksState(bool val) { showHistoryLandmarks = val; }
    void SetShowPrintSelectedState(bool val) { showPrintSelected = val; }
    void SetShowVerbosesState(bool val) { showVerboses = val; }
    void SetShowDisplaysState(bool val) { showDisplays = val; }

    void SetMessagesState(bool warnSt, bool mileSt, bool landSt, bool historylandSt, bool printSelectedlandSt, bool verbSt, bool dispSt)
    {
        showWarnings = warnSt,
        showMilestones = mileSt,
        showLandmarks = landSt,
        showHistoryLandmarks = historylandSt,
        showPrintSelected = printSelectedlandSt,
        showVerboses = verbSt,
        showDisplays = dispSt;
    }

    // methods for querying about the state enabled/disabled of messages
    bool GetShowWarningsState() { return showWarnings; }
    bool GetShowMilestonesState() { return  showMilestones; }
    bool GetShowLandmarksState() { return showLandmarks; }
    bool GetShowHistoryLandmarksState() { return showHistoryLandmarks; }
    bool GetShowPrintSelectedState() { return showPrintSelected; }
    bool GetShowVerbosesState() { return showVerboses; }
    bool GetShowDisplaysState() { return showDisplays; }

protected:

    // boolean members for messages by type enabled/disabled state.
    bool showWarnings; // 8
    bool showMilestones; // 9
    bool showLandmarks;
    bool showHistoryLandmarks;
    bool showPrintSelected;
    bool showVerboses;
    bool showDisplays;
};

#endif //ifdef wipWipReporter_h
