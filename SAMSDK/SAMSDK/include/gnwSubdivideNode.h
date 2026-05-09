/* -*- mode: c++ -*- */
#ifndef gnwSubdivideNode_h
#define gnwSubdivideNode_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <gnwAssembler.h>

//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//

class gnwSubdivideNode : public gnwAssembler
{
public:

    gnwSubdivideNode();
    ~gnwSubdivideNode();

    void Connect(gnwNode*);

    void Enable(const gnwPinSet&);
    void Flush();
    void Sync();

    /////////////////////////////
    // Refinement level

    enum RefinementEnum
    {
        extraCoarse = 0,
        coarse,
        medium,
        fine,
        extraFine
    };

    void  RefinementLevel(RefinementEnum  level = coarse) { refinementLevel = level; }

protected:

    void Process(gnwGRPrimitiveEnum);

private:

    gnwNode* next; // 8176, 1022
    RefinementEnum  refinementLevel; // 8184, 2046
    int  nodeId[gnwPrimitive::bufSz]; // 8188, 2047

    //////////////////////////
    // Hidden
    gnwSubdivideNode(const gnwSubdivideNode&);
    gnwSubdivideNode& operator=(const gnwSubdivideNode&);
    int operator==(const gnwSubdivideNode&) const;
    int operator!=(const gnwSubdivideNode&) const;
};

#endif  // #ifdef gnwSubdivideNode_h