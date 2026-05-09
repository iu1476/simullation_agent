/****************************************************************************
**
** Qtitan Library by Developer Machines (FastInfoset component for Qt.C++)
** 
** Copyright (c) 2009-2022 Developer Machines (http://www.devmachines.com)
**           ALL RIGHTS RESERVED
** 
**  The entire contents of this file is protected by copyright law and
**  international treaties. Unauthorized reproduction, reverse-engineering
**  and distribution of all or any portion of the code contained in this
**  file is strictly prohibited and may result in severe civil and 
**  criminal penalties and will be prosecuted to the maximum extent 
**  possible under the law.
**
**  RESTRICTIONS
**
**  THE SOURCE CODE CONTAINED WITHIN THIS FILE AND ALL RELATED
**  FILES OR ANY PORTION OF ITS CONTENTS SHALL AT NO TIME BE
**  COPIED, TRANSFERRED, SOLD, DISTRIBUTED, OR OTHERWISE MADE
**  AVAILABLE TO OTHER INDIVIDUALS WITHOUT WRITTEN CONSENT
**  AND PERMISSION FROM DEVELOPER MACHINES
**
**  CONSULT THE END USER LICENSE AGREEMENT FOR INFORMATION ON
**  ADDITIONAL RESTRICTIONS.
**
****************************************************************************/

#ifndef QTN_FASTINFOSET_ALG_H
#define QTN_FASTINFOSET_ALG_H

#include "QtnFastInfosetUtils.h"

QTITAN_BEGIN_NAMESPACE

class EncodingAlgorithm
{ 
public:
    virtual FastInfosetAlgorithmBuffer* decodeFromInputStream(QIODevice* io) = 0;
    virtual void encodeToOutputStream(const FastInfosetAlgorithmBuffer* buffer, QIODevice* io) = 0;
    virtual FastInfosetAlgorithmBuffer* convertFromValue(const QVariant& value) = 0;
    virtual void convertToValue(const FastInfosetAlgorithmBuffer* buffer, QVariant& value) = 0;
    virtual FastInfosetAlgorithmBuffer* decodeFromBytes(const quint8* b, int start, int length) = 0;
    virtual void encodeToBytes(const FastInfosetAlgorithmBuffer* buffer, int astart, int alength, 
        quint8* b, int start) = 0;
};

typedef QHash<QString, EncodingAlgorithm *> EncodingAlgorithmMap;

class BuiltInEncodingAlgorithm: public EncodingAlgorithm
{
public:
    virtual int getPrimtiveLengthFromOctetLength(int octetLength) = 0;
    virtual int getOctetLengthFromPrimitiveLength(int primitiveLength) = 0;
public:        
    QString removeWhitespace(const QString& ch, int start, int length);
};

class BuiltInEncodingAlgorithmFactory
{
public:
    static BuiltInEncodingAlgorithm* getAlgorithm(FastInfoset::EncodingAlgorithmId id);
};


class BooleanEncodingAlgorithm: public BuiltInEncodingAlgorithm
{                   
public:
    virtual FastInfosetAlgorithmBuffer* decodeFromInputStream(QIODevice* io);
    virtual void encodeToOutputStream(const FastInfosetAlgorithmBuffer* buffer, QIODevice* io);
    virtual FastInfosetAlgorithmBuffer* convertFromValue(const QVariant& value);
    virtual void convertToValue(const FastInfosetAlgorithmBuffer* buffer, QVariant& value);
protected:
    virtual int getPrimtiveLengthFromOctetLength(int octetLength);
    virtual int getOctetLengthFromPrimitiveLength(int primitiveLength);
    virtual FastInfosetAlgorithmBuffer* decodeFromBytes(const quint8* b, int start, int length);
    virtual void encodeToBytes(const FastInfosetAlgorithmBuffer* buffer, int astart, int alength, quint8* b, int start);
private:
    int getPrimtiveLengthFromOctetLength(int octetLength, int firstOctet);    
    void decodeFromBytesToBooleanArray(FastInfosetAlgorithmBuffer* buffer, int bstart, int blength, const quint8* b, int start, int length);
    void encodeToBytesFromBooleanArray(const FastInfosetAlgorithmBuffer* buffer, int astart, int alength, quint8* b, int start);
};

class IntegerEncodingAlgorithm: public BuiltInEncodingAlgorithm
{
public:
    static const int SHORT_SIZE  = 2;
    static const int INT_SIZE    = 4;
    static const int LONG_SIZE   = 8;
    static const int SHORT_MAX_CHARACTER_SIZE    = 6;
    static const int INT_MAX_CHARACTER_SIZE      = 11;
    static const int LONG_MAX_CHARACTER_SIZE     = 20;
};

class IntEncodingAlgorithm: public IntegerEncodingAlgorithm
{
public:
    virtual FastInfosetAlgorithmBuffer* decodeFromInputStream(QIODevice* io);
    virtual void encodeToOutputStream(const FastInfosetAlgorithmBuffer* buffer, QIODevice* io);
    virtual FastInfosetAlgorithmBuffer* convertFromValue(const QVariant& value);
    virtual void convertToValue(const FastInfosetAlgorithmBuffer* buffer, QVariant& value);
protected:
    virtual int getPrimtiveLengthFromOctetLength(int octetLength);
    virtual int getOctetLengthFromPrimitiveLength(int primitiveLength);
    virtual FastInfosetAlgorithmBuffer* decodeFromBytes(const quint8* b, int start, int length);
    virtual void encodeToBytes(const FastInfosetAlgorithmBuffer* buffer, int astart, int alength, 
        quint8* b, int start);
private:
    void decodeFromBytesToIntArray(FastInfosetAlgorithmBuffer* buffer, int istart, const quint8* b, int start, int length);
    void encodeToOutputStreamFromIntArray(const FastInfosetAlgorithmBuffer* buffer, QIODevice* io);
    void encodeToBytesFromIntArray(const FastInfosetAlgorithmBuffer* buffer, int istart, int ilength, quint8* b, int start);
    void convertToCharactersFromIntArray(const FastInfosetAlgorithmBuffer* buffer, QVariant& value);
};

class LongEncodingAlgorithm: public IntegerEncodingAlgorithm
{
public:
    virtual FastInfosetAlgorithmBuffer* decodeFromInputStream(QIODevice* io);
    virtual void encodeToOutputStream(const FastInfosetAlgorithmBuffer* buffer, QIODevice* io);
    virtual FastInfosetAlgorithmBuffer* convertFromValue(const QVariant& value);
    virtual void convertToValue(const FastInfosetAlgorithmBuffer* buffer, QVariant& value);
protected:
    virtual int getPrimtiveLengthFromOctetLength(int octetLength);
    virtual int getOctetLengthFromPrimitiveLength(int primitiveLength);
    virtual FastInfosetAlgorithmBuffer* decodeFromBytes(const quint8* b, int start, int length);
    virtual void encodeToBytes(const FastInfosetAlgorithmBuffer* buffer, int astart, int alength, quint8* b, int start);
private:
    void decodeFromBytesToLongBuffer(FastInfosetAlgorithmBuffer* buffer, int istart, const quint8* b, int start, int length);
    void encodeToOutputStreamFromLongBuffer(const FastInfosetAlgorithmBuffer* buffer, QIODevice* io);
    void encodeToBytesFromLongBuffer(const FastInfosetAlgorithmBuffer* buffer, int lstart, int llength, quint8* b, int start);
    void convertToCharactersFromLongBuffer(const FastInfosetAlgorithmBuffer* buffer, QVariant& value);
};

class ShortEncodingAlgorithm: public IntegerEncodingAlgorithm
{
public:
    virtual FastInfosetAlgorithmBuffer* decodeFromInputStream(QIODevice* io);
    virtual void encodeToOutputStream(const FastInfosetAlgorithmBuffer* buffer, QIODevice* io);
    virtual FastInfosetAlgorithmBuffer* convertFromValue(const QVariant& value);
    virtual void convertToValue(const FastInfosetAlgorithmBuffer* buffer, QVariant& value);
protected:
    virtual int getPrimtiveLengthFromOctetLength(int octetLength);
    virtual int getOctetLengthFromPrimitiveLength(int primitiveLength);
    virtual FastInfosetAlgorithmBuffer* decodeFromBytes(const quint8* b, int start, int length);
    virtual void encodeToBytes(const FastInfosetAlgorithmBuffer* buffer, int astart, int alength, quint8* b, int start);
private:
    void decodeFromBytesToShortArray(FastInfosetAlgorithmBuffer* buffer, int istart, const quint8* b, int start, int length);
    void encodeToOutputStreamFromShortArray(const FastInfosetAlgorithmBuffer* buffer, QIODevice* io);
    void encodeToBytesFromShortArray(const FastInfosetAlgorithmBuffer* buffer, int istart, int ilength, quint8* b, int start);
    void convertToCharactersFromShortArray(const FastInfosetAlgorithmBuffer* buffer, QVariant& value);
};

class UUIDEncodingAlgorithm: public LongEncodingAlgorithm
{
public:
    virtual int getPrimtiveLengthFromOctetLength(int octetLength);
    virtual FastInfosetAlgorithmBuffer* convertFromValue(const QVariant& value);
    virtual void convertToValue(const FastInfosetAlgorithmBuffer* buffer, QVariant& value);
public:
    static void fromUUID(const QString& name, qlonglong& m, qlonglong& l);
    static QString toUUID(qlonglong m, qlonglong l);
protected:
    static QString digits(qulonglong val, unsigned int digits);
};

class IEEE754FloatingPointEncodingAlgorithm: public BuiltInEncodingAlgorithm
{
public:
    static const int FLOAT_SIZE  = 4;
    static const int DOUBLE_SIZE = 8;
    static const int FLOAT_MAX_CHARACTER_SIZE    = 14;
    static const int DOUBLE_MAX_CHARACTER_SIZE   = 24;
};

class FloatEncodingAlgorithm: public IEEE754FloatingPointEncodingAlgorithm
{
public:
    virtual FastInfosetAlgorithmBuffer* decodeFromInputStream(QIODevice* io);
    virtual void encodeToOutputStream(const FastInfosetAlgorithmBuffer* buffer, QIODevice* io);
    virtual FastInfosetAlgorithmBuffer* convertFromValue(const QVariant& value);
    virtual void convertToValue(const FastInfosetAlgorithmBuffer* buffer, QVariant& value);
protected:
    virtual int getPrimtiveLengthFromOctetLength(int octetLength);
    virtual int getOctetLengthFromPrimitiveLength(int primitiveLength);
    virtual FastInfosetAlgorithmBuffer* decodeFromBytes(const quint8* b, int start, int length);
    virtual void encodeToBytes(const FastInfosetAlgorithmBuffer* buffer, int astart, int alength, quint8* b, int start);
private:
    void decodeFromBytesToFloatBuffer(FastInfosetAlgorithmBuffer* buffer, int fstart, const quint8* b, int start, int length);
    void encodeToOutputStreamFromFloatBuffer(const FastInfosetAlgorithmBuffer* buffer, QIODevice* io);
    void encodeToBytesFromFloatBuffer(const FastInfosetAlgorithmBuffer* buffer, int fstart, int flength, quint8* b, int start);
    void convertToCharactersFromFloatBuffer(const FastInfosetAlgorithmBuffer* buffer, QVariant& value);
};

class DoubleEncodingAlgorithm: public IEEE754FloatingPointEncodingAlgorithm
{
public:
    virtual FastInfosetAlgorithmBuffer* decodeFromInputStream(QIODevice* io);
    virtual void encodeToOutputStream(const FastInfosetAlgorithmBuffer* buffer, QIODevice* io);
    virtual FastInfosetAlgorithmBuffer* convertFromValue(const QVariant& value);
    virtual void convertToValue(const FastInfosetAlgorithmBuffer* buffer, QVariant& value);
protected:
    virtual int getPrimtiveLengthFromOctetLength(int octetLength);
    virtual int getOctetLengthFromPrimitiveLength(int primitiveLength);
    virtual FastInfosetAlgorithmBuffer* decodeFromBytes(const quint8* b, int start, int length);
    virtual void encodeToBytes(const FastInfosetAlgorithmBuffer* buffer, int astart, int alength, 
        quint8* b, int start);
private:
    void decodeFromBytesToDoubleBuffer(FastInfosetAlgorithmBuffer* buffer, int fstart, const quint8* b, int start, int length);
    void encodeToOutputStreamFromDoubleBuffer(const FastInfosetAlgorithmBuffer* buffer, QIODevice* io);
    void encodeToBytesFromDoubleBuffer(const FastInfosetAlgorithmBuffer* buffer, int fstart, int flength, quint8* b, int start);
    void convertToCharactersFromDoubleBuffer(const FastInfosetAlgorithmBuffer* buffer, QVariant& value);
};

class BASE64EncodingAlgorithm: public BuiltInEncodingAlgorithm
{
public:
    virtual FastInfosetAlgorithmBuffer* decodeFromInputStream(QIODevice* io);
    virtual void encodeToOutputStream(const FastInfosetAlgorithmBuffer* buffer, QIODevice* io);
    virtual FastInfosetAlgorithmBuffer* convertFromValue(const QVariant& value);
    virtual void convertToValue(const FastInfosetAlgorithmBuffer* buffer, QVariant& value);
protected:
    virtual int getPrimtiveLengthFromOctetLength(int octetLength);
    virtual int getOctetLengthFromPrimitiveLength(int primitiveLength);
    virtual FastInfosetAlgorithmBuffer* decodeFromBytes(const quint8* b, int start, int length);
    virtual void encodeToBytes(const FastInfosetAlgorithmBuffer* buffer, int astart, int alength, 
        quint8* b, int start);
public:        
    void convertToCharacters(const FastInfosetAlgorithmBuffer* buffer, int offset, int length, QVariant& value);
};

class HexadecimalEncodingAlgorithm: public BuiltInEncodingAlgorithm
{
public:
    virtual FastInfosetAlgorithmBuffer* decodeFromInputStream(QIODevice* io);
    virtual void encodeToOutputStream(const FastInfosetAlgorithmBuffer* buffer, QIODevice* io);
    virtual FastInfosetAlgorithmBuffer* convertFromValue(const QVariant& value);
    virtual void convertToValue(const FastInfosetAlgorithmBuffer* buffer, QVariant& value);
protected:
    virtual int getPrimtiveLengthFromOctetLength(int octetLength);
    virtual int getOctetLengthFromPrimitiveLength(int primitiveLength);
    virtual FastInfosetAlgorithmBuffer* decodeFromBytes(const quint8* b, int start, int length);
    virtual void encodeToBytes(const FastInfosetAlgorithmBuffer* buffer, int astart, int alength, quint8* b, int start);
};

QTITAN_END_NAMESPACE

#endif //QTN_FASTINFOSET_ALG_H
