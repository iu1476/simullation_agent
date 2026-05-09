/* -*- mode: c++ -*- */
#ifndef SAMCmdLineOptions_h
#define SAMCmdLineOptions_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: SAMCmdLineOptions.h
//
// Description:
//
//    class that encapsulates the command line options.
//


//
// Includes
//

// Begin local includes
#include <QString>
#include <QFileInfo>

/**
 *  This class provides methods for processing command line arguments.
 */
class  SAMCmdLineOptions
{
public:
    SAMCmdLineOptions()
        : initCommand("from sam import *\nfrom samConstants import *"),
        recoverFileName("."),
        replayFileName("."),
        rtFileName("."),
        startFileName("."),
        mdbRecoverFile("."),
        caeFileOption(false),
        pythonScriptFilename("."),
        guiRTScriptFilename("."),
        odbFilename("."),
        mdbFilename("."),
        guiPrefsFilename("."),
        runIconic(false),
        runAbaqusTester(false),
        hasGuiLogFile(false),
        postStartupDialog(true),
        loadSavedOptions(true),
        atxPort("-1")
    {}

    int ParseCommand(
        int argc,		// number of command line arguments
        char** argv,		// command line arguments
        bool tellIfNoOption = false  // warn if arg not associated with option
    );

    bool IsAttachSession() const     // attach to a running session?
    {
        return !attach.isEmpty();
    }

    bool IsRemoteSession() const
    {
        return !(host.isEmpty());
    }

    bool IsRecoveryStartup() const
    {
        return !recoverFileName.baseName().isEmpty();
    }

    bool IsReplayStartup() const
    {
        return !replayFileName.baseName().isEmpty();
    }

    bool IsRT() const
    {
        return !rtFileName.baseName().isEmpty();
    }

    bool IsStart() const
    {
        return !startFileName.baseName().isEmpty();
    }

    bool IsCaeFile() const
    {
        return caeFileOption;
    }

    bool LoadSavedOptions() const
    {
        return loadSavedOptions;
    }

    QFileInfo MdbFileName() const
    {
        return mdbFilename;
    }

    bool HasMdbFilename() const
    {
        return !mdbFilename.baseName().isEmpty();
    }

    bool HasOdbFilename() const
    {
        return !odbFilename.baseName().isEmpty();
    }

    bool HasGuiPrefsFilename() const
    {
        return !guiPrefsFilename.baseName().isEmpty();
    }

    bool RunIconic() const { return runIconic; }

    bool RunAbaqusTester() const { return runAbaqusTester; }

    bool hasGuiLogScript() const { return hasGuiLogFile; }

    bool PostStartupDialog() const { return postStartupDialog; }

    QString   AttachAddr()  const { return attach; }
    QString   SessionPath() const { return session; }
    QString   HostName()    const { return host; }
    QString   DebugFlags()  const { return debugFls; }
    QFileInfo RecoverFile() const { return recoverFileName; }
    QFileInfo ReplayFile()  const { return replayFileName; }
    QString   InitialCommand() const { return initCommand; }
    QString   StartCmd()       const { return startCmd; }
    QFileInfo MdbRecoverFile() const { return mdbRecoverFile; }
    QFileInfo PythonScriptFilename() const { return pythonScriptFilename; }
    QFileInfo StartFileName() const { return startFileName; }
    QFileInfo GUIRTScriptFilename() const { return guiRTScriptFilename; }
    QFileInfo ODBFilename() const { return odbFilename; }
    QFileInfo MDBFilename() const { return mdbFilename; }
    QFileInfo GuiPrefsFileName() const { return guiPrefsFilename; }

    QString   EnvStartupKey() const { return envStartupKey; }

    QString AtxPort() const { return atxPort; }

private:
    QString   attach;
    QString   session;
    QString   host;
    QString   debugFls;
    QFileInfo recoverFileName;
    QFileInfo replayFileName;
    QString   initCommand;
    QFileInfo rtFileName;
    QFileInfo startFileName;
    QString   startCmd;
    QFileInfo mdbRecoverFile;
    QFileInfo pythonScriptFilename;
    QFileInfo guiRTScriptFilename;
    QFileInfo odbFilename;
    QFileInfo mdbFilename;
    QFileInfo guiPrefsFilename;
    bool runIconic;
    bool runAbaqusTester;
    bool hasGuiLogFile;
    bool postStartupDialog;
    bool caeFileOption; //indicates if we are running the -caeFile option
    bool loadSavedOptions;
    QString envStartupKey;
    QString atxPort;
};

#endif