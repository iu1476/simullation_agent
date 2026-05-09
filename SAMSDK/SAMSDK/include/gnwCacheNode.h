/* -*- mode: c++ -*- */
#ifndef gnwCacheNode_h
#define gnwCacheNode_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//
#include <string.h>

// Begin local includes 
#include <gnwNode.h>
#include <gnwPinSet.h>

#include <g3dPoint.h>
#include <g3dColor.h>
#include <g3dVector.h>
#include <g3dTensor.h>

//
// Forward decalarations
//

class aioostream;

#include <aioFILEfwd.h>

//
// Class definition
//


class gnwCacheNode : public gnwNode
{
public:

    gnwCacheNode();
    ~gnwCacheNode();

    //////////////////////
    // output contents to a node. clear contents
    const gnwCacheNode& Output(gnwNode*) const;
    gnwCacheNode& Clear();

    //////////////////////
    // download to disk, upload from disk, file name
    gnwCacheNode& DownLoad();
    gnwCacheNode& UpLoad();
    bool InMemory() const;
    gnwCacheNode& SetPathName(const char*);
    const char* GetPathName() const;

    //////////////////////
    // compress disk file, uncompress disk file
    gnwCacheNode& Compress();
    gnwCacheNode& Uncompress();
    bool IsCompressed() const;

    void Enable(const gnwPinSet&);
    void Flush();
    void Sync();

    void Begin(gnwGRPrimitiveEnum);
    void Vertex(const g3dPoint&);
    void End();

    void Ordinal(gnwPin, int);
    void Cardinal(gnwPin, uint);
    void Bool(gnwPin, bool);
    void Color(gnwPin, const g3dColor&);
    void Normal(gnwPin, const g3dVector&);
    void Scalar(gnwPin, float);
    void Vector(gnwPin, const g3dVector&);
    void Tensor(gnwPin, const g3dTensor&);

protected:

private:

    gnwCacheNode(const gnwCacheNode&);
    gnwCacheNode& operator=(const gnwCacheNode&);
    int operator==(const gnwCacheNode&) const;
    int operator!=(const gnwCacheNode&) const;

public:
    class Page
    {
    public:
        Page();
        ~Page();

        void Output(gnwNode*) const;
        void Write(FILE*);
        void Read(FILE*);
        void Reset();
        int GetSize() const;

        Page*& Next();
        const Page* GetNext() const;

        bool CanBeginFit() const;
        bool CanVertexFit() const;
        bool CanEndFit() const;
        bool CanEnableFit() const;
        bool CanFlushFit() const;
        bool CanSyncFit() const;
        bool CanOrdinalFit() const;
        bool CanCardinalFit() const;
        bool CanBoolFit() const;
        bool CanColorFit() const;
        bool CanNormalFit() const;
        bool CanScalarFit() const;
        bool CanVectorFit() const;
        bool CanTensorFit() const;

        void WriteBegin(gnwGRPrimitiveEnum);
        void WriteVertex(const g3dPoint&);
        void WriteEnd();
        void WriteEnable(const gnwPinSet&);
        void WriteFlush();
        void WriteSync();
        void WriteOrdinal(gnwPin, int);
        void WriteCardinal(gnwPin, uint);
        void WriteBool(gnwPin, bool);
        void WriteColor(gnwPin, const g3dColor&);
        void WriteNormal(gnwPin, const g3dVector&);
        void WriteScalar(gnwPin, float);
        void WriteVector(gnwPin, const g3dVector&);
        void WriteTensor(gnwPin, const g3dTensor&);

    private:

        enum Type {
            BeginType = 0,
            VertexType,
            EndType,
            EnableType,
            FlushType,
            SyncType,
            OrdinalType,
            CardinalType,
            BoolType,
            ColorType,
            NormalType,
            ScalarType,
            VectorType,
            TensorType
        };

        enum { pageSz = 4096, pageSpace = pageSz - sizeof(int) };
        char   page[pageSz];
        int  sz;
        Page* next;
    };
private:

    void DeletePages();
    void AppendCurPage();
    void AppendPage(Page*);

    Page* head;
    Page* tail;
    Page* curPage;

    FILE* fd;
    int  numPages;
    char* pname;

    bool inMemory;
    bool compressed;
};


//
// SECTION: inlines
//

inline void gnwCacheNode::Page::Reset() { sz = 0; }
inline int gnwCacheNode::Page::GetSize() const { return sz; }
inline gnwCacheNode::Page*& gnwCacheNode::Page::Next() { return next; }
inline const gnwCacheNode::Page* gnwCacheNode::Page::GetNext() const
{
    return next;
}


// DNOTE: WARNING: Pay careful attention to all casting and assumptions
//                 made in the following methods

inline bool gnwCacheNode::Page::CanBeginFit() const
{
    return ((pageSpace - sz) >= (sizeof(char) + sizeof(gnwGRPrimitiveEnum)));
}

inline bool gnwCacheNode::Page::CanVertexFit() const
{
    return ((pageSpace - sz) >= (sizeof(char) + sizeof(g3dPoint)));
}

inline bool gnwCacheNode::Page::CanEndFit() const
{
    return ((pageSpace - sz) >= (sizeof(char)));
}

inline bool gnwCacheNode::Page::CanEnableFit() const
{
    return ((pageSpace - sz) >= (sizeof(gnwPinSet)));
}

inline bool gnwCacheNode::Page::CanFlushFit() const
{
    return ((pageSpace - sz) >= (sizeof(char)));
}

inline bool gnwCacheNode::Page::CanSyncFit() const
{
    return ((pageSpace - sz) >= (sizeof(char)));
}

inline bool gnwCacheNode::Page::CanOrdinalFit() const
{
    return ((pageSpace - sz) >= (sizeof(char) + sizeof(char) + sizeof(int)));
}

inline bool gnwCacheNode::Page::CanCardinalFit() const
{
    return ((pageSpace - sz) >= (sizeof(char) + sizeof(char) + sizeof(uint)));
}

inline bool gnwCacheNode::Page::CanBoolFit() const
{
    return ((pageSpace - sz) >= (sizeof(char) + sizeof(char) + sizeof(bool)));
}

inline bool gnwCacheNode::Page::CanColorFit() const
{
    return ((pageSpace - sz) >= (sizeof(char) + sizeof(char) + sizeof(g3dColor)));
}

inline bool gnwCacheNode::Page::CanNormalFit() const
{
    return ((pageSpace - sz) >= (sizeof(char) + sizeof(char) + sizeof(g3dVector)));
}

inline bool gnwCacheNode::Page::CanScalarFit() const
{
    return ((pageSpace - sz) >= (sizeof(char) + sizeof(char) + sizeof(float)));
}

inline bool gnwCacheNode::Page::CanVectorFit() const
{
    return ((pageSpace - sz) >= (sizeof(char) + sizeof(char) + sizeof(g3dVector)));
}

inline bool gnwCacheNode::Page::CanTensorFit() const
{
    return ((pageSpace - sz) >= (sizeof(char) + sizeof(char) + sizeof(g3dTensor)));
}




inline void gnwCacheNode::Page::WriteBegin(
    gnwGRPrimitiveEnum prim
)
{
    *((char*)(page + sz)) = (char)BeginType;
    sz += sizeof(char);
    memcpy(page + sz, &prim, sizeof(gnwGRPrimitiveEnum));
    sz += sizeof(gnwGRPrimitiveEnum);
}

inline void gnwCacheNode::Page::WriteVertex(
    const g3dPoint& v
)
{
    *((char*)(page + sz)) = (char)VertexType;
    sz += sizeof(char);
    memcpy(page + sz, &v, sizeof(g3dPoint));
    sz += sizeof(g3dPoint);
}

inline void gnwCacheNode::Page::WriteEnd()
{
    *((char*)(page + sz)) = (char)EndType;
    sz += sizeof(char);
}

inline void gnwCacheNode::Page::WriteEnable(
    const gnwPinSet& pset
)
{
    *((char*)(page + sz)) = (char)EnableType;
    sz += sizeof(char);
    memcpy(page + sz, &pset, sizeof(gnwPinSet));
    sz += sizeof(gnwPinSet);
}

inline void gnwCacheNode::Page::WriteFlush()
{
    *((char*)(page + sz)) = (char)FlushType;
    sz += sizeof(char);
}

inline void gnwCacheNode::Page::WriteSync()
{
    *((char*)(page + sz)) = (char)SyncType;
    sz += sizeof(char);
}

inline void gnwCacheNode::Page::WriteOrdinal(
    gnwPin pin,
    int o
)
{
    *((char*)(page + sz)) = (char)OrdinalType;
    sz += sizeof(char);
    *((char*)(page + sz)) = (char)pin;
    sz += sizeof(char);
    memcpy(page + sz, &o, sizeof(int));
    sz += sizeof(int);
}

inline void gnwCacheNode::Page::WriteCardinal(
    gnwPin pin,
    uint c
)
{
    *((char*)(page + sz)) = (char)CardinalType;
    sz += sizeof(char);
    *((char*)(page + sz)) = (char)pin;
    sz += sizeof(char);
    memcpy(page + sz, &c, sizeof(uint));
    sz += sizeof(uint);
}

inline void gnwCacheNode::Page::WriteBool(
    gnwPin pin,
    bool b
)
{
    *((char*)(page + sz)) = (char)BoolType;
    sz += sizeof(char);
    *((char*)(page + sz)) = (char)pin;
    sz += sizeof(char);
    memcpy(page + sz, &b, sizeof(bool));
    sz += sizeof(bool);
}

inline void gnwCacheNode::Page::WriteColor(
    gnwPin pin,
    const g3dColor& c
)
{
    *((char*)(page + sz)) = (char)ColorType;
    sz += sizeof(char);
    *((char*)(page + sz)) = (char)pin;
    sz += sizeof(char);
    memcpy(page + sz, &c, sizeof(g3dColor));
    sz += sizeof(g3dColor);
}

inline void gnwCacheNode::Page::WriteNormal(
    gnwPin pin,
    const g3dVector& n
)
{
    *((char*)(page + sz)) = (char)NormalType;
    sz += sizeof(char);
    *((char*)(page + sz)) = (char)pin;
    sz += sizeof(char);
    memcpy(page + sz, &n, sizeof(g3dVector));
    sz += sizeof(g3dVector);
}

inline void gnwCacheNode::Page::WriteScalar(
    gnwPin pin,
    float s
)
{
    *((char*)(page + sz)) = (char)ScalarType;
    sz += sizeof(char);
    *((char*)(page + sz)) = (char)pin;
    sz += sizeof(char);
    memcpy(page + sz, &s, sizeof(float));
    sz += sizeof(float);
}

inline void gnwCacheNode::Page::WriteVector(
    gnwPin pin,
    const g3dVector& v
)
{
    *((char*)(page + sz)) = (char)VectorType;
    sz += sizeof(char);
    *((char*)(page + sz)) = (char)pin;
    sz += sizeof(char);
    memcpy(page + sz, &v, sizeof(g3dVector));
    sz += sizeof(g3dVector);
}

inline void gnwCacheNode::Page::WriteTensor(
    gnwPin pin,
    const g3dTensor& t
)
{
    *((char*)(page + sz)) = (char)TensorType;
    sz += sizeof(char);
    *((char*)(page + sz)) = (char)pin;
    sz += sizeof(char);
    memcpy(page + sz, &t, sizeof(g3dTensor));
    sz += sizeof(g3dTensor);
}

inline bool gnwCacheNode::InMemory() const { return inMemory; }
inline bool gnwCacheNode::IsCompressed() const { return compressed; }

#endif  // #ifdef gnwCacheNode_h