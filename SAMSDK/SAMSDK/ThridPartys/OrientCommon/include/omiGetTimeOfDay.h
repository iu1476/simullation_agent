#ifndef omiGetTimeOfDay_h
#define omiGetTimeOfDay_h

#include <sys/types.h>
#include <time.h>

class omiTime
{
public:
    omiTime(time_t seconds,int useconds)
	: sec(seconds),usec(useconds) {}

    double Time() const {return (double)sec + ((double) usec*1.e-6);}
    time_t Seconds() const {return sec;}
    int    MicroSeconds() const {return usec;}

private:
    time_t sec;		/* seconds */
    int   usec;	/* and microseconds */
};

omiTime omiGetTimeOfDay();

double omiGetTimeStamp();

//Increments a counter and returns its value everytime it is called
// Will fail after 1e15 calls
double omiGetTimeCounter();

// Sets time form which above counter is to start
void omiSetTimeCounterStart(double);

// return the total cpu time todate.
double omiGetCPUTime();


#endif /* ifndef FE_GetTimeOfDay_h */
