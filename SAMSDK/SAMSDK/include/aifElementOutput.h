/* -*- mode: c++ -*- */
#ifndef aifElementOutput_h
#define aifElementOutput_h

///////////////////////////////////////////////////////////////////////////////
//
//  File name: aifElementOutput.h
//
//  Description:  Printer class for odb element output (*ENERGY OUTPUT)
//
  
// Includes

// Begin local includes

#include <akwKeyword.h>
#include <korCOdbRequest.h>
#include <korCOdbChannel.h>

// Forward declarations

// Class definition

class aifElementOutput: public akwKeyword
{
  public:
 
    aifElementOutput(const korCOdbChannel& channel,
		      const korCOdbRequest&, typTypeTag, 
		      const QString& setName, bool, bool,
		      bool rebar=false);   
  
    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;


  private:

    const korCOdbChannel channel;
    const QString elset;
    const korCOdbRequest request;
    const typTypeTag procedureType;
    const bool defaultVariables;
    const bool allVariables;
    const bool rebar;
};

#endif
