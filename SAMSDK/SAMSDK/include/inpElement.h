/*   -*- mode: c++ -*-   */
#ifndef inpElement_h
#define inpElement_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: inpElement.h
//
// Description:
//

// Includes

// Forward declarations

// Begin local includes

#include <inpMInstanceMap.h>
#include <cowMap.h>
#include <QString>
#include <omiIntTable.h>

// Class definition

class inpElement
{
public:
    inpElement();
    inpElement(QString elementType,
        const cowListInt& topology,
        int nodesDefined = 0,
        int nodeOffset = 0,
        int solidElementNumbering = 0);
    inpElement(QString elementType,
        int numNodesPerElement,
        int* topology,
        int nodesDefined = 0,
        int nodeOffset = 0,
        int solidElementNumbering = 0);
    ~inpElement();

    inpElement(const inpElement&);
    inpElement& operator=(const inpElement&);

    int numNodesPerElement() const { return m_numNodesPerElement; }
    QString type() const { return m_type; }
    const int* topology() const { return m_topology; }
    int solidElementNumbering() const { return m_solidElementNumbering; }
    int numNodesDefined() const { return m_numNodesDefined; }
    int nodeOffset() const { return m_nodeOffset; }

private:

    QString m_type;
    int* m_topology; // 16, 2
    int m_numNodesPerElement; // 24, 6
    int m_solidElementNumbering;  // for gasket elements // 28, 7
    int m_numNodesDefined;        // for gasket elements // 32, 8
    int m_nodeOffset;             // for gasket elements // 36, 9
};

OMIINTTABLE_DECL(inpElement, inpMapInt2Element);
INPM_INSTANCE_MAP_DECL(inpMapInt2Element, inpElementMap);

#endif /* inpElement_h */
