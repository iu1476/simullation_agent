/* -*- mode: c++ -*- */
#ifndef SAMTableKeyword_h
#define SAMTableKeyword_h


// Begin local includes

#include <SQTIAPI.h>
#include <SAMComTableKeyword.h>
#include <SAM2DArrayString.h>

// Forward declarations

class SAMGuiCommand;


/**
 *  This class is designed for command keywords that have table values.
 */
class SQTIAPI SAMTableKeyword : public SAMComTableKeyword
{
    Q_OBJECT
public:

public:

    /// Constructor.
    SAMTableKeyword(
        SAMGuiCommand *command,         ///< Host command.
        const QString &name,           ///< Keyword name.
        bool isRequired = false,      ///< true if this keyword is a required argument.
        int minLength = 0,            ///< Minimum (and default) row length.
        int maxLength = -1,           ///< Maximum row length (-1 => unlimited).
        uint opts = 0                 ///< Options.
    );

    /// Destructor.
    ~SAMTableKeyword();


public:

    // Overrides from SAMKeyword

    /// Returns the name of the table keyword type.
    QString getTypeName() const;
};


#endif  // #ifdef afxI_SAMTableKeyword_h
