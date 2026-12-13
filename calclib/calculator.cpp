#include "pch.h"
#include <iostream>
#include <string>
#include "pybind11/pybind11.h"

int add(int a, int b) {
	return a + b;
}

int subtract(int a, int b) {
	return a - b;
}

std::string greet(std::string user) {
	return "Hello, " + user;
}

PYBIND11_MODULE(calclib, m) {
	m.def("add", &add);
	m.def("subtract", &subtract);
	m.def("greet", &greet);
}
