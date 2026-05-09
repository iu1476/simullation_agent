/* -*- mode: c++ -*- */
#ifndef omuCmdHistory_h
#define omuCmdHistory_h

//Begin Local Includes
#include <QString>
#include <cowListString.h>
#include <cowMapString2ListString.h>
#include <thrThreadSingleton.h>

class omuCmdHistory : public thrThreadSingleton<omuCmdHistory>
{
    friend class thrThreadSingleton<omuCmdHistory>;
    friend class thrThrSingletonRegistry;

    omuCmdHistory() : reportDeprecated(true), showKeysInReport(false) {}

    // the list of commands.
    cowListString commandHistory; // 0

    // lists of deprecated commands used
    cowListString deprecatedMethods; // 32
    cowListString deprecatedMembers; // 64
    cowListString deprecatedMethodsInternal; // 96
    cowListString deprecatedMembersInternal; // 128

    // dict of commands with deprecated args used
    cowMapString2ListString deprecatedArgs; // 160
    cowMapString2ListString deprecatedArgsInternal; // 184

    bool reportDeprecated; // 208
    bool showKeysInReport; // 209

public:

    // Add a new command to the history
    void Add(QString cmd);

    // Add a new command to the history
    void RemoveLast();

    // Return the history list
    cowListString GetHistory() const { return commandHistory; }

    // Clear the history list.
    void Clear() { commandHistory.Clear(); }

    static int Finalize();
    ////////////////////////////////////////////////////
    //
    // Backward Compatibilty Utilities
    //

    // Add a new command to the deprecated commands list
    void AddDeprecatedMethod(QString cmd);

    // Return the deprecated commands list
    cowListString GetDeprecatedMethods() const { return deprecatedMethods; }

    // Return the internal deprecated commands list
    // Used to keep track of deprecated methods during execFile
    cowListString GetDeprecatedMethodsInternal() const { return deprecatedMethodsInternal; }

    // Clear the deprecated commands list.
    void ClearDeprecatedMethods() { deprecatedMethods.Clear(); }

    // Clear the internal deprecated commands list.
    void ClearDeprecatedMethodsInternal() { deprecatedMethodsInternal.Clear(); }

    // Add a new command to the deprecated commands list
    void AddDeprecatedMember(QString cmd);

    // Return the deprecated members list
    cowListString GetDeprecatedMembers() const { return deprecatedMembers; }

    // Return the internal deprecated members list
    cowListString GetDeprecatedMembersInternal() const { return deprecatedMembersInternal; }

    // Clear the deprecated commands list.
    void ClearDeprecatedMembers() { deprecatedMembers.Clear(); }

    // Clear the internal deprecated members list.
    void ClearDeprecatedMembersInternal() { deprecatedMembersInternal.Clear(); }

    // Add a new arg to the deprecated args list
    void AddDeprecatedArgs(QString cmd, cowListString args);

    // Return the deprecated args list
    cowMapString2ListString GetDeprecatedArgs() const
    {
        return deprecatedArgs;
    }

    // Return the internal deprecated args list
    cowMapString2ListString GetDeprecatedArgsInternal() const
    {
        return deprecatedArgsInternal;
    }

    // Clear the deprecated args list.
    void ClearDeprecatedArgs()
    {
        deprecatedArgs.Clear();
    }

    // Clear the internal deprecated args list.
    void ClearDeprecatedArgsInternal()
    {
        deprecatedArgsInternal.Clear();
    }


    bool ReportDeprecated() const { return reportDeprecated; }
    void SetReportDeprecated(bool cd) { reportDeprecated = cd; }
    bool ShowKeysInReport() const { return showKeysInReport; }
    void SetShowKeysInReport(bool val) { showKeysInReport = val; }


};

#endif