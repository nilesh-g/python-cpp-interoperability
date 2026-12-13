# Python C++ Interoperability
Connecting Python and C++ applications

## Video Tutorial
- https://youtu.be/vcGF90aX2ro

## Agenda
- Python C++ interoperability
- Motivation
- Use cases
- Integration approaches
- Pybind11
- Required setup
- Environment:
  - Windows
  - Microsoft Visual Studio 2026,
  - MSBuild (no Cmake)
  - Python 3.10
- Live Demos
  - Python to C++
  - C++ to Python

## What Is Interoperability?
- Interoperability enables software components written in different languages to communicate and use each other's functionality
- Python and C++ can work together within the same application

### Python strengths
- Simple syntax and rapid development
- Rich ecosystem and libraries
- Automation, AI, data science, and application logic

### C++ strengths
- High performance and low-level memory control
- Hardware-oriented programming
- Efficient computational algorithms

**Key idea:** use the strengths of both languages instead of choosing only one

## Why Combine Python and C++?

### Rapid Development
- Use Python for application logic and workflows
- Use C++ where performance matters

### Performance Optimization
- Implement computationally intensive operations in C++
- Keep the rest of the application in Python

### Code Reuse
- Reuse existing C++ libraries and components
- Avoid rewriting proven functionality

### Extensibility
- Add Python scripting capabilities to C++ applications

### Ecosystem Integration
- Combine Python's AI, machine learning, and data science ecosystem with native C++ components

**NOTE:** C++ integration is not automatically faster; consider optimized Python libraries and communication overhead

## Typical Use Cases
- Image Processing: Python workflow with C++ image algorithms
- Scientific Computing: mathematical simulations and numerical calculations
- AI / Machine Learning: Python workflows with specialized C++ computation
- Financial Applications: Python analytics with C++ computational components
- Game Development: C++ game engine with Python scripting
- Legacy Software: Enable python plugins in C++ based application

### Common architecture:
- Python manages the application workflow
- C++ handles selected native functionality

## Possible Integration Approaches
- Python C API: low-level Python integration from C/C++
- CFFI: interface between Python and native C code
- SWIG: generate wrapper code for C/C++ interfaces
- Cython: build Python extensions with C-level capabilities
- Pybind11: expose modern C++ functions and classes to Python; embed Python in C++

**Pybind11 provides a convenient, modern C++ interface for Python interoperability**

## What Is Pybind11?
- Pybind11 is a lightweight C++ library
- Primarily header-only and uses the Python C API internally
- It simplifies communication between Python and C++
- Can expose C++ functions, classes and objects, constructors and methods, enumerations and exceptions, smart pointers, and supported data types
- Why use it: expose C++ functionality without manually handling every low-level Python C API detail

**Pybind11 is an interoperability library, not a replacement for either language**

## Required Setup

### Visual Studio 2026
- Desktop Development with C++ workload
- MSVC C++ compiler, MSBuild, and Windows SDK

### CPython installation
- Compatible Python installation with development headers, import library, and runtime DLLs

### Pybind11
- Install using pip, obtain headers, and make headers available to the C++ project
    ```bash
    > pip install pybind
    > python -m pybind11 --includes
    ```
- Compatible architecture: match Python and C++ project architectures, for example Python x64 with Visual Studio x64

## Python → C++ Using Pybind11

- Python is the primary application environment
- C++ provides selected native functionality
- Pybind11 exposes C++ functionality as a Python module (.pyd)
- Python imports and calls the exposed functions and classes

### Steps
1. Write C++ functionality
2. Create Pybind11 bindings
3. Compile into a native Python extension (.pyd)
4. Python imports the compiled module
5. Pybind11 converts function arguments
6. The C++ function executes and returns a result
7. Pybind11 converts the return value into a Python object

NOTE: Python and C++ execute as their respective languages; Pybind11 provides the communication bridge

## Exposing C++ Functions to Python
- PYBIND11_MODULE defines the Python extension module and registers its interface
- m.def() registers a C++ function with the Python module
- Conceptual example: C++ add function with two integer parameters and an integer return value
- Python imports the module, accesses add, passes two integers, and receives a Python integer result
- Naming rule: the Pybind11 module name must match the extension filename without the extension
- On Windows, the compiled Python extension generally uses the .pyd extension

## Exposing C++ Classes to Python
- Pybind11 can expose complete C++ classes, not just individual functions
- py::class_ registers instance members, static methods & inheritance relationships
- After exposure, Python can create an C++ class object, call registered methods, and access exposed properties

## Python-C++ Data Conversion
- Common conversions: int → int, std::string → str, std::vector → list with STL conversion support
- Some conversions copy data; large structures require careful memory and performance consideration

## Visual Studio: Python → C++ Project
- Project type: C++ Dynamic Link Library
- Create a C++ DLL project in Visual Studio
- Add the C++ implementation files
- Add Pybind11 module registration code
- Configure Python and Pybind11 header availability
- Configure the Python import library for linking
- Set the output extension to .pyd
- Ensure the output filename matches the module name
- Build the project
    - Expected output: my_module.pyd
- Place compiled extension where Python can locate it, ensure runtime deps are available, import the module, and call exposed functions and classes

NOTE: a normal Windows DLL is not automatically a valid Python extension

## C++ → Python Using Pybind11
- C++ is the main application
- Python runs inside the C++ application as an embedded interpreter
- C++ can execute Python code and call Python functions
- Python can provide scripting and extensibility
- Typical example: a C++ desktop application allows users to write Python scripts to customize behavior

NOTE: the C++ application remains the main process; Python runs as an embedded component

## Embedding the Python Interpreter
- Pybind11 provides pybind11/embed.h for embedding the Python interpreter
- py::scoped_interpreter initializes Python when created, keeps it available during its lifetime, and shuts it down when destroyed
- This follows the C++ RAII pattern: Resource Acquisition Is Initialization
- Lifecycle rule: initialize Python before using Python functionality
- Do not access Python objects after interpreter shutdown
- Ensure Python objects do not outlive the interpreter they depend on

## Calling Python Functions from C++
- Example: Python file calc.py contains a function named add

### Steps
1. Initialize the embedded Python interpreter
2. Import the Python module
3. Access the required Python function
4. Pass arguments to the function
5. Execute the function
6. Convert the returned Python object into a C++ type

- Key APIs: py::module_::import(), attr(), function call operator, and cast()

NOTE: C++ can use Python functionality almost like calling another library

## Visual Studio: C++ → Python Project
- Project type: C++ Console Application
- Create a standard C++ Console Application
- Include pybind11/embed.h
- Configure Pybind11 header availability
- Configure Python development headers
- Add the matching Python import library
- Ensure the matching Python runtime DLL is available

Output: Normal C++ executable that starts the embedded interpreter, executes scripts, calls Python functions, and receives results back in C++

Standard Visual Studio MSBuild project is sufficient (You may explore CMake)

## Global Interpreter Lock (GIL)
- In traditional GIL-enabled CPython builds, it coordinates access to interpreter state and Python objects
- When Python calls a Pybind11 C++ function, the GIL is normally held during the call
- A long-running C++ computation may affect other Python threads
- py::gil_scoped_release temporarily releases the GIL for C++ work that does not access Python objects
- The GIL must be reacquired before accessing Python objects again

NOTE: Ensure C++ operations are thread-safe, never access Python objects without appropriate GIL management.

## Visual Studio: Important Config Considerations
- Architecture: match Python and C++ architecture, for example x64
- C++ Standard: use C++17 or C++20
- Python Version: match headers, import library, and runtime
- Module Naming: match Pybind11 module name and .pyd filename
- Runtime: ensure dependent Python DLLs are available
- Debug Build: check availability of compatible Python debug libraries

**Recommendation**: Get a basic example working before integrating complex classes or large data structures

## Important Pitfalls and Best Practices
* Architecture Mismatch
    - Python x64 and extension x86 may cause import failure
* Python Version Mismatch
    - Build against the intended Python installation
* Incorrect Module Naming
    - Ensure the module declaration and output filename match
* Memory Ownership
    - Manage object lifetime carefully, avoid returning pointers to destroyed objects, and consider smart pointers and ownership policies
* Unnecessary Data Copying
    - Large conversions can affect performance; consider suitable buffer/NumPy for large numerical datasets
* Incorrect GIL Management
    - Handle Python access carefully in multithreaded applications
* Deployment Issues
    - Include required runtime dependencies and test the extension on a clean target environment

**Best practice**: keep the interface between Python and C++ simple, explicit, and well-defined

## Summary: Key Concepts
- Interoperability: Python and C++ can work together in one application
- Why combine: performance, code reuse, rapid development, extensibility, and ecosystem integration
- Approaches: Python C API, ctypes, CFFI, SWIG, Cython, and Pybind11
- Pybind11: lightweight header-only C++ library; exposes C++ functionality to Python; supports interpreter embedding
- Two directions: Python → C++ builds and imports a native extension module; C++ → Python embeds the interpreter and executes Python code
- Environment: Visual Studio 2026, MSVC/MSBuild, CPython development files, Pybind11 headers, no CMake required

## Final words
- Python for productivity
- C++ for native performance and control
- Pybind11 for interoperability
- Python + C++ = combined strengths

## Thank You!
- Let's Connect!
    - https://www.linkedin.com/in/nilesh-g/ (https://www.linkedin.com/in/nilesh-g)
    - https://www.youtube.com/@ghulenilesh

