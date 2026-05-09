/*  -*- mode: c++ -*-   */
#ifndef cmdGMdbCreateDone_h
#define cmdGMdbCreateDone_h

// This is used for the caefile option when it tries to recover abaqus*.rec files

// Begin Local Includes
#include <cmdGCommandDoneCB.h>
#include <QObject>

class cmdGMdbCreateDone : public QObject, public cmdGCommandDoneCB
{
    Q_OBJECT
public:

    cmdGMdbCreateDone(
        QObject* target = NULL,  // target to notify upon completion
        QByteArray message = ""    // message ID
    );

    ~cmdGMdbCreateDone();

    // This method is part of the protocol for the command done cb. Called
    // when a command finishes
    virtual void cmdContinue();


private:
    cmdGMdbCreateDone(const cmdGMdbCreateDone&);
    cmdGMdbCreateDone& operator=(const cmdGMdbCreateDone&);

    QObject* m_target;
    QByteArray m_message;
};

#endif