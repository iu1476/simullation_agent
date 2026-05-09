/*   -*- mode: c++ -*-   */
#ifndef aifBlockHeader_h
#define aifBlockHeader_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifBlockHeader.h
//
// Description:  Creates a block header for a group of EOs. 
// Invoking the xxxHeader() method will return a block header 
// keyword the first time, and nothing (null keyword) every 
// subsequent time.
// 
//

// Includes

// Begin local includes
#include <akwKeyword.h>
#include <cowBtreeStringInt.h>

// Forward declarations

// Class definition
class aifBlockHeader 
{
  public:

    aifBlockHeader(const QString& comment);
    
    const akwKeyword& AssyHeader();
    const akwKeyword& ModelHeader();
    const akwKeyword& StepHeader(const QString& stepName);

  private:
    akwKeywordCOW header; // 0
    akwKeywordCOW null; // 16

    bool wroteAssyHeader; // 32
    bool wroteModelHeader; // 33
    cowBtreeStringInt wroteStepHeader; // 40

};

#endif /* aifBlockHeader_h */
