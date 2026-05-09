/* -*- mode: c++ -*- */
#ifndef kefKInertiaContainerIntObj_h
#define kefKInertiaContainerIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kefKInertiaContainerIntObj.h
//
// Description: Inertia container interface object class.
//

// Includes

// Begin Local Includes

#include <kutEOContainerIntObj.h>
#include <kefCInertiaContainer.h>
#include <kefKInertiaShortcut.h>
#include <ftrPrimaryObjShortcut.h>

// Forward declarations 

// Class definition

KUTEO_CONTAINER_INT_OBJ_DECL(kefCInertiaContainer, kefKInertiaContainerIntObjImpl)

class kefKInertiaContainerIntObj: public kefKInertiaContainerIntObjImpl
{

public:

     kefKInertiaContainerIntObj(const kefKInertiaContainerInEnggFtrShortcut& sc, 
                                           const ftrPrimaryObjShortcut& poS);
    virtual ~kefKInertiaContainerIntObj(){}

    virtual omuPrimitive* Copy() const;
    int Remove(const QString&);
    virtual omuPrimitive* GetIntObj(const QString&) const;

	//add
	/*
	virtual int Length() const;
	virtual omuPrimList* Values() const;
	virtual cowListString Keys() const;
	virtual omuPrimList* Items() const;

	virtual bool HasKey(const QString&) const;
	virtual omuPrimitive* ChangeKey(const QString&, const QString&);
	*/

private:
    ftrPrimaryObjShortcut poShortcut;

};

#endif  // #ifdef kefKInertiaContainerIntObj_h
