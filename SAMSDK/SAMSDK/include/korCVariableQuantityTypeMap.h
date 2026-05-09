/*   -*- mode: c++ -*-   */
#ifndef korCVariableQuantityTypeMap_h
#define korCVariableQuantityTypeMap_h

// Begin local includes
#include <omiSingleton.h>
#include <korCQuantityTypeEnm.h>
#include <korCPhysicalDimExponents.h>
#include <utlBtreeString2Int.h>

// Forward declarations
class QString;

// Class definition

class korCVariableQuantityTypeMap : public omiSingleton<korCVariableQuantityTypeMap> 
{
    friend class omiSingleton<korCVariableQuantityTypeMap>;

public:

    korCVariableQuantityTypeMap();
    ~korCVariableQuantityTypeMap();

    QString GetQualifier(korCQuantityType uType) const;
    korCPhysicalDimExponents GetExponents(korCQuantityType uType) const;
    korCQuantityType GetQuantityType(const QString& label) const; 
    korCQuantityType GetQuantityType(const korCPhysicalDimExponents& exp) const; 

private:
    void addToMap1();
    void addToMap2();
    void addToMap3();
    void addToMap4();
    utlBtreeString2Int m_map;   //maps variable to enum
};

#endif /* korCVariableQuantityTypeMap_h */
