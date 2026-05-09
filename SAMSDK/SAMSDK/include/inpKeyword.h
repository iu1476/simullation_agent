/*   -*- mode: c++ -*-   */
#ifndef inpKeyword_h
#define inpKeyword_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: inpKeyword.h
//
// Description:  
//

// Includes

// Forward declarations

class inpKeyword;
class inpVisitor;

// Begin local includes

#include <inpData.h>
#include <inpKeywords.h>
#include <inpKeywordTable.h>
#include <cowListString.h>
// Class definition

class inpItem
{
public:

    inpItem();
    inpItem(int);
    inpItem(bool);
    inpItem(double);
    inpItem(const QString&);

    inpTypes::typeEnm Type() const { return type; }
    QString AsString() const;
    int AsInt() const;
    double AsDouble() const;

private:

    inpTypes::typeEnm type;

    int ival;
    bool bval;
    double dval;
    QString sval;
};

COWMAP_ITER_DECL(QString, inpItem, inpParameterMap);
COWLIST_DECL(inpKeyword, inpKeywordList);
COWLIST_DECL(inpItem, inpItemList);
COWMAP_ITER_DECL(QString, inpItemList, inpItemListMap);

class inpKeyword
{
public:

    inpKeyword();
    inpKeyword(const QString& keywordName);
    inpKeyword(const inpKeywordEnm& key);
    inpKeyword(const inpKeywordEnm& key, const QString& fileName);
    inpKeyword DeepCopy() const;

    inpKeywordEnm key;
    inpKeywordEnm parentKey;
    inpParameterMap parameters;
    inpDataArray data;
    inpKeywordList suboptions;

    QString  m_fileName;
    int         m_lineNumber;
    bool m_encrypted;
    cowListString m_comments;

    QString Name() const;
    QString Print(bool printSuboptions = true) const;
    void Accept(inpVisitor&);
    bool hasSuboption(const inpKeywordEnm& key);
    bool HasParameter(const QString& name) const;
    bool Is(inpKeywordEnm keyEnm) const { return (key == keyEnm); }

    int GetParameterAsInt(const QString& name, int defaultValue = 0) const;
    double GetParameterAsDouble(const QString& name, double defaultValue = 0.0) const;
    QString GetParameterAsString(const QString& name, QString defaultValue = "") const;
    bool isEncrypted() const { return m_encrypted; }
    int lineNumber() const { return m_lineNumber; }
    QString fileName() const { return m_fileName; }
};

typedef cowMap<QString, inpKeywordList> inpKeywordListMap;

#endif /* inpKeyword_h */
