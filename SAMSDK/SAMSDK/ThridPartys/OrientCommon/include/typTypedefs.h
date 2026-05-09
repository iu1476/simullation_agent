#ifndef typTypedefs_h
#define typTypedefs_h
/* -*- mode: c++ -*- */

//
// Forward Declarations
//

//
// Includes
//

// Begin local includes

#include <typTypeTag.h>

// Forward Decls (so this inferior facility doesn't have knowledge
// of the superior ipc and pnt facilities)

class aioostream;
class bioIfilter;
class bioOfilter;
class pntPrettyPrint;
class memHeap;
class memObjectPtr;
class memObjectObj;
class objObjectPtr;
class objObjectObj;

//
// Function typedefs for boxed types.
//

// Construct a smartptr from an ipc input filter

typedef objObjectPtr(*typCtor) (bioIfilter&);

/*
 *	Uttam and I believe that the ability to construct a handle
 * and call a virtual method on all heap objects eliminates then
 * need for these routines.
 *
 *	They could be useful for simple types, but we believe that
 * the compiler always has enough information to support this case
 * since we have no intention of dynamic instantiation of templates
 * with simple types for FER.
 */

 // Write an object out to an ipc output filter
typedef bioOfilter& (*typoutMarshall) (bioOfilter&,
	const objObjectPtr&);

// Pretty print the object passed as the second arg
typedef pntPrettyPrint& (*typPntPrint) (pntPrettyPrint&,
	const objObjectPtr&);

// Construct a smartptr given a body pointer; To be removed in type
// table cleanup.

typedef void* typHandleCtor;


// typedefs for p0 read & write routines to a stream 
// Note: the void* stuff is to keep from imposing a common base
// class on p0 objects at the cost of some loss of type safety.

typedef void         (*typReadMsgFunc)(bioIfilter&, void*);
typedef bioOfilter& (*typWriteMsgFunc)(bioOfilter&, const void*);

// Pretty print the void* object passed as the second arg
typedef pntPrettyPrint& (*typPrintFunc) (pntPrettyPrint&,
	const void*);

// return a constructed object of a certain type
typedef void* (*typCtorMsgFunc)(bioIfilter&, void*);

// Delete an object received and constructed by the ipc.
// This function is superfluous for a smartptr.
typedef void (*typDtor)(void*);

#endif  // #ifdef typtypedefs_h
