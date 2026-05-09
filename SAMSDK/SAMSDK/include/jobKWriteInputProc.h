/* -*- mode: c++ -*- */
#ifndef jobKWriteInputProc_h
#define jobKWriteInputProc_h
// Begin Local Includes
#include <jobKAifProc.h>

// Forward declarations
class jobKWriteInputProc : public jobKAifProc
{
public:
    jobKWriteInputProc();
    ~jobKWriteInputProc();

protected:
    virtual bool FilesOverwriteStep();
    virtual bool MissingFilesStep();
    virtual QString Command() const;
    virtual QString Message(int stepNo) const;
};

#endif // #ifdef jobKWriteInputProc_h