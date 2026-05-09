/* -*- mode: c++ -*- */
#ifndef aifNodeOutput_h
#define aifNodeOutput_h

///////////////////////////////////////////////////////////////////////////////
//
//  File name: aifNodeOutput.h
//
//  Description:  Converter class for odb node output - *Node Output
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <korCOdbRequest.h>
#include <korCOdbChannel.h>

// Forward declarations

// Class definition

class aifNodeOutput: public akwKeyword
{
  public:

    aifNodeOutput(const korCOdbChannel& c,
	    const korCOdbRequest&, typTypeTag, const QString& setName,
	    bool, bool, bool requireIdentifiers=true);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;


  private:

    const korCOdbChannel channel;
    const QString nset;
    const korCOdbRequest request;
    const typTypeTag procedureType;
    const bool requireIdentifiers;
    const bool defaultVariables;
    const bool allVariables;
};

#endif
