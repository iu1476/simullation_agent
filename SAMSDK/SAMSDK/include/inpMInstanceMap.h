/*   -*- mode: c++ -*-   */
#ifndef inpMInstanceMap_h
#define inpMInstanceMap_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: inpMInstanceMap.h
//

// Includes

// Forward declarations

// Begin local includes
#include <cowMap.h>
#include <cowListString.h>
#include <inpMIdMap.h>

// Class definition

template <class T>
class inpMInstanceMap;

template <class T>
class inpMInstanceMap
{
public:

    inpMInstanceMap();
    virtual ~inpMInstanceMap();
    inpMInstanceMap(const inpMInstanceMap<T>&);
    inpMInstanceMap<T>& operator=(const inpMInstanceMap<T>&);

    T& Get();
    T& Get(const QString& instanceName);
    inpMInstanceMap<T>& GetMap(const QString& instanceName);

    const T& ConstGet() const;
    const T& ConstGet(const QString& instanceName) const;
    const inpMInstanceMap<T>& ConstGetMap(const QString& instanceName)const;

    void Insert(const QString& instName, const T&);
    bool IsMember(const QString& instanceName) const;
    cowListString Instances() const;

    // Unimplemented methods for specialization

    inpMIdMap Renumber(int start = 1, bool noRenumbering = false);
    void Update(const inpMIdMap&);

    void RemoveQuotes();

private:

    cowCOW<T, cowDirect<T> > item;
    cowMap<QString, inpMInstanceMap<T> >* map;
};

#define INPM_INSTANCE_MAP_DECL(Item, Map)\
typedef inpMInstanceMap<Item> Map;\
COWCOW_DECL(Item);\
COWMAP_SORTED_ITER_DECL(QString, Map, Map ## Base);

#define INPM_INSTANCE_MAP_IMPL(Item, Map)\
template class inpMInstanceMap<Item>;\
COWCOW_IMPL(Item);\
COWMAP_SORTED_ITER_IMPL(QString, Map, Map ## Base);\

#endif