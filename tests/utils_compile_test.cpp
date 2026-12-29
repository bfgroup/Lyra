/*
Copyright René Ferdinand Rivera Morell
Distributed under the Boost Software License, Version 1.0.
(See accompanying file LICENSE.txt or copy at
http://www.boost.org/LICENSE_1_0.txt)
*/

#include <lyra/detail/utils.hpp>

int main()
{
	static_assert(lyra::detail::calc_name_key<'a', 'b', 'c'>::value
			!= lyra::detail::calc_name_key<'d', 'e', 'f'>::value,
		"");
	static_assert(lyra::detail::calc_name_key<'a', 'b', 'c'>::value
			== lyra::detail::calc_name_key<'a', 'b', 'c'>::value,
		"");
	static_assert(lyra::detail::calc_name_key<'a', 'b', 'c'>::value
			!= lyra::detail::calc_name_key<'c', 'b', 'a'>::value,
		"");
	static_assert(lyra::detail::calc_name_key<'p'>::value
			!= lyra::detail::calc_name_key<'a'>::value,
		"");
	static_assert(lyra::detail::calc_name_key<'p'>::value
			== lyra::detail::calc_name_key<'p'>::value,
		"");
}
