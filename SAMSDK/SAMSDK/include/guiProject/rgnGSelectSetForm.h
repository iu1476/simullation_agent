/* -*- mode: c++ -*- */
#ifndef rgnGSelectSetForm_h
#define rgnGSelectSetForm_h


#include <cowListInt.h>
#include <cowListString.h>
#include <SAMProcedureForm.h>

class rgnGSelectSetDB;
class SAMDialog;
class omuPrimTuple;

class rgnGSelectSetForm : public SAMProcedureForm
{
    Q_OBJECT
public:
    rgnGSelectSetForm(SAMGuiObjectManager* owner);
    ~rgnGSelectSetForm();
    virtual void Reset(const omuPrimTuple&);

    void packageUserData(const QString&);
    omuPrimTuple InitValues() const { return initValues; }

private:

    rgnGSelectSetForm(const rgnGSelectSetForm&);
    rgnGSelectSetForm& operator=(const rgnGSelectSetForm&);

    void activate();


	rgnGSelectSetDB* db;
    omuPrimTuple initValues; 
    cowListInt selectedRegionTypes; 
   
    cowListString selectedRegionNames; 
    bool partSets; 
    bool assySets; 
protected:
    virtual SAMDialog* getFirstDialog();
};

#endif  