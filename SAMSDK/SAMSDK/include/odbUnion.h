#ifndef odbUnion_h
#define odbUnion_h

// Begin local includes

#include <QString>

enum odbUnionType {
    odbUNION_INT,
    odbUNION_FLOAT,
    odbUNION_DOUBLE,
    odbUNION_BOOL,
    odbUNION_STRING
};

class odbUnion  
{
public:
    odbUnion( int val );
    odbUnion( float val );
    odbUnion( double val );
    odbUnion( bool val );
    odbUnion( const QString& val );
    odbUnion( const char* val );
    odbUnion( const odbUnion& copy );
    odbUnion& operator = ( const odbUnion& val );
    odbUnionType type() const { return unionType; }
    int getInt() const;
    float getFloat() const;
    double getDouble() const;
    bool getBool() const;
    const QString& getString() const;
    ~odbUnion();

private:
    int ival;  
    float fval; 
    double dval;
    bool bval;
    QString sval;
    odbUnionType unionType;
};

#endif
