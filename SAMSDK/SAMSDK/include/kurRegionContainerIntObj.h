/*   -*- mode: c++ -*-   */
#ifndef kurRegionContainerIntObj_h
#define kurRegionContainerIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kurRegionContainerIntObj.h
//
// Description:  Template for EO Container w/ Regions interface object
//

// Begin local includes

#include <omuDictIntObjInst.h>
#include <basShortcut.h>

// Forward declarations

// Class definition

template <class RegionContainer>
class kurRegionContainerIntObj: public omuDictIntObjStrABC
{
  public:

    kurRegionContainerIntObj(const basShortcut<RegionContainer>&);
    virtual ~kurRegionContainerIntObj();

    // Dictionary functions

    virtual int Length() const;
    virtual omuPrimitive* Subscript(const QString &key) const;
    virtual int Assign(const QString& key, omuPrimitive* value);
    virtual int Remove(const QString& key);
    virtual omuPrimitive* MultiRemove(omuArguments & args);

    virtual omuPrimList* Values() const; 
    virtual cowListString Keys() const;
    virtual omuPrimList* Items() const; 

    virtual omuPrimitive* ChangeKey(const QString&, const QString&);
    virtual bool HasKey(const QString&) const;

    virtual bool ProcessDeltaQuery() const;
    virtual omuPrimitive * SummaryRow(const QString& key ,int& ) const ;
    virtual omuPrimitive* Summary() const;

    virtual omuPrimitive* Copy() const;

    const basShortcut<RegionContainer>& Shortcut() const { return shortcut; }
    const omuShortcut &BaseShortcut() const { return shortcut; }
    
    // Return interface object given the name
    virtual omuPrimitive* GetIntObj(const QString&) const;

    virtual void ChangeKeyHook(basMdb& mdb,
			       const QString& from, const QString& to);
    virtual void RemoveHook(basMdb& mdb, const QString& key);
    
  private:

    // Data member
    basShortcut<RegionContainer> shortcut;
};

#define KUR_REGION_CONTAINER_INT_OBJ_DECL(CONTAINER,NAME)\
basSHORTCUT_DECL(CONTAINER, NAME ## Shortcut);\
typedef kurRegionContainerIntObj<CONTAINER> NAME;

#define KUR_REGION_CONTAINER_INT_OBJ_IMPL(CONTAINER,NAME)\
basSHORTCUT_IMPL(CONTAINER, NAME ## Shortcut);\
template class kurRegionContainerIntObj<CONTAINER>;

#endif

