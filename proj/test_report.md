# Test Report

Tests were developed continuously during the whole project, starting from sprint one and until the last sprint.  
Basic tests were made in the early stages of sprint one, because of the "test driven" approach and were created to insure correct implementation of the program. These tests were the most challenging to write due to unsurence how the tests were suppoesed to be constructed and the functions argument changing thoughout the process. It was difficult to determine wheather a failing test was caused by incorrect test case or an incorrect implementation of the functions. Regardless of these challenges, early development of tests helped find design issues and made it easier to evolve further tests during the project.  

Towards the end of the project, once a fully working version had been implemented, test coverage was analyzed with the help of gcov. By analyzing the gcov file, it was straight forward to recognize where branches were executed and by how many procents. This information was than used to extend already existing test suites with the goal to reach 100% line and branch coverage. 

Although line and branch executed coverage for ref_count.c is 100%, other function call coverage are slightly below 100% (Taken at least once: 90.74%, and Calls executed 97.73%). The branches and function calls that are not covered come from NULL pointer checks and other error-handling checks that are very hard to test, because they do not occur during normal program execution. This because we have checks in the code that require malloc or calloc to fail, which is unlikely to happen on modern computers.  

Graphic view of test coverage for ref_count.c: 
```bash 
"../gra/test/index.htlm"
``` 

All tests are written using CUnit and are fully automated using make and rules defined in the Makefile. 
The test suite can be compiled and run by running:
```bash 
make test
```
To analyze memory with valgrind run:
```bash 
make memtest
```
Lastly, line and branch coverage is analyzed with gcov by running:
```bash 
make coverage
```

## Test method

Three type of tests (unit, integration and regression tests) were developed during the project to keep the test driven approach, and they were incorporated at various stages during the project. 

### Unit tests
Unit tests were made to test the main logic of a individual function and to verify if the aim of that function has been correctly implemented.  

### Integration tests
Integration tests were developed to look at the behaviour of multiple functions and components work correctly together. 

### Regression tests
Regression tests were mainly developed in the beginng to ensure that the code has been correctly implemented and that changes along the way were also correct and didn't cause tests to fail. 


## Related issues
These issues are related to tests:
- #79