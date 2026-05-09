/* -*- mode: c++ -*- */
#ifndef gfwNameFilter_h
#define gfwNameFilter_h

// Begin local includes
#include <QString>


/**
   This class performs file globbing-like name matching.
   A star '*' matches any number of any characters.
   A question mark '?' matches exactly one arbitrary character.
*/
class gfwNameFilter
{
public:

    /// Constructor.
    gfwNameFilter(const QString& filter);

    /// Returns true if the passed string matches the filter,
    /// false otherwise.
    bool match(const QString& filterMe);

private:
    QString filterStr;
};
    
#endif
