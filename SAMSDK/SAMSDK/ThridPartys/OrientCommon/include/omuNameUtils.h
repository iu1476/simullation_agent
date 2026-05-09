/* -*- mode: c++ -*- */
#ifndef omuNameUtils_h
#define omuNameUtils_h

//
// Begin Local Includes
//
#include <QString>
#include <climits>
#include <omuPrimString.h>


//
// Return a Python string, such a dictionary key, quoted for printing
//     in Python, for example in constructiing a Python command.
// Convert  Part-1 -> 'Part-1'
// Convert Bart's -> 'Bart\'s'  or "Bart's" depending how it is implemented
//     in omuPrimString.AsString.
//
QString omuNameString(const QString &nameString);

//
// Convert 'Bart\'s' -> Bart's
// Convert "Bart's"  -> Bart's
//
QString omuStringFromQString(const QString&);


//
// if bracket == '[' return position of [' or [" whichever is less.
// if bracket == ']' return position of '] or "]
//    *** returns pos of closing bracket (]), not quote (' or ").
// return s.Length() if neither is found.
//
int omuGetBracketKeyPos(const QString &s, char bracket, int startPos=0);

//
// Return the first key in the path.  Remove the quotes around it.
//
QString omuGetFirstKeyInPath(const QString&, int startPos = 0); 

//
// Return the last key in the path.  Remove the quotes around it.
//
QString omuGetLastKeyInPath(const QString&, int startPos = INT_MAX);

#endif  // #ifdef omuNameUtils_h
