// Copyright René Ferdinand Rivera Morell
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying
// file LICENSE.txt or copy at http://www.boost.org/LICENSE_1_0.txt)

#ifndef LYRA_DETAIL_UTILS_HPP
#define LYRA_DETAIL_UTILS_HPP

namespace lyra { namespace detail {

template <char C, unsigned S = 2166136261>
struct fnv1a
{
	static constexpr unsigned value = (S * 16777619) ^ C;
};

template <char C0, char... Cn>
struct calc_name_key
{
	static constexpr unsigned value
		= fnv1a<C0, calc_name_key<Cn...>::value>::value;
};

template <char C0>
struct calc_name_key<C0>
{
	static constexpr unsigned value = fnv1a<C0>::value;
};

}} // namespace lyra::detail

#if defined(__cpp_lib_any)
#	include <any>
namespace lyra { namespace detail {
using any = std::any;
template <typename T>
T * any_value(any & a)
{
	return std::any_cast<T>(&a);
}
template <typename T>
const T * any_value(const any & a)
{
	return std::any_cast<const T>(&a);
}
}} // namespace lyra::detail
#else
#	include "any.hpp"
namespace lyra { namespace detail {
using any = libanyboost::any;
template <typename T>
T * any_value(any & a)
{
	return libanyboost::any_cast<T>(&a);
}
template <typename T>
const T * any_value(const any & a)
{
	return libanyboost::any_cast<const T>(&a);
}
}} // namespace lyra::detail
#endif

#endif
