/* -*- mode: c++ -*- */
#ifndef kurPropagatingContainerIntObj_h
#define kurPropagatingContainerIntObj_h

// Includes

// Begin Local Includes

#include <basShortcut.h>
#include <omuDictIntObjInst.h>

// Forward declarations 

// Class definition

template <class PropagatingContainer>
class kurPropagatingContainerIntObj : public omuDictIntObjStrABC
{
public:

    kurPropagatingContainerIntObj(const basShortcut<PropagatingContainer>&);
    kurPropagatingContainerIntObj(
        const basShortcut<PropagatingContainer>&, const QString& stepName);

    virtual ~kurPropagatingContainerIntObj();
    virtual omuPrimitive* Copy() const;

    // Dictionary functions

    virtual int Length() const;
    virtual omuPrimitive* Subscript(const QString& key) const;
    virtual int Assign(const QString& key, omuPrimitive* value);
    virtual int Remove(const QString& key);
    virtual omuPrimitive* MultiRemove(omuArguments& args);

    virtual omuPrimList* Values() const;
    virtual cowListString Keys() const;
    virtual omuPrimList* Items() const;
    virtual omuPrimitive* ChangeKey(
        const QString& oldKey, const QString& newKey);
    virtual bool HasKey(const QString& key) const;

    virtual bool ProcessDeltaQuery() const;
    virtual omuPrimitive* SummaryRow(const QString& key, int&) const;
    virtual omuPrimitive* Summary() const;


    // Helper functions

    omuPrimitive* GetIntObj(const QString&) const;

    const basShortcut<PropagatingContainer>& Shortcut() const { return shortcut; }
    const omuShortcut& BaseShortcut() const { return bsc; }

    virtual void RemoveHook(basMdb& mdb, const QString& key);

private:

    // Data member

    QString stepName;
    basShortcut<PropagatingContainer> shortcut;
    omuShortcut bsc; // set in constructor
};

#define KURPROPAGATING_CONTAINER_INT_OBJ_DECL(CONTAINER,NAME)\
basSHORTCUT_DECL(CONTAINER, NAME ## Shortcut);\
typedef kurPropagatingContainerIntObj<CONTAINER> NAME;

#define KURPROPAGATING_CONTAINER_INT_OBJ_IMPL(CONTAINER,NAME)\
basSHORTCUT_IMPL(CONTAINER, NAME ## Shortcut);\
template class kurPropagatingContainerIntObj<CONTAINER>;

#endif