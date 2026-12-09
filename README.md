# Tailoring Order Workshop

CS212 Project 94, implemented as a console C++ application. The source files, headers, Visual Studio solution, and project are in `Source_Code/`.

## Build and run

**Visual Studio 2022:** Open `Source_Code/TailoringWorkshop.sln`, choose **Debug | x64**, then press **Ctrl+F5**.

**g++:** From the repository root, build all application source files:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic Source_Code/main.cpp Source_Code/BPlusTree.cpp Source_Code/CustomerList.cpp Source_Code/InputUtils.cpp Source_Code/Models.cpp Source_Code/OrderBST.cpp Source_Code/Queue.cpp Source_Code/Sorting.cpp Source_Code/Stack.cpp Source_Code/Workshop.cpp -o tailoring
./tailoring
```

On Windows, run `tailoring.exe` after building.

## Run the tests

From a Visual Studio 2022 Developer Command Prompt at the repository root:

```bat
cl /nologo /std:c++17 /EHsc /W4 Tests\core_tests.cpp Source_Code\BPlusTree.cpp Source_Code\CustomerList.cpp Source_Code\InputUtils.cpp Source_Code\Models.cpp Source_Code\OrderBST.cpp Source_Code\Queue.cpp Source_Code\Sorting.cpp Source_Code\Stack.cpp Source_Code\Workshop.cpp /Fe:Tests\core_tests.exe
Tests\core_tests.exe
```

`Tests/test_cases.md` lists the inputs, expected results, actual outcomes, and run evidence.
