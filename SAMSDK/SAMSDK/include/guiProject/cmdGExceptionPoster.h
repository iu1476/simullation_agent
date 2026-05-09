/* -*- mode: c++ -*- */
#ifndef cmdGExceptionPoster_h
#define cmdGExceptionPoster_h

//
// Begin local includes
//
#include <QString>
#include <nexException.h>

class QWidget;

//
// Class definition
//

class cmdGExceptionPoster
{
public:
    virtual void postMessage(
        const nexException& exc,
        QWidget* parent = 0
    );

protected:
    virtual QString GenStr(const nexException&) const;

    bool InitializePoster();

    QString AddLineBreaks(
        const QString&,
        const uint,
        bool noOpIfPreformatted = false
    ) const;

    cmdGExceptionPoster();

    virtual ~cmdGExceptionPoster() {};

protected:

    bool initializedPoster; // 8

private:
    cmdGExceptionPoster(const cmdGExceptionPoster&);
    cmdGExceptionPoster& operator=(const cmdGExceptionPoster&);
};

#endif