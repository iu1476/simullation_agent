#ifndef resScalarEnv_h
#define resScalarEnv_h

// Begin local includes
#include <QString>
#include <resTypes.h>
// End local includes

// Forward declarations
template <class P>
class resScalar;

template <class P>
class resScalarEnvCmp
{
public:
    resScalarEnvCmp( bool computeMax=true );

    inline bool compare( P a1, P a2 ) const
                      { if (m_max) return isLargerThan(a1, a2);
                        else return isLessThan(a1, a2); }

    bool computeMax()  const {return m_max;}
    QString requestName()  const;

private:
    bool  m_max;

    inline bool isLargerThan( P a1, P a2 ) const { return ( a1 > a2 ); }
    inline bool isLessThan( P a1, P a2 ) const { return ( a1 < a2 ); }
};

template <class P>
class resScalarEnv: public resScalarEnvCmp<P>
{
public:

    resScalarEnv();

    resScalarEnv( bool computeMax,
                   const resScalar<P>& firstField );

    resScalarEnv( const resScalarEnv<P>& ); // only empty scalarEnv
    resScalarEnv<P>& operator=( const resScalarEnv<P>& ); // only empty 
    ~resScalarEnv( );

    void addData( const resScalar<P>& newData,
                  int fieldIndex);

    resScalar<P>* PopValues();     // adopt; new owner must free
    resScalar<P>* PopLocations();  // adopt; new owner must free

private:
    resScalar<P>* m_val;
    resScalar<P>* m_loc;

};

#endif
