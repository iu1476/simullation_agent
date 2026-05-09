#ifndef resNonActiveClassList_h
#define resNonActiveClassList_h

// Begin local includes

#include <clsxo1DArrayList.h>

#include <odiKElementClassShortcut.h>

// End local includes

CLSxo1DARRAYLIST_DECL(odiKElementClassShortcut, resNonActiveClassList);

#define RES_ATTR_NonActiveClassList(MEMBER) CLS_ATTR_xo1DArrayList(MEMBER)
#define RES_ATTR_NonActiveClassList_I(MEMBER) CLS_ATTR_xo1DArrayList_I(MEMBER)

#endif