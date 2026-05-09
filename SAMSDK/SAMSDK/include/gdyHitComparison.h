/* -*- mode: c++ -*- */
#ifndef gdyHitComparison_h
#define gdyHitComparison_h

#include <omiSingleton.h>

class gdySingleCompHit;

class gdyHitComparison : public omiSingleton<gdyHitComparison>
{
    friend class omiSingleton<gdyHitComparison>;
    gdyHitComparison();

public:
    const gdySingleCompHit* GetHigherPriorityHit(
        const gdySingleCompHit* hit1,
        const gdySingleCompHit* hit2,
        double tolerance
    );

private:
    int priorityTable[20]; // 0
    int basicTypeTable[20]; // 80
};

#endif
