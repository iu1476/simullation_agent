/* -*- mode: c++ -*- */
#ifndef aifRestart_h
#define aifRestart_h
///////////////////////////////////////////////////////////////////////////////
//
//  File name: aifRestart.h
//
//  Description:  Converter class for *Restart
//
  
// Includes

// Begin local includes 

#include <akwKeyword.h>
// todo 
#include <kprCRestart.h>
#include <typTypeTag.h>

// Forward declarations

// Class definition

class aifRestart: public akwKeyword
{
  public:
 
    aifRestart(const kprCRestart&);
    aifRestart(int stepNumber, int increment, bool endStep, typTypeTag _procType, bool fatigue);   // Read

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;


  private:

    void WriteRestartWrite(QTextStream&) const;
    void WriteRestartRead(QTextStream&) const;

    kprCRestartCOW restart; 
    int stepNumber, increment;
    bool endStep;
    bool fatigue;
    typTypeTag procedureType;
};

#endif // end of the definition of 'aifRestart' class
