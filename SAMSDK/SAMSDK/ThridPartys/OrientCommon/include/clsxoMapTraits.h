// -*- Mode: C++ -*-
#ifndef clsxoMapTraits_h
#define clsxoMapTraits_h
// Begin local includes
#include <clsReadVisitor.h>
#include <clsReadMapString2Obj.h>
#include <clsReadMapInt2Obj.h>

#include <clsWriteVisitor.h>
#include <clsWriteMapString2Obj.h>
#include <clsWriteRequestMapString2Obj.h>
#include <clsWriteMapInt2Obj.h>
#include <clsWriteRequestMapInt2Obj.h>
#include <clsCollectionType.h>

template <class KEY>
class clsxoMapTraits;

template <>
class clsxoMapTraits<int>
{
public:
    typedef clsReadMapInt2Obj Reader;
    typedef clsWriteMapInt2Obj Writer;
    typedef clsWriteRequestMapInt2Obj WriteRequest;

    static Reader *MakeReader( const clsReadVisitor &rv ) {
        return rv.MakeReadMapInt2Obj(); }
    static Writer *MakeWriter( const clsWriteVisitor &rv ) {
        return rv.MakeWriteMapInt2Obj(); }
    static clsCollectionType GetCollectionType() {
        return cls_ColMapInt2ObjT; }
};

template <>
class clsxoMapTraits<unsigned int>
{
public:
    typedef clsReadMapInt2Obj Reader;
    typedef clsWriteMapInt2Obj Writer;
    typedef clsWriteRequestMapInt2Obj WriteRequest;

    static Reader *MakeReader( const clsReadVisitor &rv ) {
        return rv.MakeReadMapInt2Obj(); }
    static Writer *MakeWriter( const clsWriteVisitor &rv ) {
        return rv.MakeWriteMapInt2Obj(); }
    static clsCollectionType GetCollectionType() {
        return cls_ColMapInt2ObjT; }
};

template <>
class clsxoMapTraits<QString>
{
public:
    typedef clsReadMapString2Obj Reader;
    typedef clsWriteMapString2Obj Writer;
    typedef clsWriteRequestMapString2Obj WriteRequest;

    static Reader *MakeReader( const clsReadVisitor &rv ) {
        return rv.MakeReadMapString2Obj(); }
    static Writer *MakeWriter( const clsWriteVisitor &rv ) {
        return rv.MakeWriteMapString2Obj(); }
    static clsCollectionType GetCollectionType() {
	return cls_ColMapString2ObjT; }
};


#endif
