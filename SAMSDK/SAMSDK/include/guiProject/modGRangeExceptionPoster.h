/* -*- mode: c++ -*- */
#ifndef modGRangeExceptionPoster_h
#define modGRangeExceptionPoster_h

// Begin local includes
#include <cmdGExceptionPoster.h>
#include <omiSingleton.h>

class modGRangeExceptionPoster :
    public cmdGExceptionPoster,
    public omiSingleton<modGRangeExceptionPoster>

{
public:

    //////////////////////////////////////////////////
    // C-tor / D-tor
    modGRangeExceptionPoster();
    ~modGRangeExceptionPoster();

    //////////////////////////////////////////////////
    // Public interfaces

    void postMessage(const nexException& exc, QWidget* parent = nullptr);

    QString GenStr(const nexException& exc) const;

private:
    //////////////////////////////////////////////////
    // Methods declared private
    modGRangeExceptionPoster(const modGRangeExceptionPoster&);
    modGRangeExceptionPoster& operator=(const modGRangeExceptionPoster&);

    //////////////////////////////////////////////////
    // Data members

    // Utility variables for error message generation
    QString equalSymbol;
    QString lessThanSymbol;
};

#endif