#include <iostream>
#include <pybind11/embed.h>
namespace py = pybind11;

int main()
{
	py::scoped_interpreter guard{};
	auto sys = py::module_::import("sys");
	auto append = sys.attr("path").attr("append");
	append(R"(D:\YouTube\PythonCpp\pycalc-module)");

	auto calc = py::module_::import("calc");
	
	auto add = calc.attr("add");
	auto result1 = add(22, 7).cast<int>();
	std::cout << "add() result -> " << result1 << "\n";
	
	auto greet = calc.attr("greet");
	auto result3 = greet("Interop").cast<std::string>();
	std::cout << "greet() result -> " << result3 << "\n";
	
	return 0;
}


