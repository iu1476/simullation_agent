#ifndef utfEngineeringData_h
#define utfEngineeringData_h

// Begin local includes
#include <utfResEnum.h>

#include <cowList.h>
#include <cow2DArray.h>
#include <aioostream.h>

class ioaostream;

template <class T> class utfEngineeringData  
{
public:

    utfEngineeringData( resDataTypeEnm type,
                         const cowList<T>& data,
			 const bool engineeringTensor = false);

    utfEngineeringData( resDataTypeEnm type,
                         const T* data,
                         int numData,
			 const bool engineeringTensor = false); 

    utfEngineeringData( resDataTypeEnm type,
                         T* data,
                         int numData,
			 const bool engineeringTensor = false); // in place; do not adopt

    utfEngineeringData( resDataTypeEnm type,
                         int numData,
			 const bool engineeringTensor = false );

    utfEngineeringData( const utfEngineeringData<T>& copy );
    utfEngineeringData<T>& operator = ( const utfEngineeringData<T>& copy );
    ~utfEngineeringData();

    inline resDataTypeEnm type() const;
    cowList<T> data() const;
    inline T const * constGet() const;
    inline T constGet(int i) const;
    inline int size() const;

    virtual utfEngineeringData<T>* Copy() const; 

    void Print(aioostream&, int=0) const;

protected:
    // methods
    void clear();
    void set(const T* data, int numData);
    inline T* get();
    inline T& get(int i);

    // members
    resDataTypeEnm Type; // 8, 2
    T* Data;  // 16, 2
    int DataLen; // 24, 6
    bool m_copy; // 28
    bool engineeringTensor; // 29

private:
    void setDataPtr();
};


template <class T>
inline resDataTypeEnm
utfEngineeringData<T>::type() const
{
    return Type;
}

template <class T>
inline T 
utfEngineeringData<T>::constGet(int i) const
{
    return Data[i];
}

template <class T>
inline T const *
utfEngineeringData<T>::constGet() const
{
    return Data;
}

template <class T>
inline T& 
utfEngineeringData<T>::get(int i) 
{
    return Data[i];
}

template <class T>
inline T*
utfEngineeringData<T>::get()
{
    return Data;
}

template <class T>
inline int
utfEngineeringData<T>::size() const
{
    return DataLen;
}


#endif // utfEngineeringData_h
