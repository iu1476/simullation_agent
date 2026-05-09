/* -*- mode: c++ -*- */
#ifndef jobKSubmitProc_h
#define jobKSubmitProc_h
// File Name: jobKSubmitProc.h

// Begin Local Includes
#include <jobKAifProc.h>
#include <cowListString.h>

// Forward declarations

// Class definition
class jobKSubmitProc : public jobKAifProc
{
public:
    // Constructors, Destructor
    jobKSubmitProc();
    ~jobKSubmitProc();

protected:
    const bool ExecuteFilesOverwriteStep(); // NOT VIRTUAL!!!!
    void CheckSubmodelCompleteness(QString& msg, bool& canContinue);
    cowListString &Extensions() { return extensions; }
    virtual bool MissingFilesStep();

private:
    virtual bool FilesOverwriteStep();
    virtual QString Command() const;
    virtual QString Message(int stepNo) const;
    void CloseOpenOdb() const;

    cowListString extensions;
};

#endif // #ifdef jobKSubmitProc_h

