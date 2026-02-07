/**
 * @file      hs_json.hpp
 * @brief     JSON 模块头文件
 * @author    huenrong (sgyhy1028@outlook.com)
 * @date      2026-02-07 15:26:20
 *
 * @copyright Copyright (c) 2026 huenrong
 *
 */

#pragma once
#include <iostream>
#include <type_traits>
#include <limits>
#include <string>

#include "json.hpp"

namespace hs_json
{
    // 该命名空间内的函数模板，外部不要直接使用，请使用 hs_json::parse() 等函数
    namespace detail
    {
        /**
         * @brief 安全解析 JSON 字符串模板
         *
         * @note 外部不要直接使用该模板，请使用 parse() 函数
         *
         * @param[in]  input_str  : 待解析的 JSON 字符串
         * @param[out] output_json: 解析得到的 JSON 对象
         *
         * @return 0 : 成功
         * @return <0: 失败
         */
        template <typename JsonT>
        inline int parse_impl(const std::string &input_str, JsonT &output_json)
        {
            static_assert(std::is_same<JsonT, nlohmann::json>::value ||
                              std::is_same<JsonT, nlohmann::ordered_json>::value,
                          "JsonT must be nlohmann::json or nlohmann::ordered_json");

            auto json_tmp = JsonT::parse(input_str, nullptr, false);
            if (json_tmp.is_discarded())
            {
                return -1;
            }

            output_json = std::move(json_tmp);

            return 0;
        }

        /**
         * @brief 从 JSON 对象中安全获取指定键的对象模板
         *
         * @note 外部不要直接使用该模板，请使用 get_object() 函数
         *
         * @param[in]  object: JSON 对象
         * @param[in]  key   : 待获取值的键
         * @param[out] value : 获取到的对象
         *
         * @return 0 : 成功
         * @return <0: 失败
         */
        template <typename JsonT>
        inline int get_object_impl(const nlohmann::json &object, const std::string &key, JsonT &value)
        {
            static_assert(std::is_same<JsonT, nlohmann::json>::value ||
                              std::is_same<JsonT, nlohmann::ordered_json>::value,
                          "JsonT must be nlohmann::json or nlohmann::ordered_json");

            auto item = object.find(key);
            if (item == object.end())
            {
                return -1;
            }

            value = *item;

            return 0;
        }

        /**
         * @brief 从 JSON 对象中安全获取指定键的整型值模板
         *
         * @note 1. 外部不要直接使用该模板，请使用 get_value() 函数
         *       2. 浮点数将直接截断转换为整数
         *       3. 字符串将尝试转换为整数
         *       4. 如果 JSON 中的数值超出目标类型范围，会发生截断或溢出
         *
         * @param[in]  object: JSON 对象
         * @param[in]  key   : 待获取值的键
         * @param[out] value : 获取到的整型值
         *
         * @return 0 : 成功
         * @return <0: 失败
         */
        template <typename T>
        inline int get_integer(const nlohmann::json &object, const std::string &key, T &value)
        {
            static_assert(std::is_integral<T>::value, "T must be integral");

            auto item = object.find(key);
            if (item == object.end())
            {
                return -1;
            }
            const auto &value_tmp = *item;

            switch (value_tmp.type())
            {
            case nlohmann::json::value_t::number_integer:
            case nlohmann::json::value_t::number_unsigned:
            {
                value = static_cast<T>(value_tmp.get<uint64_t>());

                return 0;
            }

            case nlohmann::json::value_t::number_float:
            {
                value = static_cast<T>(value_tmp.get<double>());

                return 0;
            }

            case nlohmann::json::value_t::string:
            {
                try
                {
                    value = static_cast<T>(std::stoll(value_tmp.get<std::string>()));

                    return 0;
                }
                catch (...)
                {
                    return -2;
                }
            }

            default:
            {
                return -3;
            }
            }
        }
    }

    /**
     * @brief 安全解析 JSON 字符串
     *
     * @param[in]  input_str  : 待解析的 JSON 字符串
     * @param[out] output_json: 解析得到的 JSON 对象（无序对象）
     *
     * @return 0 : 成功
     * @return <0: 失败
     */
    inline int parse(const std::string &input_str, nlohmann::json &output_json)
    {
        return detail::parse_impl(input_str, output_json);
    }

    /**
     * @brief 安全解析 JSON 字符串
     *
     * @param[in]  input_str  : 待解析的 JSON 字符串
     * @param[out] output_json: 解析得到的 JSON 对象（有序对象）
     *
     * @return 0 : 成功
     * @return <0: 失败
     */
    inline int parse(const std::string &input_str, nlohmann::ordered_json &output_json)
    {
        return detail::parse_impl(input_str, output_json);
    }

    /**
     * @brief 从 JSON 对象中安全获取指定键的值
     *
     * @param[in]  object: JSON 对象
     * @param[in]  key   : 待获取值的键
     * @param[out] value : 获取到的值
     *
     * @return 0 : 成功
     * @return <0: 失败
     */
    inline int get_value(const nlohmann::json &object, const std::string &key, nlohmann::json &value)
    {
        return detail::get_object_impl(object, key, value);
    }

    /**
     * @brief 从 JSON 对象中安全获取指定键的值
     *
     * @param[in]  object: JSON 对象
     * @param[in]  key   : 待获取值的键
     * @param[out] value : 获取到的值
     *
     * @return 0 : 成功
     * @return <0: 失败
     */
    inline int get_value(const nlohmann::json &object, const std::string &key, nlohmann::ordered_json &value)
    {
        return detail::get_object_impl(object, key, value);
    }

    /**
     * @brief 从 JSON 对象中安全获取指定键的值
     *
     * @note 1. 浮点数将直接截断转换为整数
     *       2. 字符串将尝试转换为整数
     *       3. 如果 JSON 中的数值超出目标类型范围，会发生截断或溢出
     *
     * @param[in]  object: JSON 对象
     * @param[in]  key   : 待获取值的键
     * @param[out] value : 获取到的值
     *
     * @return 0 : 成功
     * @return <0: 失败
     */
    inline int get_value(const nlohmann::json &object, const std::string &key, uint8_t &value)
    {
        return detail::get_integer(object, key, value);
    }

    /**
     * @brief 从 JSON 对象中安全获取指定键的值
     *
     * @note 1. 浮点数将直接截断转换为整数
     *       2. 字符串将尝试转换为整数
     *       3. 如果 JSON 中的数值超出目标类型范围，会发生截断或溢出
     *
     * @param[in]  object: JSON 对象
     * @param[in]  key   : 待获取值的键
     * @param[out] value : 获取到的值
     *
     * @return 0 : 成功
     * @return <0: 失败
     */
    inline int get_value(const nlohmann::json &object, const std::string &key, uint16_t &value)
    {
        return detail::get_integer(object, key, value);
    }

    /**
     * @brief 从 JSON 对象中安全获取指定键的值
     *
     * @note 1. 浮点数将直接截断转换为整数
     *       2. 字符串将尝试转换为整数
     *       3. 如果 JSON 中的数值超出目标类型范围，会发生截断或溢出
     *
     * @param[in]  object: JSON 对象
     * @param[in]  key   : 待获取值的键
     * @param[out] value : 获取到的值
     *
     * @return 0 : 成功
     * @return <0: 失败
     */
    inline int get_value(const nlohmann::json &object, const std::string &key, uint32_t &value)
    {
        return detail::get_integer(object, key, value);
    }

    /**
     * @brief 从 JSON 对象中安全获取指定键的值
     *
     * @note 1. 浮点数将直接截断转换为整数
     *       2. 字符串将尝试转换为整数
     *       3. 如果 JSON 中的数值超出目标类型范围，会发生截断或溢出
     *
     * @param[in]  object: JSON 对象
     * @param[in]  key   : 待获取值的键
     * @param[out] value : 获取到的值
     *
     * @return 0 : 成功
     * @return <0: 失败
     */
    inline int get_value(const nlohmann::json &object, const std::string &key, uint64_t &value)
    {
        return detail::get_integer(object, key, value);
    }

    /**
     * @brief 从 JSON 对象中安全获取指定键的值
     *
     * @note 1. 浮点数将直接截断转换为整数
     *       2. 字符串将尝试转换为整数
     *       3. 如果 JSON 中的数值超出目标类型范围，会发生截断或溢出
     *
     * @param[in]  object: JSON 对象
     * @param[in]  key   : 待获取值的键
     * @param[out] value : 获取到的值
     *
     * @return 0 : 成功
     * @return <0: 失败
     */
    inline int get_value(const nlohmann::json &object, const std::string &key, int &value)
    {
        return detail::get_integer(object, key, value);
    }

    /**
     * @brief 从 JSON 对象中安全获取指定键的值
     *
     * @note 字符串将尝试转换为浮点数
     *
     * @param[in]  object: JSON 对象
     * @param[in]  key   : 待获取值的键
     * @param[out] value : 获取到的值
     *
     * @return 0 : 成功
     * @return <0: 失败
     */
    inline int get_value(const nlohmann::json &object, const std::string &key, double &value)
    {
        auto item = object.find(key);
        if (item == object.end())
        {
            return -1;
        }
        const auto &value_tmp = *item;

        switch (value_tmp.type())
        {
        case nlohmann::json::value_t::number_integer:
        case nlohmann::json::value_t::number_unsigned:
        case nlohmann::json::value_t::number_float:
        {
            value = value_tmp.get<double>();

            return 0;
        }

        case nlohmann::json::value_t::string:
        {
            try
            {
                value = std::stod(value_tmp.get<std::string>());

                return 0;
            }
            catch (...)
            {
                return -2;
            }
        }

        default:
        {
            return -3;
        }
        }
    }

    /**
     * @brief 从 JSON 对象中安全获取指定键的值
     *
     * @note 1. 非 0 整数转换为 true，0 转换为 false
     *       2. 字符串 "True"/"true"/"1" 转换为 true，字符串 "False"/"false"/"0" 转换为 false
     *
     * @param[in]  object: JSON 对象
     * @param[in]  key   : 待获取值的键
     * @param[out] value : 获取到的值
     *
     * @return 0 : 成功
     * @return <0: 失败
     */
    inline int get_value(const nlohmann::json &object, const std::string &key, bool &value)
    {
        auto item = object.find(key);
        if (item == object.end())
        {
            return -1;
        }
        const auto &value_tmp = *item;

        switch (value_tmp.type())
        {
        case nlohmann::json::value_t::boolean:
        {
            value = value_tmp.get<bool>();

            return 0;
        }

        case nlohmann::json::value_t::number_integer:
        case nlohmann::json::value_t::number_unsigned:
        {
            value = value_tmp.get<int>() != 0;

            return 0;
        }

        case nlohmann::json::value_t::string:
        {
            const std::string &tmp = value_tmp.get_ref<const std::string &>();
            if ((tmp == "True") || (tmp == "true") || (tmp == "1"))
            {
                value = true;

                return 0;
            }

            if ((tmp == "False") || (tmp == "false") || (tmp == "0"))
            {
                value = false;

                return 0;
            }

            return -2;
        }

        default:
        {
            return -3;
        }
        }
    }

    /**
     * @brief 从 JSON 对象中安全获取指定键的值
     *
     * @note 非字符串类型将转换为字符串
     *
     * @param[in]  object: JSON 对象
     * @param[in]  key   : 待获取值的键
     * @param[out] value : 获取到的值
     *
     * @return 0 : 成功
     * @return <0: 失败
     */
    inline int get_value(const nlohmann::json &object, const std::string &key, std::string &value)
    {
        auto item = object.find(key);
        if (item == object.end())
        {
            return -1;
        }
        const auto &value_tmp = *item;

        switch (value_tmp.type())
        {
        case nlohmann::json::value_t::string:
        {
            value = value_tmp.get<std::string>();

            return 0;
        }

        case nlohmann::json::value_t::boolean:
        case nlohmann::json::value_t::number_integer:
        case nlohmann::json::value_t::number_unsigned:
        case nlohmann::json::value_t::number_float:
        {
            value = value_tmp.dump();

            return 0;
        }

        default:
        {
            return -2;
        }
        }
    }
}
