#ifndef ddrTimeStamp_h
#define ddrTimeStamp_h

// Begin local includes
#include <omiGetTimeOfDay.h>

class ddrDdbTimeStamp
{
public:
    ddrDdbTimeStamp();
    ddrDdbTimeStamp(const ddrDdbTimeStamp& rhs);

    ddrDdbTimeStamp& operator=(const ddrDdbTimeStamp& rhs);
    operator unsigned int() const { return ts; }
private:
    static unsigned int counter;
    unsigned int ts;
};

#endif