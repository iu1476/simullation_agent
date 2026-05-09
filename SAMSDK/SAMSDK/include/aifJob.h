#ifndef aifJob_h
#define aifJob_h

// Begin local includes
#include <akwJob.h>
#include <ajbCJob.h>
#include <basNewModel.h>
#include <kprCTypeUtils.h>

class aifJob : public akwJob
{
public:

    aifJob(const QString& theJobName, const ajbCModelJob& theJob, const basNewModel& theModel);
    aifJob(const QString& theJobName, const ajbCInputFileJob& theJob);
    ~aifJob();

    virtual QString JobName() const;
    virtual const ajbCJob& Settings() const;
    virtual bool RestartJob() const;
    virtual akwJob* Copy() const;

    const ajbCJob::InputEnm inputType; // Model or input file
    const QString jobName;
    const ajbCJobCOW settings;
    const basNewModel model;

    virtual const kprCAnalysisProductEnm AnalysisProduct() const;
};

#endif /* aifJob_h */