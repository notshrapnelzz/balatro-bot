#pragma once
#include <map>
#include <string>
#include <typeindex>
#include <magic_enum/magic_enum.hpp>

std::map<std::type_index, std::string> enums_prefix;

template<typename T>
inline std::string to_string(T t) {
    auto bt_str = static_cast<std::string>(magic_enum::enum_name(t));
    int s = enums_prefix[std::type_index(typeid(T))].size();
    return bt_str.substr(s, bt_str.size() - s);
}

template<typename T>
inline T to_enum(std::string t) {
    return magic_enum::enum_cast<T>(enums_prefix[std::type_index(typeid(T))] + t).value();
}

