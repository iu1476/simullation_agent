#ifndef cowListString_h
#define cowListString_h

// Begin local includes

#include <cowList.h>
#include <QString>

COWLIST_ITER_DECL(QString, cowListString);


// In the future the following two methods will exits as members of 
// the cow_ListString class
// At that time the methods should be declared const

unsigned GetLengthShortestString( const cowListString& );
    // Determine the number of characters in the shortest string in the
    // cow_ListString
    // 0 if the list has no strings

unsigned GetLengthLongestString( const cowListString& );
    // Determine the number of characters in the longest string in the
    // cow_ListString

#endif // cow_ListString_h
