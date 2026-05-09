/* -*- mode: c++ -*- */
//
// File Name: pytSessionLog.C
//
// Description:
//
//     This is a pytJournal wich is setup as the session log file.
//

//
// Begin Local Includes
//
#include <pytJournal.h>

class pytSessionLog : public pytJournal
{
public:
    pytSessionLog() : pytJournal(REPLAY_FILE_NAME)
    {
        VersionJournal();
    }
};
