/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: sesCPostIdMap.h
// 
// Description:

#ifndef sesCPostIdMap_h
#define sesCPostIdMap_h

//
// Begin Local Includes
//
#include <omiSingleton.h>
#include <cowMap.h>
#include <QString>

//
// Class definition
//
class sesCPostNameInfo
{
public:

    enum PostType
    {
        VIEW, TEXT, ARROW, NONE
    };

    // ctor/dtor
    sesCPostNameInfo(const QString& _name, PostType _type)
        :name(_name), type(_type) { }

    ~sesCPostNameInfo() { }

    QString Name() const { return name; }
    PostType Type() const { return type; }

private:
    QString name;
    PostType   type;
};

class sesCPostNameInfo;

// list typedefs
COWMAP_ITER_DECL(int, sesCPostNameInfo, Id2NameInfoMap)

//
// Class definition
//
class sesCPostIdMap : public omiSingleton<sesCPostIdMap>
{
    friend class omiSingleton<sesCPostIdMap>;

    typedef sesCPostNameInfo::PostType PostType;
public:

    //  returns -1 if nae/type not in map
    int GetPostId(
        const QString&,	// posting name
        PostType      // posting type - view, text, arrow
    ) const;


    // returns an empty string if id not in map
    QString GetPostName(
        int id
    ) const;

    void AddPostId(
        int _id, const QString& _name, PostType _type);

    void RemovePostId(
        int _id);

    QString RepositoryName(PostType);

    QString separator;
    // 
    // There is a static mapping table defined by this class, it must
    // be initialize and finalized through the facility initialize and
    // finalize function. 
    // 
    static void Finalize();

private:
    sesCPostIdMap();
    Id2NameInfoMap  map;

};

#endif  // #ifdef sesCPostIdMap_h 