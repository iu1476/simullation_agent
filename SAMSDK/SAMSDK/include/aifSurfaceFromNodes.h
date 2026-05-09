/* -*- mode: c++ -*- */
#ifndef aifSurfaceFromNodes_h
#define aifSurfaceFromNodes_h
///////////////////////////////////////////////////////////////////////////////
//
//  File name: aifSurfaceFromNodes.h
//
//  Description:  Converter class for *Surface, type=Nodes
//

// Includes

// Forward declarations

class akwModelInfo;

// Begin local includes

#include <aifNset.h>

// Class definition

class aifSurfaceFromNodes: public aifNset
{
  public:

    aifSurfaceFromNodes(const akwModelInfo& modelInfo,
                         const QString& surfName,
                         const QString& nsetName);
    aifSurfaceFromNodes( const akwModelInfo &mi, const QString &surfName,
                          const cowMapInt2ListInt& nodes, bool isAssy );

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;
    virtual bool IsEmpty() const;
    virtual void WriteList(QTextStream& output,
                   const QString& kwd) const;
    virtual void WriteSurfaceNset(QTextStream& output) const;
};

#endif



