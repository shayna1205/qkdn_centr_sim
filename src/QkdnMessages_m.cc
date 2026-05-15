//
// Generated file, do not edit! Created by opp_msgtool 6.3 from src/QkdnMessages.msg.
//

// Disable warnings about unused variables, empty switch stmts, etc:
#ifdef _MSC_VER
#  pragma warning(disable:4101)
#  pragma warning(disable:4065)
#endif

#if defined(__clang__)
#  pragma clang diagnostic ignored "-Wshadow"
#  pragma clang diagnostic ignored "-Wconversion"
#  pragma clang diagnostic ignored "-Wunused-parameter"
#  pragma clang diagnostic ignored "-Wc++98-compat"
#  pragma clang diagnostic ignored "-Wunreachable-code-break"
#  pragma clang diagnostic ignored "-Wold-style-cast"
#elif defined(__GNUC__)
#  pragma GCC diagnostic ignored "-Wshadow"
#  pragma GCC diagnostic ignored "-Wconversion"
#  pragma GCC diagnostic ignored "-Wunused-parameter"
#  pragma GCC diagnostic ignored "-Wold-style-cast"
#  pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
#  pragma GCC diagnostic ignored "-Wfloat-conversion"
#endif

#include <iostream>
#include <sstream>
#include <memory>
#include <type_traits>
#include "QkdnMessages_m.h"

namespace omnetpp {

// Template pack/unpack rules. They are declared *after* a1l type-specific pack functions for multiple reasons.
// They are in the omnetpp namespace, to allow them to be found by argument-dependent lookup via the cCommBuffer argument

// Packing/unpacking an std::vector
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::vector<T,A>& v)
{
    int n = v.size();
    doParsimPacking(buffer, n);
    for (int i = 0; i < n; i++)
        doParsimPacking(buffer, v[i]);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::vector<T,A>& v)
{
    int n;
    doParsimUnpacking(buffer, n);
    v.resize(n);
    for (int i = 0; i < n; i++)
        doParsimUnpacking(buffer, v[i]);
}

// Packing/unpacking an std::list
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::list<T,A>& l)
{
    doParsimPacking(buffer, (int)l.size());
    for (typename std::list<T,A>::const_iterator it = l.begin(); it != l.end(); ++it)
        doParsimPacking(buffer, (T&)*it);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::list<T,A>& l)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        l.push_back(T());
        doParsimUnpacking(buffer, l.back());
    }
}

// Packing/unpacking an std::set
template<typename T, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::set<T,Tr,A>& s)
{
    doParsimPacking(buffer, (int)s.size());
    for (typename std::set<T,Tr,A>::const_iterator it = s.begin(); it != s.end(); ++it)
        doParsimPacking(buffer, *it);
}

template<typename T, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::set<T,Tr,A>& s)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        T x;
        doParsimUnpacking(buffer, x);
        s.insert(x);
    }
}

// Packing/unpacking an std::map
template<typename K, typename V, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::map<K,V,Tr,A>& m)
{
    doParsimPacking(buffer, (int)m.size());
    for (typename std::map<K,V,Tr,A>::const_iterator it = m.begin(); it != m.end(); ++it) {
        doParsimPacking(buffer, it->first);
        doParsimPacking(buffer, it->second);
    }
}

template<typename K, typename V, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::map<K,V,Tr,A>& m)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        K k; V v;
        doParsimUnpacking(buffer, k);
        doParsimUnpacking(buffer, v);
        m[k] = v;
    }
}

// Default pack/unpack function for arrays
template<typename T>
void doParsimArrayPacking(omnetpp::cCommBuffer *b, const T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimPacking(b, t[i]);
}

template<typename T>
void doParsimArrayUnpacking(omnetpp::cCommBuffer *b, T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimUnpacking(b, t[i]);
}

// Default rule to prevent compiler from choosing base class' doParsimPacking() function
template<typename T>
void doParsimPacking(omnetpp::cCommBuffer *, const T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimPacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

template<typename T>
void doParsimUnpacking(omnetpp::cCommBuffer *, T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimUnpacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

}  // namespace omnetpp

namespace qkdn_centr_sim {

Register_Class(LinkTask)

LinkTask::LinkTask(const char *name, short kind) : ::omnetpp::cMessage(name, kind)
{
}

LinkTask::LinkTask(const LinkTask& other) : ::omnetpp::cMessage(other)
{
    copy(other);
}

LinkTask::~LinkTask()
{
}

LinkTask& LinkTask::operator=(const LinkTask& other)
{
    if (this == &other) return *this;
    ::omnetpp::cMessage::operator=(other);
    copy(other);
    return *this;
}

void LinkTask::copy(const LinkTask& other)
{
    this->taskId = other.taskId;
    this->userId = other.userId;
    this->edgeIndex = other.edgeIndex;
    this->edgeId = other.edgeId;
    this->srcId = other.srcId;
    this->dstId = other.dstId;
    this->keyBytes = other.keyBytes;
    this->requestTime = other.requestTime;
    this->productionStart = other.productionStart;
    this->productionFinish = other.productionFinish;
}

void LinkTask::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::omnetpp::cMessage::parsimPack(b);
    doParsimPacking(b,this->taskId);
    doParsimPacking(b,this->userId);
    doParsimPacking(b,this->edgeIndex);
    doParsimPacking(b,this->edgeId);
    doParsimPacking(b,this->srcId);
    doParsimPacking(b,this->dstId);
    doParsimPacking(b,this->keyBytes);
    doParsimPacking(b,this->requestTime);
    doParsimPacking(b,this->productionStart);
    doParsimPacking(b,this->productionFinish);
}

void LinkTask::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::omnetpp::cMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->taskId);
    doParsimUnpacking(b,this->userId);
    doParsimUnpacking(b,this->edgeIndex);
    doParsimUnpacking(b,this->edgeId);
    doParsimUnpacking(b,this->srcId);
    doParsimUnpacking(b,this->dstId);
    doParsimUnpacking(b,this->keyBytes);
    doParsimUnpacking(b,this->requestTime);
    doParsimUnpacking(b,this->productionStart);
    doParsimUnpacking(b,this->productionFinish);
}

int LinkTask::getTaskId() const
{
    return this->taskId;
}

void LinkTask::setTaskId(int taskId)
{
    this->taskId = taskId;
}

int LinkTask::getUserId() const
{
    return this->userId;
}

void LinkTask::setUserId(int userId)
{
    this->userId = userId;
}

int LinkTask::getEdgeIndex() const
{
    return this->edgeIndex;
}

void LinkTask::setEdgeIndex(int edgeIndex)
{
    this->edgeIndex = edgeIndex;
}

int LinkTask::getEdgeId() const
{
    return this->edgeId;
}

void LinkTask::setEdgeId(int edgeId)
{
    this->edgeId = edgeId;
}

int LinkTask::getSrcId() const
{
    return this->srcId;
}

void LinkTask::setSrcId(int srcId)
{
    this->srcId = srcId;
}

int LinkTask::getDstId() const
{
    return this->dstId;
}

void LinkTask::setDstId(int dstId)
{
    this->dstId = dstId;
}

int LinkTask::getKeyBytes() const
{
    return this->keyBytes;
}

void LinkTask::setKeyBytes(int keyBytes)
{
    this->keyBytes = keyBytes;
}

::omnetpp::simtime_t LinkTask::getRequestTime() const
{
    return this->requestTime;
}

void LinkTask::setRequestTime(::omnetpp::simtime_t requestTime)
{
    this->requestTime = requestTime;
}

::omnetpp::simtime_t LinkTask::getProductionStart() const
{
    return this->productionStart;
}

void LinkTask::setProductionStart(::omnetpp::simtime_t productionStart)
{
    this->productionStart = productionStart;
}

::omnetpp::simtime_t LinkTask::getProductionFinish() const
{
    return this->productionFinish;
}

void LinkTask::setProductionFinish(::omnetpp::simtime_t productionFinish)
{
    this->productionFinish = productionFinish;
}

class LinkTaskDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_taskId,
        FIELD_userId,
        FIELD_edgeIndex,
        FIELD_edgeId,
        FIELD_srcId,
        FIELD_dstId,
        FIELD_keyBytes,
        FIELD_requestTime,
        FIELD_productionStart,
        FIELD_productionFinish,
    };
  public:
    LinkTaskDescriptor();
    virtual ~LinkTaskDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(LinkTaskDescriptor)

LinkTaskDescriptor::LinkTaskDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(qkdn_centr_sim::LinkTask)), "omnetpp::cMessage")
{
    propertyNames = nullptr;
}

LinkTaskDescriptor::~LinkTaskDescriptor()
{
    delete[] propertyNames;
}

bool LinkTaskDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<LinkTask *>(obj)!=nullptr;
}

const char **LinkTaskDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *LinkTaskDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int LinkTaskDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 10+base->getFieldCount() : 10;
}

unsigned int LinkTaskDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_taskId
        FD_ISEDITABLE,    // FIELD_userId
        FD_ISEDITABLE,    // FIELD_edgeIndex
        FD_ISEDITABLE,    // FIELD_edgeId
        FD_ISEDITABLE,    // FIELD_srcId
        FD_ISEDITABLE,    // FIELD_dstId
        FD_ISEDITABLE,    // FIELD_keyBytes
        FD_ISEDITABLE,    // FIELD_requestTime
        FD_ISEDITABLE,    // FIELD_productionStart
        FD_ISEDITABLE,    // FIELD_productionFinish
    };
    return (field >= 0 && field < 10) ? fieldTypeFlags[field] : 0;
}

const char *LinkTaskDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "taskId",
        "userId",
        "edgeIndex",
        "edgeId",
        "srcId",
        "dstId",
        "keyBytes",
        "requestTime",
        "productionStart",
        "productionFinish",
    };
    return (field >= 0 && field < 10) ? fieldNames[field] : nullptr;
}

int LinkTaskDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "taskId") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "userId") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "edgeIndex") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "edgeId") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "srcId") == 0) return baseIndex + 4;
    if (strcmp(fieldName, "dstId") == 0) return baseIndex + 5;
    if (strcmp(fieldName, "keyBytes") == 0) return baseIndex + 6;
    if (strcmp(fieldName, "requestTime") == 0) return baseIndex + 7;
    if (strcmp(fieldName, "productionStart") == 0) return baseIndex + 8;
    if (strcmp(fieldName, "productionFinish") == 0) return baseIndex + 9;
    return base ? base->findField(fieldName) : -1;
}

const char *LinkTaskDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_taskId
        "int",    // FIELD_userId
        "int",    // FIELD_edgeIndex
        "int",    // FIELD_edgeId
        "int",    // FIELD_srcId
        "int",    // FIELD_dstId
        "int",    // FIELD_keyBytes
        "omnetpp::simtime_t",    // FIELD_requestTime
        "omnetpp::simtime_t",    // FIELD_productionStart
        "omnetpp::simtime_t",    // FIELD_productionFinish
    };
    return (field >= 0 && field < 10) ? fieldTypeStrings[field] : nullptr;
}

const char **LinkTaskDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *LinkTaskDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int LinkTaskDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    LinkTask *pp = omnetpp::fromAnyPtr<LinkTask>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void LinkTaskDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    LinkTask *pp = omnetpp::fromAnyPtr<LinkTask>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'LinkTask'", field);
    }
}

const char *LinkTaskDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    LinkTask *pp = omnetpp::fromAnyPtr<LinkTask>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string LinkTaskDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    LinkTask *pp = omnetpp::fromAnyPtr<LinkTask>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: return long2string(pp->getTaskId());
        case FIELD_userId: return long2string(pp->getUserId());
        case FIELD_edgeIndex: return long2string(pp->getEdgeIndex());
        case FIELD_edgeId: return long2string(pp->getEdgeId());
        case FIELD_srcId: return long2string(pp->getSrcId());
        case FIELD_dstId: return long2string(pp->getDstId());
        case FIELD_keyBytes: return long2string(pp->getKeyBytes());
        case FIELD_requestTime: return simtime2string(pp->getRequestTime());
        case FIELD_productionStart: return simtime2string(pp->getProductionStart());
        case FIELD_productionFinish: return simtime2string(pp->getProductionFinish());
        default: return "";
    }
}

void LinkTaskDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    LinkTask *pp = omnetpp::fromAnyPtr<LinkTask>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: pp->setTaskId(string2long(value)); break;
        case FIELD_userId: pp->setUserId(string2long(value)); break;
        case FIELD_edgeIndex: pp->setEdgeIndex(string2long(value)); break;
        case FIELD_edgeId: pp->setEdgeId(string2long(value)); break;
        case FIELD_srcId: pp->setSrcId(string2long(value)); break;
        case FIELD_dstId: pp->setDstId(string2long(value)); break;
        case FIELD_keyBytes: pp->setKeyBytes(string2long(value)); break;
        case FIELD_requestTime: pp->setRequestTime(string2simtime(value)); break;
        case FIELD_productionStart: pp->setProductionStart(string2simtime(value)); break;
        case FIELD_productionFinish: pp->setProductionFinish(string2simtime(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'LinkTask'", field);
    }
}

omnetpp::cValue LinkTaskDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    LinkTask *pp = omnetpp::fromAnyPtr<LinkTask>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: return pp->getTaskId();
        case FIELD_userId: return pp->getUserId();
        case FIELD_edgeIndex: return pp->getEdgeIndex();
        case FIELD_edgeId: return pp->getEdgeId();
        case FIELD_srcId: return pp->getSrcId();
        case FIELD_dstId: return pp->getDstId();
        case FIELD_keyBytes: return pp->getKeyBytes();
        case FIELD_requestTime: return pp->getRequestTime().dbl();
        case FIELD_productionStart: return pp->getProductionStart().dbl();
        case FIELD_productionFinish: return pp->getProductionFinish().dbl();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'LinkTask' as cValue -- field index out of range?", field);
    }
}

void LinkTaskDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    LinkTask *pp = omnetpp::fromAnyPtr<LinkTask>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: pp->setTaskId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_userId: pp->setUserId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_edgeIndex: pp->setEdgeIndex(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_edgeId: pp->setEdgeId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_srcId: pp->setSrcId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_dstId: pp->setDstId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_keyBytes: pp->setKeyBytes(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_requestTime: pp->setRequestTime(value.doubleValue()); break;
        case FIELD_productionStart: pp->setProductionStart(value.doubleValue()); break;
        case FIELD_productionFinish: pp->setProductionFinish(value.doubleValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'LinkTask'", field);
    }
}

const char *LinkTaskDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr LinkTaskDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    LinkTask *pp = omnetpp::fromAnyPtr<LinkTask>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void LinkTaskDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    LinkTask *pp = omnetpp::fromAnyPtr<LinkTask>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'LinkTask'", field);
    }
}

Register_Class(LinkCompletion)

LinkCompletion::LinkCompletion(const char *name, short kind) : ::omnetpp::cMessage(name, kind)
{
}

LinkCompletion::LinkCompletion(const LinkCompletion& other) : ::omnetpp::cMessage(other)
{
    copy(other);
}

LinkCompletion::~LinkCompletion()
{
}

LinkCompletion& LinkCompletion::operator=(const LinkCompletion& other)
{
    if (this == &other) return *this;
    ::omnetpp::cMessage::operator=(other);
    copy(other);
    return *this;
}

void LinkCompletion::copy(const LinkCompletion& other)
{
    this->taskId = other.taskId;
    this->userId = other.userId;
    this->edgeIndex = other.edgeIndex;
    this->edgeId = other.edgeId;
    this->srcId = other.srcId;
    this->dstId = other.dstId;
    this->keyBytes = other.keyBytes;
    this->requestTime = other.requestTime;
    this->productionStart = other.productionStart;
    this->productionFinish = other.productionFinish;
}

void LinkCompletion::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::omnetpp::cMessage::parsimPack(b);
    doParsimPacking(b,this->taskId);
    doParsimPacking(b,this->userId);
    doParsimPacking(b,this->edgeIndex);
    doParsimPacking(b,this->edgeId);
    doParsimPacking(b,this->srcId);
    doParsimPacking(b,this->dstId);
    doParsimPacking(b,this->keyBytes);
    doParsimPacking(b,this->requestTime);
    doParsimPacking(b,this->productionStart);
    doParsimPacking(b,this->productionFinish);
}

void LinkCompletion::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::omnetpp::cMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->taskId);
    doParsimUnpacking(b,this->userId);
    doParsimUnpacking(b,this->edgeIndex);
    doParsimUnpacking(b,this->edgeId);
    doParsimUnpacking(b,this->srcId);
    doParsimUnpacking(b,this->dstId);
    doParsimUnpacking(b,this->keyBytes);
    doParsimUnpacking(b,this->requestTime);
    doParsimUnpacking(b,this->productionStart);
    doParsimUnpacking(b,this->productionFinish);
}

int LinkCompletion::getTaskId() const
{
    return this->taskId;
}

void LinkCompletion::setTaskId(int taskId)
{
    this->taskId = taskId;
}

int LinkCompletion::getUserId() const
{
    return this->userId;
}

void LinkCompletion::setUserId(int userId)
{
    this->userId = userId;
}

int LinkCompletion::getEdgeIndex() const
{
    return this->edgeIndex;
}

void LinkCompletion::setEdgeIndex(int edgeIndex)
{
    this->edgeIndex = edgeIndex;
}

int LinkCompletion::getEdgeId() const
{
    return this->edgeId;
}

void LinkCompletion::setEdgeId(int edgeId)
{
    this->edgeId = edgeId;
}

int LinkCompletion::getSrcId() const
{
    return this->srcId;
}

void LinkCompletion::setSrcId(int srcId)
{
    this->srcId = srcId;
}

int LinkCompletion::getDstId() const
{
    return this->dstId;
}

void LinkCompletion::setDstId(int dstId)
{
    this->dstId = dstId;
}

int LinkCompletion::getKeyBytes() const
{
    return this->keyBytes;
}

void LinkCompletion::setKeyBytes(int keyBytes)
{
    this->keyBytes = keyBytes;
}

::omnetpp::simtime_t LinkCompletion::getRequestTime() const
{
    return this->requestTime;
}

void LinkCompletion::setRequestTime(::omnetpp::simtime_t requestTime)
{
    this->requestTime = requestTime;
}

::omnetpp::simtime_t LinkCompletion::getProductionStart() const
{
    return this->productionStart;
}

void LinkCompletion::setProductionStart(::omnetpp::simtime_t productionStart)
{
    this->productionStart = productionStart;
}

::omnetpp::simtime_t LinkCompletion::getProductionFinish() const
{
    return this->productionFinish;
}

void LinkCompletion::setProductionFinish(::omnetpp::simtime_t productionFinish)
{
    this->productionFinish = productionFinish;
}

class LinkCompletionDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_taskId,
        FIELD_userId,
        FIELD_edgeIndex,
        FIELD_edgeId,
        FIELD_srcId,
        FIELD_dstId,
        FIELD_keyBytes,
        FIELD_requestTime,
        FIELD_productionStart,
        FIELD_productionFinish,
    };
  public:
    LinkCompletionDescriptor();
    virtual ~LinkCompletionDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(LinkCompletionDescriptor)

LinkCompletionDescriptor::LinkCompletionDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(qkdn_centr_sim::LinkCompletion)), "omnetpp::cMessage")
{
    propertyNames = nullptr;
}

LinkCompletionDescriptor::~LinkCompletionDescriptor()
{
    delete[] propertyNames;
}

bool LinkCompletionDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<LinkCompletion *>(obj)!=nullptr;
}

const char **LinkCompletionDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *LinkCompletionDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int LinkCompletionDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 10+base->getFieldCount() : 10;
}

unsigned int LinkCompletionDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_taskId
        FD_ISEDITABLE,    // FIELD_userId
        FD_ISEDITABLE,    // FIELD_edgeIndex
        FD_ISEDITABLE,    // FIELD_edgeId
        FD_ISEDITABLE,    // FIELD_srcId
        FD_ISEDITABLE,    // FIELD_dstId
        FD_ISEDITABLE,    // FIELD_keyBytes
        FD_ISEDITABLE,    // FIELD_requestTime
        FD_ISEDITABLE,    // FIELD_productionStart
        FD_ISEDITABLE,    // FIELD_productionFinish
    };
    return (field >= 0 && field < 10) ? fieldTypeFlags[field] : 0;
}

const char *LinkCompletionDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "taskId",
        "userId",
        "edgeIndex",
        "edgeId",
        "srcId",
        "dstId",
        "keyBytes",
        "requestTime",
        "productionStart",
        "productionFinish",
    };
    return (field >= 0 && field < 10) ? fieldNames[field] : nullptr;
}

int LinkCompletionDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "taskId") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "userId") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "edgeIndex") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "edgeId") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "srcId") == 0) return baseIndex + 4;
    if (strcmp(fieldName, "dstId") == 0) return baseIndex + 5;
    if (strcmp(fieldName, "keyBytes") == 0) return baseIndex + 6;
    if (strcmp(fieldName, "requestTime") == 0) return baseIndex + 7;
    if (strcmp(fieldName, "productionStart") == 0) return baseIndex + 8;
    if (strcmp(fieldName, "productionFinish") == 0) return baseIndex + 9;
    return base ? base->findField(fieldName) : -1;
}

const char *LinkCompletionDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_taskId
        "int",    // FIELD_userId
        "int",    // FIELD_edgeIndex
        "int",    // FIELD_edgeId
        "int",    // FIELD_srcId
        "int",    // FIELD_dstId
        "int",    // FIELD_keyBytes
        "omnetpp::simtime_t",    // FIELD_requestTime
        "omnetpp::simtime_t",    // FIELD_productionStart
        "omnetpp::simtime_t",    // FIELD_productionFinish
    };
    return (field >= 0 && field < 10) ? fieldTypeStrings[field] : nullptr;
}

const char **LinkCompletionDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *LinkCompletionDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int LinkCompletionDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    LinkCompletion *pp = omnetpp::fromAnyPtr<LinkCompletion>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void LinkCompletionDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    LinkCompletion *pp = omnetpp::fromAnyPtr<LinkCompletion>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'LinkCompletion'", field);
    }
}

const char *LinkCompletionDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    LinkCompletion *pp = omnetpp::fromAnyPtr<LinkCompletion>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string LinkCompletionDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    LinkCompletion *pp = omnetpp::fromAnyPtr<LinkCompletion>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: return long2string(pp->getTaskId());
        case FIELD_userId: return long2string(pp->getUserId());
        case FIELD_edgeIndex: return long2string(pp->getEdgeIndex());
        case FIELD_edgeId: return long2string(pp->getEdgeId());
        case FIELD_srcId: return long2string(pp->getSrcId());
        case FIELD_dstId: return long2string(pp->getDstId());
        case FIELD_keyBytes: return long2string(pp->getKeyBytes());
        case FIELD_requestTime: return simtime2string(pp->getRequestTime());
        case FIELD_productionStart: return simtime2string(pp->getProductionStart());
        case FIELD_productionFinish: return simtime2string(pp->getProductionFinish());
        default: return "";
    }
}

void LinkCompletionDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    LinkCompletion *pp = omnetpp::fromAnyPtr<LinkCompletion>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: pp->setTaskId(string2long(value)); break;
        case FIELD_userId: pp->setUserId(string2long(value)); break;
        case FIELD_edgeIndex: pp->setEdgeIndex(string2long(value)); break;
        case FIELD_edgeId: pp->setEdgeId(string2long(value)); break;
        case FIELD_srcId: pp->setSrcId(string2long(value)); break;
        case FIELD_dstId: pp->setDstId(string2long(value)); break;
        case FIELD_keyBytes: pp->setKeyBytes(string2long(value)); break;
        case FIELD_requestTime: pp->setRequestTime(string2simtime(value)); break;
        case FIELD_productionStart: pp->setProductionStart(string2simtime(value)); break;
        case FIELD_productionFinish: pp->setProductionFinish(string2simtime(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'LinkCompletion'", field);
    }
}

omnetpp::cValue LinkCompletionDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    LinkCompletion *pp = omnetpp::fromAnyPtr<LinkCompletion>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: return pp->getTaskId();
        case FIELD_userId: return pp->getUserId();
        case FIELD_edgeIndex: return pp->getEdgeIndex();
        case FIELD_edgeId: return pp->getEdgeId();
        case FIELD_srcId: return pp->getSrcId();
        case FIELD_dstId: return pp->getDstId();
        case FIELD_keyBytes: return pp->getKeyBytes();
        case FIELD_requestTime: return pp->getRequestTime().dbl();
        case FIELD_productionStart: return pp->getProductionStart().dbl();
        case FIELD_productionFinish: return pp->getProductionFinish().dbl();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'LinkCompletion' as cValue -- field index out of range?", field);
    }
}

void LinkCompletionDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    LinkCompletion *pp = omnetpp::fromAnyPtr<LinkCompletion>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: pp->setTaskId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_userId: pp->setUserId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_edgeIndex: pp->setEdgeIndex(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_edgeId: pp->setEdgeId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_srcId: pp->setSrcId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_dstId: pp->setDstId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_keyBytes: pp->setKeyBytes(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_requestTime: pp->setRequestTime(value.doubleValue()); break;
        case FIELD_productionStart: pp->setProductionStart(value.doubleValue()); break;
        case FIELD_productionFinish: pp->setProductionFinish(value.doubleValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'LinkCompletion'", field);
    }
}

const char *LinkCompletionDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr LinkCompletionDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    LinkCompletion *pp = omnetpp::fromAnyPtr<LinkCompletion>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void LinkCompletionDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    LinkCompletion *pp = omnetpp::fromAnyPtr<LinkCompletion>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'LinkCompletion'", field);
    }
}

Register_Class(CacheCommand)

CacheCommand::CacheCommand(const char *name, short kind) : ::omnetpp::cMessage(name, kind)
{
}

CacheCommand::CacheCommand(const CacheCommand& other) : ::omnetpp::cMessage(other)
{
    copy(other);
}

CacheCommand::~CacheCommand()
{
}

CacheCommand& CacheCommand::operator=(const CacheCommand& other)
{
    if (this == &other) return *this;
    ::omnetpp::cMessage::operator=(other);
    copy(other);
    return *this;
}

void CacheCommand::copy(const CacheCommand& other)
{
    this->taskId = other.taskId;
    this->edgeIndex = other.edgeIndex;
    this->edgeId = other.edgeId;
    this->keyBytes = other.keyBytes;
    this->release = other.release;
}

void CacheCommand::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::omnetpp::cMessage::parsimPack(b);
    doParsimPacking(b,this->taskId);
    doParsimPacking(b,this->edgeIndex);
    doParsimPacking(b,this->edgeId);
    doParsimPacking(b,this->keyBytes);
    doParsimPacking(b,this->release);
}

void CacheCommand::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::omnetpp::cMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->taskId);
    doParsimUnpacking(b,this->edgeIndex);
    doParsimUnpacking(b,this->edgeId);
    doParsimUnpacking(b,this->keyBytes);
    doParsimUnpacking(b,this->release);
}

int CacheCommand::getTaskId() const
{
    return this->taskId;
}

void CacheCommand::setTaskId(int taskId)
{
    this->taskId = taskId;
}

int CacheCommand::getEdgeIndex() const
{
    return this->edgeIndex;
}

void CacheCommand::setEdgeIndex(int edgeIndex)
{
    this->edgeIndex = edgeIndex;
}

int CacheCommand::getEdgeId() const
{
    return this->edgeId;
}

void CacheCommand::setEdgeId(int edgeId)
{
    this->edgeId = edgeId;
}

int CacheCommand::getKeyBytes() const
{
    return this->keyBytes;
}

void CacheCommand::setKeyBytes(int keyBytes)
{
    this->keyBytes = keyBytes;
}

bool CacheCommand::getRelease() const
{
    return this->release;
}

void CacheCommand::setRelease(bool release)
{
    this->release = release;
}

class CacheCommandDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_taskId,
        FIELD_edgeIndex,
        FIELD_edgeId,
        FIELD_keyBytes,
        FIELD_release,
    };
  public:
    CacheCommandDescriptor();
    virtual ~CacheCommandDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(CacheCommandDescriptor)

CacheCommandDescriptor::CacheCommandDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(qkdn_centr_sim::CacheCommand)), "omnetpp::cMessage")
{
    propertyNames = nullptr;
}

CacheCommandDescriptor::~CacheCommandDescriptor()
{
    delete[] propertyNames;
}

bool CacheCommandDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<CacheCommand *>(obj)!=nullptr;
}

const char **CacheCommandDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *CacheCommandDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int CacheCommandDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 5+base->getFieldCount() : 5;
}

unsigned int CacheCommandDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_taskId
        FD_ISEDITABLE,    // FIELD_edgeIndex
        FD_ISEDITABLE,    // FIELD_edgeId
        FD_ISEDITABLE,    // FIELD_keyBytes
        FD_ISEDITABLE,    // FIELD_release
    };
    return (field >= 0 && field < 5) ? fieldTypeFlags[field] : 0;
}

const char *CacheCommandDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "taskId",
        "edgeIndex",
        "edgeId",
        "keyBytes",
        "release",
    };
    return (field >= 0 && field < 5) ? fieldNames[field] : nullptr;
}

int CacheCommandDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "taskId") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "edgeIndex") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "edgeId") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "keyBytes") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "release") == 0) return baseIndex + 4;
    return base ? base->findField(fieldName) : -1;
}

const char *CacheCommandDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_taskId
        "int",    // FIELD_edgeIndex
        "int",    // FIELD_edgeId
        "int",    // FIELD_keyBytes
        "bool",    // FIELD_release
    };
    return (field >= 0 && field < 5) ? fieldTypeStrings[field] : nullptr;
}

const char **CacheCommandDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *CacheCommandDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int CacheCommandDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    CacheCommand *pp = omnetpp::fromAnyPtr<CacheCommand>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void CacheCommandDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    CacheCommand *pp = omnetpp::fromAnyPtr<CacheCommand>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'CacheCommand'", field);
    }
}

const char *CacheCommandDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    CacheCommand *pp = omnetpp::fromAnyPtr<CacheCommand>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string CacheCommandDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    CacheCommand *pp = omnetpp::fromAnyPtr<CacheCommand>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: return long2string(pp->getTaskId());
        case FIELD_edgeIndex: return long2string(pp->getEdgeIndex());
        case FIELD_edgeId: return long2string(pp->getEdgeId());
        case FIELD_keyBytes: return long2string(pp->getKeyBytes());
        case FIELD_release: return bool2string(pp->getRelease());
        default: return "";
    }
}

void CacheCommandDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    CacheCommand *pp = omnetpp::fromAnyPtr<CacheCommand>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: pp->setTaskId(string2long(value)); break;
        case FIELD_edgeIndex: pp->setEdgeIndex(string2long(value)); break;
        case FIELD_edgeId: pp->setEdgeId(string2long(value)); break;
        case FIELD_keyBytes: pp->setKeyBytes(string2long(value)); break;
        case FIELD_release: pp->setRelease(string2bool(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'CacheCommand'", field);
    }
}

omnetpp::cValue CacheCommandDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    CacheCommand *pp = omnetpp::fromAnyPtr<CacheCommand>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: return pp->getTaskId();
        case FIELD_edgeIndex: return pp->getEdgeIndex();
        case FIELD_edgeId: return pp->getEdgeId();
        case FIELD_keyBytes: return pp->getKeyBytes();
        case FIELD_release: return pp->getRelease();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'CacheCommand' as cValue -- field index out of range?", field);
    }
}

void CacheCommandDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    CacheCommand *pp = omnetpp::fromAnyPtr<CacheCommand>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: pp->setTaskId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_edgeIndex: pp->setEdgeIndex(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_edgeId: pp->setEdgeId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_keyBytes: pp->setKeyBytes(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_release: pp->setRelease(value.boolValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'CacheCommand'", field);
    }
}

const char *CacheCommandDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr CacheCommandDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    CacheCommand *pp = omnetpp::fromAnyPtr<CacheCommand>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void CacheCommandDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    CacheCommand *pp = omnetpp::fromAnyPtr<CacheCommand>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'CacheCommand'", field);
    }
}

}  // namespace qkdn_centr_sim

namespace omnetpp {

}  // namespace omnetpp

