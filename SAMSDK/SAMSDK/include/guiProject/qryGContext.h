/* -*- mode: c++ -*- */
#ifndef qryGContext_h
#define qryGContext_h

// Begin local includes
#include <cowListString.h>
#include <cowCOW.h>
#include <omuPrimPath.h>

class qryGProxy;
class qryGContext;
class pntPrettyPrint;
//
// Create a COW virtual for the context. Proxies will hold this.
//
COWCOW2_DECL(qryGContext, cowVirtual);

class qryGContext
{
public:
    qryGContext() {};

    qryGContext(const qryGContext&);
    qryGContext& operator=(const qryGContext&);

    virtual ~qryGContext();

    virtual cowListString Path() const;
    virtual omuPrimPath AsPath() const;

    virtual void SetParent(qryGProxy*);

    virtual qryGContext& AddToPath(const QString&);
    virtual qryGContext& AddToPath(const qryGContext&);

    qryGContext RootContext(uint numberOfElementsFromTopOfPath) const;
    qryGContext TerminalContext(uint numberOfElementsFromEndOfPath) const;

    virtual void Clear();

    virtual qryGContext* Copy() const;

    uint Length() const { return Path().Length(); }
    uint Size() const { return Length(); }

    bool Assert(int elem, const QString& str) const
    {
        return Path().ConstGet(elem) == str;
    }
    bool Assert(int elem) const
    {
        return Path().ConstGet(elem).size() > 0;
    }
    
    friend pntPrettyPrint& operator<<(pntPrettyPrint &,const qryGContext &);
    
protected:
    qryGContext(const cowListString& p) : path(p) {}

    cowListString path;

    cowListString PathOf(const qryGContext& ctx) const { return ctx.Path(); }

};

extern pntPrettyPrint& operator<<(pntPrettyPrint &pp,const qryGContext &);

#endif