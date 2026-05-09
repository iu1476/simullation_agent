// rgnC_Types.h

#ifndef rgnCTypes_h
#define rgnCTypes_h

// Begin local includes

//
// Constants
//

// Enumerations for type of part or assembly
enum rgnCPartAssyType 
{
    rgnC_TYPE_GEOMETRY, // Geometric
    rgnC_TYPE_MESH,     // Mesh
    rgnC_TYPE_MIXED,    // Mixed
    rgnC_TYPE_INVALID   // invalid
};

// Enumeration to define regeneration behavior of sets during merge
enum rgnCMergeSetEnum 
{
    rgnC_MERGE_EXACT,    // find an exact match
    rgnC_MERGE_ANY       // Find any entity
};

// Enumeration to determine recovery of the set.
enum rgnCRecoveryEnum 
{
    rgnC_FULL_RECOVERY,     // All recovered
    rgnC_PARTIAL_RECOVERY,  // Partial recovery
    rgnC_NONE_RECOVERY      // None recovered
};

// Enumneration specifying what types of entities may be picked:
// geometry entities or mesh entities or both
enum rgnCPickableTypesEnm
{
    rgnC_PICK_UNKNOWN = 0,
    rgnC_PICK_GEOMETRY = 1,
    rgnC_PICK_MESH = 2,
    rgnC_PICK_GEOMETRY_OR_MESH = 3
};


#endif  // #ifdef rgnC_Types_h