// -*- Mode: C++ -*-
#ifndef clsStorageTypeId_h
#define clsStorageTypeId_h

// Begin local includes

// This class is used to represent a family of IDs. The idea is
// that various implementations of the cls API may use this
// ID to optimize certain operations. For example, a copy of an
// object between two databases of the same kind may be accomplished
// faster than a similar copy between different kinds of database.
class clsStorageTypeId
{
protected:
    clsStorageTypeId(int val) : m_value(val) {}

    friend bool operator == (const clsStorageTypeId& a, const clsStorageTypeId& b) {
        return a.m_value == b.m_value;
    }
    friend bool operator != (const clsStorageTypeId& a, const clsStorageTypeId& b) {
        return a.m_value != b.m_value;
    }

    static int AllocateId();

private:
    int m_value;
    static int s_available;
};

// This template generates process-unique IDs. Instantiations of this
// template for the same class will compare equal. For example:
//
// clsStorageType<int>() == clsStorageType<int>()     -> true
// clsStorageType<char>() == clsStorageType<int>()    -> false
//
template <class T>
class clsStorageType : public clsStorageTypeId
{
public:
    clsStorageType() : clsStorageTypeId(Id()) {}
private:
    static int Id();
    static int s_id;
};


template <class T>
int clsStorageType<T>::s_id = 0;


#define CLS_STORAGE_TYPE_DECL(fac)                              \
    class fac ## StorageTypeTag {};                            \
    class fac ## StorageTypeId :                               \
        public clsStorageType<fac ## StorageTypeTag> {}

#define CLS_STORAGE_TYPE_IMPL(fac)                              \
    template class clsStorageType<fac ## StorageTypeTag>;


#endif