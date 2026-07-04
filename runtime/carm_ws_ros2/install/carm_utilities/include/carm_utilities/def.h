
#pragma once

#define DEFINE_SMART_PTR(type)                          \
    using type##Ptr = std::shared_ptr<type>;            \
    using type##WeakPtr = std::weak_ptr<type>;          \
    using type##ConstPtr = std::shared_ptr<const type>; \
    using type##ConstWeakPtr = std::weak_ptr<const type>;

// define smart ptr with type declaration
#define DEFINE_SMART_PTR_DECLARATION(type)              \
    class type;                                         \
    using type##Ptr = std::shared_ptr<type>;            \
    using type##WeakPtr = std::weak_ptr<type>;          \
    using type##ConstPtr = std::shared_ptr<const type>; \
    using type##ConstWeakPtr = std::weak_ptr<const type>;

// define smart ptr in type scope
#define DEFINE_SMART_PTR_SCOPE(type)              \
    using Ptr = std::shared_ptr<type>;            \
    using WeakPtr = std::weak_ptr<type>;          \
    using ConstPtr = std::shared_ptr<const type>; \
    using ConstWeakPtr = std::weak_ptr<const type>;
