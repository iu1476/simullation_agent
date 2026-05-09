/*   -*- mode: c++ -*-   */
#ifndef inpData_h
#define inpData_h
// Includes

// Forward declarations

class inpDataArray;
class inpElement;
template <class Value> class omiIntTable;
typedef omiIntTable<inpElement> inpMapInt2Element;

// Begin local includes

#include <inpTypes.h>
#include <cowListString.h>
#include <cowMapInt2ListInt.h>


// Class definition

class inpDataArrayImpl
{
    friend class inpDataArray;

public:

    inpDataArrayImpl();
    virtual ~inpDataArrayImpl();

    virtual int Rows() const = 0;
    virtual int Cols(int row) const = 0;

    virtual inpTypes::typeEnm Type(int i, int j) const = 0;
    virtual bool IsNone(int i, int j) const = 0;
    virtual bool HasValue(int i, int j) const = 0;

    virtual int AsInt(int, int) const = 0;
    virtual double AsDouble(int, int) const = 0;
    virtual QString AsString(int, int) const = 0;
    virtual QString AsStringVerbatim(int, int) const = 0;

    virtual inpDataArrayImpl& Set(int row, int col, int i) = 0;
    virtual inpDataArrayImpl& Set(int row, int col, double d) = 0;
    virtual inpDataArrayImpl& Set(int row, int col, const QString& s) = 0;

    virtual void Append(const char*) = 0;
    virtual void AppendRaw(const char*) = 0;

    virtual bool HasRowContinuation(int) const = 0;

private:

    virtual inpDataArrayImpl* Copy() const = 0;
    inpDataArrayImpl(const inpDataArrayImpl&);
    inpDataArrayImpl& operator=(const inpDataArrayImpl&);
};


class inpElementDataArrayImpl : public inpDataArrayImpl
{
public:

    inpElementDataArrayImpl();
    inpElementDataArrayImpl(const inpDataArray&);
    inpElementDataArrayImpl(const cowMapInt2ListInt&);
    inpElementDataArrayImpl(const cowListInt&, const inpMapInt2Element&);
    virtual ~inpElementDataArrayImpl();

    virtual int Rows() const;
    virtual int Cols(int row) const;

    virtual inpTypes::typeEnm Type(int i, int j) const;
    virtual bool IsNone(int i, int j) const;
    virtual bool HasValue(int i, int j) const;

    virtual int AsInt(int, int) const;
    virtual double AsDouble(int, int) const;
    virtual QString AsString(int, int) const;
    virtual QString AsStringVerbatim(int, int) const;

    virtual inpDataArrayImpl& Set(int row, int col, int i);
    virtual inpDataArrayImpl& Set(int row, int col, double d);
    virtual inpDataArrayImpl& Set(int row, int col, const QString& s);

    virtual void Append(const char*);
    virtual void AppendRaw(const char*);

    virtual bool HasRowContinuation(int) const;

private:

    virtual inpDataArrayImpl* Copy() const;
    inpElementDataArrayImpl(const inpElementDataArrayImpl&);
    inpElementDataArrayImpl& operator=(const inpElementDataArrayImpl&);
    void CopyElementData(const inpElementDataArrayImpl&);

    // Members

    int nrows;
    int* ncols;
    int** data;
};

class inpNodeDataArrayImpl : public inpDataArrayImpl
{
public:

    inpNodeDataArrayImpl();
    inpNodeDataArrayImpl(int numberNodes);
    inpNodeDataArrayImpl(const inpDataArray&);
    virtual ~inpNodeDataArrayImpl();

    virtual int Rows() const;
    virtual int Cols(int row) const;

    virtual inpTypes::typeEnm Type(int i, int j) const;
    virtual bool IsNone(int i, int j) const;
    virtual bool HasValue(int i, int j) const;

    virtual int AsInt(int, int) const;
    virtual double AsDouble(int, int) const;
    virtual QString AsString(int, int) const;
    virtual QString AsStringVerbatim(int, int) const;

    virtual inpDataArrayImpl& Set(int row, int col, int i);
    virtual inpDataArrayImpl& Set(int row, int col, double d);
    virtual inpDataArrayImpl& Set(int row, int col, const QString& s);

    virtual void Append(const char*);
    virtual void AppendRaw(const char*);
    virtual void Append(int id, double x, double y, double z);

    virtual bool HasRowContinuation(int) const;

private:

    virtual inpDataArrayImpl* Copy() const;
    inpNodeDataArrayImpl(const inpNodeDataArrayImpl&);
    inpNodeDataArrayImpl& operator=(const inpNodeDataArrayImpl&);
    void CopyNodeData(const inpNodeDataArrayImpl&);

    int nrows;
    int allocatedSize;
    int* ids;
    double** data;
};

class inpRawDataArrayImpl : public inpDataArrayImpl
{
    friend class inpElementDataArrayImpl;
    friend class inpNodeDataArrayImpl;

public:

    inpRawDataArrayImpl();
    virtual ~inpRawDataArrayImpl();

    virtual int Rows() const;
    virtual int Cols(int row) const;

    virtual inpTypes::typeEnm Type(int i, int j) const;
    virtual bool IsNone(int i, int j) const;
    virtual bool HasValue(int i, int j) const;

    virtual int AsInt(int, int) const;
    virtual double AsDouble(int, int) const;
    virtual QString AsString(int, int) const;
    virtual QString AsStringVerbatim(int, int) const;

    virtual inpDataArrayImpl& Set(int row, int col, int i);
    virtual inpDataArrayImpl& Set(int row, int col, double d);
    virtual inpDataArrayImpl& Set(int row, int col, const QString& s);

    virtual void Append(const char*);
    virtual void AppendRaw(const char*);

    virtual bool HasRowContinuation(int) const;

private:

    static inpTypes::typeEnm Type(const char*);
    virtual inpDataArrayImpl* Copy() const;
    inpRawDataArrayImpl(const inpRawDataArrayImpl&);
    inpRawDataArrayImpl& operator=(const inpRawDataArrayImpl&);
    void CopyRawData(const inpRawDataArrayImpl&);

    // Members

    int nrows; // 8, 2
    int allocatedSize;// 12, 3
    char** rawData; // 16, 2
    int* ncols; // 24, 3
};

class inpDataArray
{
    friend class inpElementDataArrayImpl;
    friend class inpNodeDataArrayImpl;

public:

    inpDataArray() : dataArray(new inpRawDataArrayImpl()) {}
    void Set(inpDataArrayImpl* adoptMe) { dataArray = adoptMe; }
    inpDataArrayImpl* Copy() const { return dataArray.GetRef().Copy(); }

    inline int Rows() const;
    inline int Cols(int row) const;

    inline inpTypes::typeEnm Type(int i, int j) const;
    inline bool IsNone(int i, int j) const;
    inline bool HasValue(int i, int j) const;

    inline int AsInt(int i, int j) const;
    inline double AsDouble(int, int) const;
    inline QString AsString(int, int) const;
    inline QString AsStringVerbatim(int, int) const;

    inline int AsInt(int i, int j, int) const;
    inline double AsDouble(int, int, double) const;
    QString AsString(int, int, const QString&) const;
    inline QString AsStringVerbatim(int, int, const QString&) const;

    inline inpDataArray& Set(int i, int j, int ival);
    inline inpDataArray& Set(int i, int j, double dval);
    inline inpDataArray& Set(int i, int j, const QString& sval);

    void RemoveNullRightColumn(int row);
    inline void Append(const char* buf);
    inline void AppendRaw(const char*);
    inline void Append(const cowListString& buf);

    bool HasRowContinuation(int) const;

private:

    cowCountedHld<inpDataArrayImpl> dataArray;
};

inline int
inpDataArray::Rows() const
{
    return dataArray.GetRef().Rows();
}

inline int
inpDataArray::Cols(int row) const
{
    return dataArray.GetRef().Cols(row);
}

inline inpTypes::typeEnm
inpDataArray::Type(int row, int col) const
{
    return dataArray.GetRef().Type(row, col);
}

inline bool
inpDataArray::IsNone(int row, int col) const
{
    return dataArray.GetRef().IsNone(row, col);
}

inline bool
inpDataArray::HasValue(int row, int col) const
{
    return dataArray.GetRef().HasValue(row, col);
}

inline int
inpDataArray::AsInt(int row, int col) const
{
    return dataArray.GetRef().AsInt(row, col);
}

inline int
inpDataArray::AsInt(int row, int col, int def) const
{
    if (row < Rows())
        if (col < Cols(row))
            return dataArray.GetRef().AsInt(row, col);
    return def;
}

inline double
inpDataArray::AsDouble(int row, int col) const
{
    return dataArray.GetRef().AsDouble(row, col);
}

inline double
inpDataArray::AsDouble(int row, int col, double def) const
{
    if (row < Rows())
        if (col < Cols(row))
            return dataArray.GetRef().AsDouble(row, col);
    return def;
}

inline QString
inpDataArray::AsString(int row, int col) const
{
    return dataArray.GetRef().AsString(row, col);
}

inline QString
inpDataArray::AsStringVerbatim(int row, int col) const
{
    return dataArray.GetRef().AsStringVerbatim(row, col);
}

inline QString
inpDataArray::AsStringVerbatim(int row, int col, const QString& def) const
{
    if (row < Rows())
        if (col < Cols(row))
            return dataArray.GetRef().AsStringVerbatim(row, col);
    return def;
}

inline inpDataArray&
inpDataArray::Set(int i, int j, int ival)
{
    dataArray.GetPtr()->Set(i, j, ival);
    return *this;
}

inline inpDataArray&
inpDataArray::Set(int i, int j, double dval)
{
    dataArray.GetPtr()->Set(i, j, dval);
    return *this;
}

inline inpDataArray&
inpDataArray::Set(int i, int j, const QString& sval)
{
    dataArray.GetPtr()->Set(i, j, sval);
    return *this;
}

inline void
inpDataArray::Append(const char* buf)
{
    dataArray.GetPtr()->Append(buf);
}

inline void
inpDataArray::AppendRaw(const char* buf)
{
    dataArray.GetPtr()->AppendRaw(buf);
}

inline void
inpDataArray::Append(const cowListString& buf)
{
    QString str;
    cowListStringIT iter(buf);
    for (iter.First(); !iter.IsDone(); iter.Next())
        str.append(iter.CurrentItem()).append(",");

    int l = str.size();
    if (l > 0)
        dataArray.GetPtr()->Append(str.mid(0, l - 1).toUtf8().constData());
    else
        dataArray.GetPtr()->Append(str.toUtf8().constData());
}

inline bool
inpDataArray::HasRowContinuation(int row) const
{
    return dataArray.GetPtr()->HasRowContinuation(row);
}
#endif /* inpData_h */