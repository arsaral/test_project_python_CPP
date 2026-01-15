#include <iostream>           // <--- add this for std::cout
#include <pybind11/embed.h>   // pybind11 embedding API

namespace py = pybind11;

int main() {
    py::scoped_interpreter guard{}; // start Python interpreter

    // Import Python module
    py::module_ myscript = py::module_::import("myscript1");

    // Call Python function multiply(6, 7)
    int result = myscript.attr("multiplyARS")(6, 7).cast<int>();

    // Print result
    std::cout << "Result from Python: " << result << std::endl;

    return 0;
}

/*
C:\Users\USER\ARS\icron\20250903ARS_ICRON\ARScpp>cl /EHsc main1.cpp ^
More? /I "C:\Users\USER\AppData\Local\Programs\Python\Python39\include" ^
More? /I "C:\Users\USER\AppData\Local\Programs\Python\Python39\Lib\site-packages\pybind11\include" ^
More? /link /LIBPATH:"C:\Users\USER\AppData\Local\Programs\Python\Python39\libs" python39.lib
Microsoft (R) C/C++ Optimizing Compiler Version 19.44.35222 for x64
Copyright (C) Microsoft Corporation.  All rights reserved.

main1.cpp
Microsoft (R) Incremental Linker Version 14.44.35222.0
Copyright (C) Microsoft Corporation.  All rights reserved.

/out:main1.exe
/LIBPATH:C:\Users\USER\AppData\Local\Programs\Python\Python39\libs
python39.lib
main1.obj

C:\Users\USER\ARS\icron\20250903ARS_ICRON\ARScpp>main1
Result from Python: 42
*/