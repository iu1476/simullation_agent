/*   -*- mode: c++ -*-   */
#ifndef nexExitException_h
#define nexExitException_h

// Begin local includes
#include <nexPrimException.h>

//
// Did the following so that I could collapse omi_FatalError into
// an ExitException. Since there are not that many users of
// omi_FatalError and ExitException, the ugliness of an extra
// Value().Err() to get the error code is acceptable.
//

struct nexExitErr
{
    QString m_Msg;
    int m_Err;

    // hack - need this for ifilt ctor
    nexExitErr() : m_Err(0) { }

    // caller just wants an exit with a status
    nexExitErr(int ExitStatus)
        : m_Err(ExitStatus)
    {

    }

    // caller passes fatal err msg and an errno
    nexExitErr(const QString& Msg, int Errno)
        : m_Msg(Msg), m_Err(Errno)
    {

    }

    const QString& Msg() const { return m_Msg; }
    int Err() const { return m_Err; }
};

NEXPRIMEXCEPTION_DECL(nexExitErr, nexExitException, 1);

#endif /* nexExitException_h */