/* -*- mode: c++ -*- */
//
// File Name: gmlEntity.h
// 
// Description: Wrapper class for caxENTITY.
//
#ifndef gmlEntity_h
#define gmlEntity_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <caxStruct.h>
#include <caxENTITY.h>

//
// Forward declarations
//

//
// Wrapper class for caxENTITY.
//
class gmlEntity : public caxENTITY
{
public:
    ///
    // Constructs gmlEntity object.
    //
    // pEntity - in - Pointer to the entity.
    //
    gmlEntity(void* pEntity)
        :   caxENTITY(pEntity)
    {
        // do nothing
    } // Constructor gmlEntity
}; // Class gmlEntity

//
// Wrapper class for caxENTITY_LIST.
//
class gmlEntityList : public caxENTITY_LIST
{
public:
    ///
    // Constructs gmlEntityList object.
    //
    gmlEntityList(int nEnt = 0);
    // Constructor gmlEntityList

   ///
   // Destructor for gmlEntityList.
   //
    ~gmlEntityList()
    {
        caxClearEntityList(this);

    } // Destructor gmlEntityList

}; // gmlEntityList

#endif // #ifndef gmlEntity_h