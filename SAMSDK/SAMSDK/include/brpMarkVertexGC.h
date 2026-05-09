// brpMarkVertexGC.h
#ifndef brpMarkVertexGC_h
#define brpMarkVertexGC_h

// Begin local includes
#include <qglobal.h>
#include <omuTableInt.h>

// End local includes

class brpMarkVertexGC
{
public:

    brpMarkVertexGC();
    ~brpMarkVertexGC();

    brpMarkVertexGC(const brpMarkVertexGC&);
    brpMarkVertexGC& operator=(const brpMarkVertexGC&);

    ///////////////////////////////////////////////////////////////////
    // Flags denoting values for marking vertices.  [default = NoVertices]
    enum MarkType {
        NoVertices,
        AllVertices,
        SomeVertices    // See below
    };

    MarkType GetMarkType() const;
    void SetMarkType(MarkType);

    // In the case of SomeVertices, the vertices to mark are
    // accessed by the following methods.

    void SetVertex(uint, bool);
    bool GetVertex(uint) const;

private:
    MarkType mark_type;
    omuTableInt vertex_table;
};

#endif /* brpMarkVertexGC_h */
