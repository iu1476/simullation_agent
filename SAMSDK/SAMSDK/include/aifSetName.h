/*   -*- mode: c++ -*-   */
#ifndef aifSetName_h
#define aifSetName_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifSetName.h
//
// Description: This class is a wrapper on rgnCRegion used to 
// disambiguate the names of regions 

// Includes


#include <rgnCRegion.h>

// Forward declarations
class akwModelInfo;

// Class definition

class aifSetName  
{
  public:
    
    aifSetName(const rgnCRegion& , 
                const akwModelInfo& modelInfo);
    
    enum regionContext {
        PART_SCOPE = 0,
        INSTANCE_SCOPE,
        ASSEMBLY_SCOPE,
        GLOBAL_SCOPE
    };
    
    QString 
        UniqueSetName(
            regionContext currentScope = ASSEMBLY_SCOPE);
    
    QString
        UniqueSetName(QString inName,
                      regionContext currentScope = ASSEMBLY_SCOPE);

    // Overloaded function for contactNodeSets
    QString 
        UniqueSurfaceName(
            regionContext currentScope = ASSEMBLY_SCOPE); 

    void Postfix(const QString& pf){ postFix = pf;}

    static bool IsInternal(const QString& name);
    static void SplitName(const QString& inName, 
                          QString& path, QString& name);
    static QString QuoteIfNeeded(QString inName);
    static QString Unquote(QString inName);
    static bool IsQuoted(QString in);

  private:

    QString GetAssemblyScopeSetName(QString in) const;

    const rgnCRegion region;
    const akwModelInfo& modelInfo;
    QString postFix;
};

#endif /* aifSetName_h */
