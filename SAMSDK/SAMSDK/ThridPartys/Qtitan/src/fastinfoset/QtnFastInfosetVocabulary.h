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

#ifndef QTN_FASTINFOSET_VOCAB_H
#define QTN_FASTINFOSET_VOCAB_H

#include "QtnFastInfosetUtils.h"
#include "QtnFastInfosetException.h"

QTITAN_BEGIN_NAMESPACE

class Vocabulary
{
public:
    enum
    {
        vocRestictedAlphabet = 0,
        vocEncodingAlgorithm,
        vocPrefix,
        vocNamespaceName = 3,
        vocLocalName = 4,
        vocOtherNCName = 5,
        vocOtherURI = 6,
        vocAttributeValue = 7,
        vocOtherString = 8,
        vocCharacterContentChunk = 9,
        vocElementName = 10,
        vocAttributeName = 11
    };
protected:
    QString m_externalVocabularyURI;
    void setExternalVocabularyURI(const QString& uri);
public:    
    Vocabulary();
    bool hasExternalVocabulary() const;
    const QString& getExternalVocabularyURI() const;
};

class HashVocabulary: public Vocabulary
{
public:
    FastInfosetStringHash* restrictedAlphabet;
    FastInfosetStringHash* encodingAlgorithm;
    FastInfosetStringHash* namespaceName;
    FastInfosetStringHash* prefix;
    FastInfosetStringHash* localName;
    FastInfosetStringHash* otherNCName;
    FastInfosetStringHash* otherURI;
    FastInfosetStringHash* attributeValue;
    WideCharBufferHash* otherString;
    WideCharBufferHash* characterContentChunk;
    FastInfosetQNameHash* elementName;
    FastInfosetQNameHash* attributeName;    
    QVector<FastInfosetHash *> tables;
private:
    HashVocabulary* m_readOnlyVocabulary;
    void inittable();
public:        
    HashVocabulary(Vocabulary* v = 0);
    virtual ~HashVocabulary();
    HashVocabulary* getReadOnlyVocabulary() const { return m_readOnlyVocabulary; }    
protected:
    void setReadOnlyVocabulary(HashVocabulary* readOnlyVocabulary, bool clear);
public:
    void setInitialVocabulary(HashVocabulary* initialVocabulary, bool clear);
    void setExternalVocabulary(const QString& externalVocabularyURI,
            HashVocabulary* externalVocabulary, bool clear);
    void clear();
private:
};

class VectorVocabulary: public Vocabulary
{
public:
    FastInfosetStringVector* restrictedAlphabet;
    FastInfosetStringVector* encodingAlgorithm;
    FastInfosetStringVector* namespaceName;
    FastInfosetPrefixVector* prefix;
    FastInfosetStringVector* localName;
    FastInfosetStringVector* otherNCName;
    FastInfosetStringVector* otherURI;
    FastInfosetStringVector* attributeValue;
    FastInfosetStringVector* otherString;
    FastInfosetStringBuffer* characterContentChunk;
    QualifiedNameVector* elementName;
    QualifiedNameVector* attributeName;
public:
    VectorVocabulary();
    virtual ~VectorVocabulary();
    void setExternalVocabulary(const QString& uri, VectorVocabulary* externalVocabulary, bool clear);
    void clear();
private:
    void setFixedVocabulary(const VectorVocabulary* readOnlyVocabulary, bool clear);
private:
    QVector<FastInfosetVector *> tables;
};

QTITAN_END_NAMESPACE

#endif //QTN_FASTINFOSET_VOCAB_H


