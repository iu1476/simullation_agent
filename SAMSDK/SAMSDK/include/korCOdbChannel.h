/*   -*- mode: c++ -*-   */
#ifndef korCOdbChannel_h
#define korCOdbChannel_h

// This class should be eliminated and is a leftover from
// nonpropagating output.  For now what remains is a "shell"
// used mostly for generating input files.

// Includes

// Begin local includes
#include <korCOdbRequest.h>
#include <typTypeTag.h>
#include <omuPrimEnum.h>


// Forward declarations

// Class definition

class korCOdbChannel
{
public:

    korCOdbChannel(bool isFieldChannel);
    ~korCOdbChannel();

    korCOdbChannel* Copy() const;

    // Enums
    enum TypeEnm 
    {
        FIELD = 1,
        HISTORY = 2
    };
    // Data members

    TypeEnm type; // 0
    korCListOdbRequest request; // 8, 2
};

typedef omuPrimEnum<korCOdbChannel::TypeEnm, 1> korCOdbChannelTypeConst;

#endif /* korCOdbChannel_h */