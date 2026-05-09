/* -*- mode: c++ -*- */
#ifndef odbMassScaling_h
#define odbMassScaling_h

// Begin local includes
#include <QString>
#include <odbSet.h>
#include <ddbMassScaling.h>

// Forward declarations

class odbMassScaling 
{
public:
    odbMassScaling(const QString objective="SEMI_AUTOMATIC",
		    const odbSet& region=odbSet(),
		    const QString occurs="AT_BEGINNING",
		    const QString type="BELOW_MIN",
		    double factor=0.0,
		    double dt=0.0,
		    int frequency=0,
		    int numberInterval=0,
		    double feedRate=0.0,
		    double extrudedLength=0.0,
		    int crossSection=0,
		    const QString direction="GLOBAL_X");
		    
    


private:
    ddbMassScaling ms;

public:   //undocumented and unsupported
    ddbMassScaling massScaling() const;

};

class odbMassScalingList 
{
public:
    odbMassScalingList(){};
    
    void append(const odbMassScaling& ms);

private:
    ddbMassScalingList msList;

public:   //undocumented and unsupported
    kprCMassScalingList massScalingList() const;
};

#endif // odbMassScaling_h

