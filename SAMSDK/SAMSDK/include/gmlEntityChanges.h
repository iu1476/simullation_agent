/* -*- mode: c++ -*- */
#ifndef gmlEntityChanges_h
#define gmlEntityChanges_h

// this is a container of maps

// Begin local includes
#include <omiIntTableInt.h>
#include <cowListInt.h>

// End local includes

class gmlEntityChanges
{
public:

    // Constructor
    gmlEntityChanges() {};
    ~gmlEntityChanges() {};

    gmlEntityChanges(const gmlEntityChanges& obj);
    gmlEntityChanges& operator=(const gmlEntityChanges& obj);

    void ClearAll();
    void Print()const;
    bool IsEmpty()const;
    omiIntTableInt changedEntities;
    cowListInt newEntities;
    cowListInt deletedEntities;
};

#endif