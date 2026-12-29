// Copyright René Ferdinand Rivera Morell
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying
// file LICENSE.txt or copy at http://www.boost.org/LICENSE_1_0.txt)

#ifndef LYRA_STDINFO_HPP
#define LYRA_STDINFO_HPP

#ifndef LYRA_LYRA_HPP
#include "lyra/lyra.hpp"
#endif

#include <array>
#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace lyra { namespace ext { namespace stdinfo {

/* tag::ext[]

[#lyra_ext_stdinfo]
= Extension: Standard Information

This is a Lyra extension that supports generating introspection information for
the arguments specified in a Lyra `cli` or `main` object. The specification
is a JSON object with the list of arguments in the Lyra definition. The
introspection information is available directly with the `generate` function.
Or from the convenient custom `--std-opts` option definition.

NOTE: This extension is not automatically included as part of the general
"`lyra/lyra.hpp`" header, nor the amalgamated single header.

*/ // end::ext[]

namespace detail {

struct visitor : lyra::parser::visitor
{
	template <typename Map>
	void set_cardinality_info(Map & result, std::size_t rmin, std::size_t rmax)
	{
		if (rmin == 0 && rmax == 1)
			result["required"] = false;
		else if (rmin == 1 && rmax == 1)
			result["required"] = true;
		else if (rmin < rmax)
			result["repeated"] = std::array<std::size_t, 2> { rmin, rmax };
	}

	template <typename Info, typename Map>
	void set_bound_info(Map & result, const Info & info)
	{
		if (!info.hint.empty())
		{
			result["name"] = info.hint.substr(0, info.hint.find_first_of(' '));
		}
		result["description"] = info.description;
		set_cardinality_info(
			result, info.min_cardinality, info.max_cardinality);
		if (info.value_type_hash_code == lyra::detail::hash_code<std::string>())
			result["value"] = std::string("string");
		else if (info.value_type_hash_code == lyra::detail::hash_code<bool>())
			result["value"] = std::string("boolean");
		else if (info.value_type_hash_code == lyra::detail::hash_code<int>())
			result["value"] = std::string("number");
	}

	using info_t = std::unordered_map<std::string, lyra::detail::any>;

	lyra::detail::any eval(
		const parser & context, lyra::detail::any && value) override
	{
		info_t info_r;
		switch (context.id())
		{
			case arg::id_v:
			{
				set_bound_info(
					info_r, static_cast<const arg &>(context).get_info());
			}
			break;

			case opt::id_v:
			case help::id_v:
			{
				// Leaf node for option argument.
				auto info = static_cast<const opt &>(context).get_info();
				std::string name = info.hint;
				if (name.empty())
				{
					for (auto & n : info.names)
						if (n[1] == '-')
						{
							name = n.substr(2);
							break;
						}
				}
				if (name.empty())
				{
					if (info.names[0][1] == '-')
						name = info.names[0].substr(2);
					else if (info.names[0][0] == '-')
						name = info.names[0].substr(1);
					else
						name = info.names[0];
				}
				name = name.substr(0, name.find_first_of(' '));
				info_r["name"] = name;
				info_r["option"] = info.names;
				set_bound_info(info_r, info);
			}
			break;

			case literal::id_v:
			{
				auto info = static_cast<const literal &>(context).get_info();
				info_r["name"] = info.hint;
				info_r["description"] = info.description;
			}
			break;

			case group::id_v:
			{
				auto info = static_cast<const group &>(context).get_info();
				set_cardinality_info(
					info_r, info.min_cardinality, info.max_cardinality);
				std::vector<lyra::detail::any> arguments;
				if (auto args_value = group::visit_value(value))
				{
					for (auto & a : *args_value) arguments.push_back(a);
				}
				info_r["arguments"] = arguments;
			}
			break;

			case command::id_v:
			{
				auto info = static_cast<const command &>(context).get_info();
				set_cardinality_info(
					info_r, info.min_cardinality, info.max_cardinality);
				if (auto args_value = command::visit_value(value))
				{
					auto & name_a = std::get<0>(*args_value); // literal
					auto & rest_a = std::get<1>(*args_value); // group
					auto name_i = lyra::detail::any_value<info_t>(name_a);
					auto rest_i = lyra::detail::any_value<info_t>(rest_a);
					info_r["command"] = name_i->at("name");
					info_r["description"] = name_i->at("description");
					info_r["arguments"] = rest_i->at("arguments");
				}
			}
			break;

			case cli::id_v:
			case main::id_v:
			{
				// "cli" is the top node, we can now compose the final info.
				std::string stdinfo
					= R"({"$schema":"std_opts-1.0.0.json","version":"1",)";
				// The arguments.
				stdinfo += "\"arguments\":[";
				if (auto args_value = cli::visit_value(value))
				{
					bool rest = false;
					for (auto & a : *args_value)
					{
						if (rest) stdinfo += ',';
						rest = true;
						gen_json(stdinfo, a);
					}
				}
				stdinfo += "]}";
				return stdinfo;
			}
			break;

			default: break;
		}
		return info_r;
	}

	void gen_json(std::string & s, const lyra::detail::any & a)
	{
		if (auto i = lyra::detail::any_value<info_t>(a))
		{
			bool rest = false;
			s += '{';
			for (auto & kv : *i)
			{
				if (rest) s += ',';
				rest = true;
				s += "\"" + std::get<0>(kv) + "\":";
				gen_json(s, std::get<1>(kv));
			}
			s += '}';
		}
		else if (auto i = lyra::detail::any_value<std::string>(a))
			s += "\"" + *i + "\"";
		else if (auto i = lyra::detail::any_value<bool>(a))
			s += (*i ? "true" : "false");
		else if (auto i
			= lyra::detail::any_value<std::array<std::size_t, 2>>(a))
			s += "[" + std::to_string((*i)[0]) + "," + std::to_string((*i)[1])
				+ "]";
		else if (auto i
			= lyra::detail::any_value<std::vector<lyra::detail::any>>(a))
		{
			bool rest = false;
			s += '[';
			for (auto & v : *i)
			{
				if (rest) s += ',';
				rest = true;
				gen_json(s, v);
			}
			s += ']';
		}
		else if (auto i = lyra::detail::any_value<std::vector<std::string>>(a))
		{
			bool rest = false;
			s += '[';
			for (auto & v : *i)
			{
				if (rest) s += ',';
				rest = true;
				s += "\"" + v + "\"";
			}
			s += ']';
		}
	}
};
} // namespace detail

/* tag::ext[]

[#lyra_ext_stdinfo_generate]
== `lyra::ext::stdinfo::generate`

[source]
----
template <typename Parser>
std::string lyra::ext::stdinfo::generate(Parser & p)
----

Constructs a JSON representation of the given parser `top` and returns it.

*/ // end::ext[]
template <typename Parser>
std::string generate(Parser & top)
{
	std::string result;
	detail::visitor v;
	auto visit_val = top.visit(v);
	if (auto info_val = lyra::detail::any_value<std::string>(visit_val))
		result += *info_val;
	return result;
}

/* tag::ext[]

[#lyra_ext_stdinfo_opts]
== `lyra::ext::stdinfo::opts`

Constructs a JSON representation when the `--std-opts [file]` option is given.
The resulting JSON is stored in the `json` string reference. And if there is an
indicated file, that is given in the `file` string reference. The file can be
"`-`" to indicated the standard output. This option does not write out the
resulting JSON. It is up to the user code to manage that output.

To observe the stdinfo protocol you would either write the JSON to the console
if "`-`" is the file, or write it to the given file. Construction of this `opts`
object needs to know the top parser to properly generate the JSON:

[source]
----
template <typename Parser>
lyra::ext::stdinfo::opts(std::string & json, std::string & file, Parser & top)
----

*/ // end::ext[]
class opts : public opt
{
	public:
	template <typename Parser>
	opts(std::string & json, std::string & file, Parser & top)
		: opt(
			  [&](const std::string & v) {
				  json = generate(top);
				  file = v.empty() ? "-" : v;
			  },
			  "file")
	{
		this->help("Display information for accepted options and arguments.")
			.optional()
			.name("--std-opts")
			.flag([&](bool f) {
				if (f && file.empty())
				{
					json = generate(top);
					file = "-";
				}
			});
	}

	std::unique_ptr<parser> clone() const override
	{
		return make_clone<opts>(this);
	}
};

}}} // namespace lyra::ext::stdinfo

#endif
