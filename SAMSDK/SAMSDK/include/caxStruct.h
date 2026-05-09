/* -*- mode: c++ -*- */
#ifndef caxStruct_h
#define caxStruct_h

// Begin local includes
// End local includes

#include <memory>

void caxDeleter(void* p);

class caxENTITY
{
private:
    std::shared_ptr<char> myImpl;
public:
    caxENTITY();
    /// Constructor by the impl pointer (used for internal needs)
    explicit caxENTITY(void* theImpl)
    {
        myImpl = std::shared_ptr<char>(reinterpret_cast<char*>(theImpl), caxDeleter);
    }
    virtual ~caxENTITY();

    virtual bool operator==(const caxENTITY& ent);

public:
    /// Returns the pointer to the impl
    inline void* implPtr()
    {
        return reinterpret_cast<void*>(myImpl.get());
    }
    /// Returns the pointer to the impl
    inline const void* implPtr() const
    {
        return reinterpret_cast<void*>(myImpl.get());
    }
    /// Updates the impl (deletes the old one)
    inline void setImpl(void* theImpl)
    {
        myImpl = std::shared_ptr<char>(reinterpret_cast<char*>(theImpl), caxDeleter);
    }

    bool empty() const;
};

class caxBODY : public caxENTITY
{
public:
    caxBODY();
    caxBODY(const caxENTITY&);
    virtual ~caxBODY();

public:
    virtual caxBODY& operator=(const caxENTITY&);
};

class caxCELL : public caxENTITY
{
public:
    caxCELL();
    virtual ~caxCELL();
};

class caxCOEDGE : public caxENTITY
{
public:
    caxCOEDGE();
    virtual ~caxCOEDGE();
};

class caxEDGE : public caxENTITY
{
public:
    caxEDGE();
    virtual ~caxEDGE();
};

class caxFACE : public caxENTITY
{
public:
    caxFACE();
    virtual ~caxFACE();
};

class caxVERTEX : public caxENTITY
{
public:
    caxVERTEX();
    virtual ~caxVERTEX();
};

class caxBackPointer : public caxENTITY
{
public:
    caxBackPointer();
    virtual ~caxBackPointer();
};

struct caxENTITY_LIST
{
    caxENTITY* _ents;
    int num_ents;

    caxENTITY_LIST()
        :   _ents(nullptr),
            num_ents(0)
    {
        // do nothing
    }
};

extern "C"
{

    struct caxPoint
    {
        double coordpts[3];

    };

    struct caxVector
    {
        double vector[3];

    };

    struct caxBBox
    {
        double crd[6];
    };

    struct caxIntArray
    {
        int num_values;
        int* values;
    };

    struct caxDoubleArray
    {
        int	num_values;
        double* values;
    };

    struct caxVoidArray
    {
        int	num_values;
        void** values;
    };

    struct caxPointArray
    {
        int num_points;
        double* points;
    };


    struct caxPartTheory
    {
        int parttheory[7];
    };

    struct caxPartTheoryArray
    {
        int num_values;
        int* values[7];
    };

    struct caxTransform
    {
        double a[4][4];
    };

    struct caxPersId
    {
        int pers_id;
        int feature_id;
        int body_id;
    };

    static const caxPersId zero_pid = { 0,0,0 };

    /// to store the GC

    /// Clear caxEntity_List
    void caxClearEntityList(caxENTITY_LIST*);

    /// Clear caxPointArray
    void caxClearPointArray(caxPointArray*);

    /// Clear caxIntArray
    void caxClearIntArray(caxIntArray*);

    /// Clear caxVoidArray
    void caxClearVoidArray(caxVoidArray*);

    /// Clear  caxDoubleArray
    void caxClearDoubleArray(caxDoubleArray* list);
}

#endif //caxStruct_h
