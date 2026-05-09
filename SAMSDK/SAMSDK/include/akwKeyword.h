/*   -*- mode: c++ -*-   */
#ifndef akwKeyword_h
#define akwKeyword_h

class QTextStream;

// Begin local includes
#include <cowArrayCOW.h>
#include <cowList.h>
#include <cowMap.h>

// Class definition

class akwKeyword
{
protected:

    akwKeyword();

public:

    virtual ~akwKeyword();
    virtual akwKeyword* Copy() const = 0;

    virtual void Write(QTextStream&) const = 0;
    virtual bool IsEmpty() const; // Will this print anything?
};

// Define a keyword cow, a list of keywords, and a map of keyword cows

COWARRAYCOW2_DECL(akwKeyword, cowVirtual);
COWLIST_DECL(akwKeywordCOW, akwKeywordList);
COWMAP_ITER_DECL(QString, akwKeywordList, akwKeywordListMap);
COWMAP_ITER_DECL(QString, akwKeywordListMap, akwKeywordListMapMap);

#endif /* akwKeyword_h */