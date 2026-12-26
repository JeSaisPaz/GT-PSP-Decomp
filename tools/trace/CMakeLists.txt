cmake_minimum_required(VERSION 3.20)
project(gt_trace CXX)
enable_testing()
add_test(NAME trace_python_tests
         COMMAND ${CMAKE_COMMAND} -E env python3 -m unittest discover -s ${CMAKE_CURRENT_SOURCE_DIR}/tests -v)
