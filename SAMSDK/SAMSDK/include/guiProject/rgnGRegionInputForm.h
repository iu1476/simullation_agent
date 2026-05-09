/* -*- mode: c++ -*- */
#ifndef rgnGRegionInputForm_h
#define rgnGRegionInputForm_h

#include <mmgGRemoteModeInstaller.h>
#include <gfwQCCreateStepForm.h>
#include <rgnCRegionType.h>

class SAMDialog;
class gfwRepository;
class rgnGSetInputDB;


class rgnGRegionInputForm : public SAMProcedureForm

{
    Q_OBJECT
public:

    rgnGRegionInputForm(SAMGuiObjectManager* owner, rgnCRegionTypeEnum en);
    ~rgnGRegionInputForm();

    virtual void packageUserData(const QString& cmd);
    void Reset(const omuPrimTuple&);

protected:
    rgnGRegionInputForm(const rgnGRegionInputForm&);
    rgnGRegionInputForm& operator=(const rgnGRegionInputForm&);

    /// Returns the first dialog to be posted.
    virtual SAMDialog* getFirstDialog();

    rgnGSetInputDB* createDB; 
    omuPrimTuple initValues;  
	bool partSets; 
	bool assySets;
	rgnCRegionTypeEnum regionType;
};

#endif  