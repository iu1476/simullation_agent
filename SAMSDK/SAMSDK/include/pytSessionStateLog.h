/* -*- mode: c++ -*- */

//
// Begin Local Includes
//
#include <pytJournal.h>

class pytSessionStateLog : public pytJournal
{
public:
    pytSessionStateLog() : pytJournal(REPLAY_STATE_FILE_NAME)
    {
		// we are not versioning this file so just make sure its empty
		Empty();
	}
};

