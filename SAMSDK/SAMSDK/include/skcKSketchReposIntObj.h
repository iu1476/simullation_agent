/* -*- mode: c++ -*- */
#ifndef skcKSketchReposIntObj_h
#define skcKSketchReposIntObj_h

//Begin Local Includes
#include <omuDictIntObjInst.h>
#include <omuSimpleShortcut.h>

class skcKSketchReposIntObj : public omuDictIntObjStrABC
{

public:
    skcKSketchReposIntObj(const omuShortcut& bsc, const QString& model);

    virtual ~skcKSketchReposIntObj();

    virtual omuPrimitive* Copy() const;

    //
    // virtual interface to support the python-like interface to
    // our mapping objects
    //
    // Get the length of the map
    virtual int Length() const;	

    // get a value based on the key
    // i.e dictionary['key']
    virtual omuPrimitive* Subscript(const QString& key) const;

    // assign to a key in the dictionary
    // i.e. dictionary['key']=5
    virtual int Assign(const QString& key, omuPrimitive* value);

    // remove a key
    // i.e. del dictionary['key']
    virtual int Remove(const QString& key);

    virtual cowListString Keys() const;
    //virtual omuPrimitive *Items() const ;
    virtual omuPrimitive* ChangeKey(const QString& oldKey, const QString& newKey);
    virtual bool HasKey(const QString& key) const;

    static const char* TypeName();

    // need to overwrite base class because sketch paradigm is to overwrite
    omuPrimitive* MyChangeKey(omuArguments& args);


private:
    QString modelName;
    // the name of the model that contains the
    // sketch repos referenced by this int obj.


};

#endif