/*   -*- mode: c++ -*-   */
#ifndef inpMUtils_h
#define inpMUtils_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: inpMUtils.h
//
// Description:  Map utilities
//

// Includes

// Forward declarations


// Begin local includes

#include <cowListString.h>
#include <cowListInt.h>
#include <cowListInt64.h>

// Class definition

struct inpMUtils
{
    static QString FormatCollectedErrors(
        const QString& title, const cowListString& badItems);
    static QString FormatCollectedErrors(
        const QString& title, const cowListInt& badItems);
    static QString RemoveQuotes(const QString&);
    static bool CompareIgnoreCase(const QString&, const QString&);
    static int FindIgnoreCase(const QString&, const QString&,
        const int start = 0);
    static QString AddQuotes(const QString&);
    static bool CompareIgnoreQuotes(
        const QString&,
        const QString&);
    static bool CompareIgnoreCaseAndQuotes(const QString&, const QString&);
    static bool Quotes(const QString&);
    static int SortCmp(const void* a, const void* b);
    static void Sort(cowListInt& ids);
    static int Sort64Cmp(const void* a, const void* b);
    static void Sort64(cowListInt64& ids);
};

#endif /* inpMUtils_h */
