#ifndef resHistoryBase_h
#define resHistoryBase_h

// Begin local includes
#include <resHistory.h>
#include <cls2dArrayPrim.h>
#include <ddrDdb.h>

#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

template <class T>
class resHistoryBase : public resHistory
{
public:
    resHistoryBase(const resHistoryClockShortcut& clock,
        resOutputPositionEnm type,
        const resVariableDescriptionCOW desc);

    resHistoryBase();

    virtual ~resHistoryBase();

    void AppendData(T entry, ddrDdbContainer& ddbCont);
    void AppendDataSeq(T entry, ddrDdbContainer& ddbCont);

    void AppendData(const T* data, int size);

    int GetNumValues() const;
    int GetWidth() const { return width; }
    int GetCount() const { return data.Size() / width; }

    T& Value(int row, int  column = 0);

    T ConstValue(int row, int column = 0) const;

    cls2dArrayPrim<T>& GetDataArray();
    const cls2dArrayPrim<T>& ConstGetDataArray() const;

    void SetDataArray(cls2dArrayPrim<T> data);
    void SetPair(resPairEnm p);
    void SetWidth(int w);

    virtual resHistory* Copy() const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Database interface
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    resHistoryBase(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);

    enum
    {
        e_data,
        e_width
    };

protected:
    cls2dArrayPrim<T> data;
    int width;
private:
    clsUid m_ClsUid;
};

#define RESHISTORYBASE_DECL(TYPE,NAME)\
typedef resHistoryBase<TYPE> NAME;

#endif