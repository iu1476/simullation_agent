#ifndef ddbMassScaling_h
#define ddbMassScaling_h

// Begin local includes
#include <kprCMassScaling.h>
#include <ddbSet.h>

//Forward declarations
class ddbMassScaling;
class ddbSet;

class ddbMassScaling 
{
public:
    ddbMassScaling(){};

    ~ddbMassScaling(){};

    kprCMassScaling massScaling() const;

    QString objective, occurs, type, direction;
    double factor, dt;
    int frequency, numberInterval, crossSection;
    double feedRate, extrudedLength;
    ddbSet rgn;
    
private:
     void SetEnum(const QString& enumName,
		  omuPrimEnumBase& enm,
		  const QString& typeFound) const;
};

COWLIST_DECL(ddbMassScaling, ddbMassScalingList);

#endif 
