/* -*- mode: c++ -*- */
#ifndef gdyDisplayData_h
#define gdyDisplayData_h

// Begin local includes
#include <omuAtom.h>

// Forward Declarations
class gdyDisplayRep;

class gdyDisplayData
{

public:
    // Constructor, Destructor
    gdyDisplayData(double timestamp, const gdyDisplayRep* drep);
    virtual ~gdyDisplayData();

    // Type
    virtual omuAtom Type() const = 0;
    virtual omuAtom EvalType() const = 0; // type of evaluated data.

    // Time stamp
    double TimeStamp() const { return timeStamp; }
    const gdyDisplayRep* DisplayRep()const { return displayRep; }

private:

    double timeStamp; // 8, 1
    const gdyDisplayRep* displayRep; // 16, 2

    //////////////////
    // Hidden
    gdyDisplayData(const gdyDisplayData&);
    gdyDisplayData& operator=(const gdyDisplayData&);
    int operator==(const gdyDisplayData&) const;
    int operator!=(const gdyDisplayData&) const;
};

#endif  // #ifdef gdyDisplayData_h