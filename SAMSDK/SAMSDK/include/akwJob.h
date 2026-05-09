#ifndef akwJob_h
#define akwJob_h

// Begin local includes
#include <cowCOW.h>
#include <kprCTypeUtils.h>

// Forward Declarations
class ajbCJob;

class akwJob
{
public:
    akwJob() {};
    virtual ~akwJob() {};
    virtual QString JobName() const = 0;
    virtual const ajbCJob& Settings() const = 0;
    virtual const kprCAnalysisProductEnm AnalysisProduct() const = 0;
    virtual bool RestartJob() const = 0;
    virtual akwJob* Copy() const = 0;
};

COWCOW2_DECL(akwJob, cowVirtual);

#endif /* akwJob_h */
