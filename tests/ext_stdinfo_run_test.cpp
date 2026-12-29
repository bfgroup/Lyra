/*
Copyright René Ferdinand Rivera Morell
Distributed under the Boost Software License, Version 1.0.
(See accompanying file LICENSE.txt or copy at
http://www.boost.org/LICENSE_1_0.txt)
*/

#include "mini_test.hpp"

#include "lyra/ext/stdinfo.hpp"
#include "lyra/lyra.hpp"

#include <vector>

int main()
{
	using namespace lyra;
	bfg::mini_test::scope test;

	struct Config
	{
		bool show_help = false;
		int seed = 0;
		std::string name;
		std::vector<std::string> tests;
		bool flag = false;
		double value = 0;
		int choice = 5;
		std::string color = "red";
	};

	int j = 0;
	std::cout << "=== " << (j++) << "\n";
	{
		Config config;
		auto cli = lyra::cli { };
		cli |= help(config.show_help);
		cli |= opt(config.seed, "seed")["--rng-seed"]["-r"](
			"set a specific seed for random numbers");
		cli |= opt(config.name, "name")["-n"]["--name"]("the name to use");
		cli |= opt(config.flag)["-f"]["--flag"]("a flag to set");
		cli |= opt([&](double value) { config.value = value; },
			"number")["-d"]["--double"]("just some number");
		cli |= opt(config.choice, "1-10")["-c"]["--choice"](
			"A choice from 1 to 10.")
				   .choices([](int value) -> bool {
					   return 1 <= value && value <= 10;
				   });
		cli |= opt(config.color, "color")
				   .name("-k")
				   .name("--color")
				   .help("A primary color.")
				   .choices("red", "green", "blue");
		cli |= arg(config.tests, "test name|tags|pattern")(
			"which test or tests to use");

		auto stdinfo = lyra::ext::stdinfo::generate(cli);
		std::cout << stdinfo << "\n";
	}
	std::cout << "=== " << (j++) << "\n";
	{
		bool a = false;
		bool b = false;
		bool c = false;
		bool d = false;
		auto cli = lyra::cli()
			| command("one")
				  .add_argument(opt(a, "a").name("--a").optional())
				  .add_argument(opt(b, "b").name("--b").optional())
			| command("two")
				  .add_argument(opt(c, "c").name("--c").optional())
				  .add_argument(opt(d, "d").name("--d").optional());

		auto stdinfo = lyra::ext::stdinfo::generate(cli);
		std::cout << stdinfo << "\n";
	}
	std::cout << "=== " << (j++) << "\n";
	{
		int verbose = 0;
		auto m = lyra::main()(lyra::opt([&](bool) { verbose += 1; }) // <2>
				["-v"]
					.cardinality(0, 5));

		auto stdinfo = lyra::ext::stdinfo::generate(m);
		std::cout << stdinfo << "\n";
	}
	std::cout << "=== " << (j++) << "\n";
	{
		bool get_help = false;
		auto cli = lyra::cli();
		float aspect = 4.0f / 3.0f;
		cli.add_argument(lyra::help(get_help));
		cli.add_argument(lyra::opt(aspect, "aspect") // <1>
				.name("--aspect")
				.help("Full-screen aspect ratio window."));

		auto stdinfo = lyra::ext::stdinfo::generate(cli);
		std::cout << stdinfo << "\n";
	}
	std::cout << "=== " << (j++) << "\n";
	{
		Config config;
		auto cli = lyra::cli { };
		cli |= help(config.show_help);
		cli |= opt(config.seed, "seed")["--rng-seed"]["-r"](
			"set a specific seed for random numbers");
		cli |= opt(config.name, "name")["-n"]["--name"]("the name to use");
		cli |= opt(config.flag)["-f"]["--flag"]("a flag to set");
		cli |= opt([&](double value) { config.value = value; },
			"number")["-d"]["--double"]("just some number");
		cli |= opt(config.choice, "1-10")["-c"]["--choice"](
			"A choice from 1 to 10.")
				   .choices([](int value) -> bool {
					   return 1 <= value && value <= 10;
				   });
		cli |= opt(config.color, "color")
				   .name("-k")
				   .name("--color")
				   .help("A primary color.")
				   .choices("red", "green", "blue");
		std::string std_opts_json;
		std::string std_opts_file;
		cli |= lyra::ext::stdinfo::opts(std_opts_json, std_opts_file, cli);
		cli |= arg(config.tests, "test name|tags|pattern")(
			"which test or tests to use");
		std::cout << "--- [help]\n" << cli << "\n---\n";
		auto result = cli.parse({ "test_app", "--std-opts=out.json" });
		if (!result)
			std::cout << "---\n" << result.message() << "\n---\n";
		else
			std::cout << std_opts_json << "\n";
		;
		test(REQUIRE(result));
	}
	std::cout << "=== " << (j++) << "\n";
	{
		Config config;
		auto cli = lyra::cli { };
		cli |= help(config.show_help);
		cli |= opt(config.seed, "seed")["--rng-seed"]["-r"](
			"set a specific seed for random numbers");
		cli |= opt(config.name, "name")["-n"]["--name"]("the name to use");
		cli |= opt(config.flag)["-f"]["--flag"]("a flag to set");
		cli |= opt([&](double value) { config.value = value; },
			"number")["-d"]["--double"]("just some number");
		cli |= opt(config.choice, "1-10")["-c"]["--choice"](
			"A choice from 1 to 10.")
				   .choices([](int value) -> bool {
					   return 1 <= value && value <= 10;
				   });
		cli |= opt(config.color, "color")
				   .name("-k")
				   .name("--color")
				   .help("A primary color.")
				   .choices("red", "green", "blue");
		std::string std_opts_json;
		std::string std_opts_file;
		cli |= lyra::ext::stdinfo::opts(std_opts_json, std_opts_file, cli);
		cli |= arg(config.tests, "test name|tags|pattern")(
			"which test or tests to use");
		std::cout << "--- [help]\n" << cli << "\n---\n";
		auto result = cli.parse({ "test_app", "--std-opts" });
		if (!result)
			std::cout << "---\n" << result.message() << "\n---\n";
		else
			std::cout << std_opts_json << "\n";
		;
		test(REQUIRE(result));
	}
	std::cout << "=== " << (j++) << "\n";

	return test;
}
