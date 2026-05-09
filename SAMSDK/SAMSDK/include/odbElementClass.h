/* -*- mode: c++ -*- */
#ifndef odbElementClass_h
#define odbElementClass_h

// Begin local includes
#include <bmeElementData.h>

class odbElementClass
{
public:   
    const QString & typeLabel() const;
    const QString & categoryLabel() const;
    int numElements() const;
    int numNodesPerElement() const;
    int numIntegrationPointsPerElement() const;
    int numFacesPerElement() const;
    int maxIntegrationPointsPerFace() const;
    int numIntegrationPointsPerFace(int face) const;

private:
    bmeElementDataCOW  m_data;
    int m_index;

public:   // undocumented and unsupported
    odbElementClass();
    odbElementClass(const bmeElementData& data, int index);

};

#endif // #ifndef odbElementClass_h