/* -*- mode: c++ -*- */
#ifndef modCPickProcedure_h
#define modCPickProcedure_h

//
// Begin Local Includes
//
#include <modCProcedure.h>

//
// Class definition
//

class modCPickProcedure : public modCProcedure
{
    // Intentionally suppress generation of copy constructor and 
    // assignment operator.
    modCPickProcedure(const modCPickProcedure&);
    modCPickProcedure& operator=(const modCPickProcedure&);

public:
    virtual ~modCPickProcedure();

protected:
    modCPickProcedure(bool _removeBtns = false);
    modCPickProcedure(const modCModePreReq& pr, bool _removeBtns = false);
    virtual void AddSpecialOptions();
    virtual void removeSpecialOptions();

private:
    void InitializePick();
    bool spOptions; // 1840

};

#endif  // #ifdef modCPickProcedure_h