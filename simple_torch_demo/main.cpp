#include <iostream>
#include <pybind11/embed.h>

namespace py = pybind11;

int main() {
    // Start Python interpreter
    py::scoped_interpreter guard{};

    // Ensure current directory is in PYTHONPATH
    py::module_ sys = py::module_::import("sys");
    sys.attr("path").attr("insert")(0, ".");

    // Import Python module
    py::module_ torch_demo = py::module_::import("torch_demo");

    // Call Python function that uses PyTorch
    double result =
        torch_demo.attr("torch_add_and_mean")(3.0, 5.0)
                  .cast<double>();

    std::cout << "Result from PyTorch: " << result << std::endl;
    return 0;
}

/*
cl /EHsc main.cpp ^
 /I "C:\Users\USER\AppData\Local\Programs\Python\Python39\include" ^
 /I "C:\Users\USER\AppData\Local\Programs\Python\Python39\Lib\site-packages\pybind11\include" ^
 /link /LIBPATH:"C:\Users\USER\AppData\Local\Programs\Python\Python39\libs" python39.lib
 
 
C:\Users\USER\ARS\icron\20250903ARS_ICRON\ARScpp\simple_torch_demo>cl /EHsc main.cpp ^
More?  /I "C:\Users\USER\AppData\Local\Programs\Python\Python39\include" ^
More?  /I "C:\Users\USER\AppData\Local\Programs\Python\Python39\Lib\site-packages\pybind11\include" ^
More?  /link /LIBPATH:"C:\Users\USER\AppData\Local\Programs\Python\Python39\libs" python39.lib
Microsoft (R) C/C++ Optimizing Compiler Version 19.44.35222 for x64
Copyright (C) Microsoft Corporation.  All rights reserved.

main.cpp
Microsoft (R) Incremental Linker Version 14.44.35222.0
Copyright (C) Microsoft Corporation.  All rights reserved.

/out:main.exe
/LIBPATH:C:\Users\USER\AppData\Local\Programs\Python\Python39\libs
python39.lib
main.obj

C:\Users\USER\ARS\icron\20250903ARS_ICRON\ARScpp\simple_torch_demo>main
Result from PyTorch: 5

*/