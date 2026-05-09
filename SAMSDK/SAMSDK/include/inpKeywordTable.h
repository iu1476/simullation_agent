//* -*- mode: c++ -*- */
#ifndef inpKeywordTable_h
#define inpKeywordTable_h
// Includes

// Begin Local Includes

#include <inpKeywords.h>
#include <cowListInt.h>
#include <QString>
#include <cowMap.h>
#include <cowMapInt2ListInt.h>
#include <cowMapInt2String.h>
#include <thrThreadSingleton.h>

COWMAP_ITER_DECL(QString, inpKeywordEnm, inpMapString2KeywordEnm);

// Class definition

class inpKeywordTable : public thrThreadSingleton<inpKeywordTable>
{
    friend class thrThreadSingleton<inpKeywordTable>;
    //friend class thr_ThrSingletonRegistry;
public:

    ~inpKeywordTable();

    cowListInt AllKeywords() const; // All valid keywords

    cowListInt AssemblySuboptions() const;
    cowListInt InstanceSuboptions() const;
    cowListInt ModelSuboptions() const;
    cowListInt PartSuboptions() const;

    cowListInt ParentKeywords(inpKeywordEnm kwenum) const;

    // Keyword name passed in must be in lowercase with no spaces
    bool IsValid(const inpKeywordEnm& key) const {
        return validKeywordSuboptions.IsMember(key);
    }

    const cowListInt& Suboptions(const int& key) const {
        return validKeywordSuboptions.ConstGet(key);
    }

    // Return keyword enum given the keyword name
    QString Name(inpKeywordEnm key) const {
        return enumKeywordMap.ConstGet(key);
    }

    // Return keyword enum given the keyword name
    inpKeywordEnm Enum(const QString& kw) const;

    QString FullName(const QString& keywordName) const;

    QString KeywordEnum2String(cowListInt kwIds) const;

    static int Finalize();

private:

    inpKeywordTable();
    cowListInt AllKeywordsBelow(const int& key) const;
    cowListInt AllKeywordsBelow(const cowListInt& keys) const;

    // Members

    cowMapInt2ListInt validKeywordSuboptions;
    inpMapString2KeywordEnm keywordEnumMap;
    cowMapInt2String enumKeywordMap;
};

#endif  // #ifdef inp_KeywordTable_h
