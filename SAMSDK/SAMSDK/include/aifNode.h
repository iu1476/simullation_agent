/*   -*- mode: c++ -*-   */
#ifndef aifNode_h
#define aifNode_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifNode.h
//
// Description:
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <bmeNodeData.h>

// Forward declarations
class bmeMesh;
class asoFPartInstance;
class asoKAssembly;
class akwModelInfo;
class ptoKPart;

// Class definition

class aifNode : public akwKeyword
{
public:

    aifNode(const ptoKPart& part, const akwModelInfo& mInfo);
    aifNode(const asoFPartInstance&, const akwModelInfo& mInfo);
    aifNode(const asoKAssembly&, const akwModelInfo& mInfo);
    aifNode();

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

protected:
    void WriteDataLine(QTextStream& output,
        const int& nodeLabel,
        const float& x,
        const float& y,
        float z) const;

    int offset;
    bool useLabels, hasLabels;
    bool printThirdColumn;
    double smallestReal;
    bmeNodeDataCOW nodeDataCOW;

    int NodeLabel(int nodeNum) const;
    double FindSmallestReal(double bboxLength) const;
    void CreateDisplayMesh();
};

#endif /* aifNode_h */